#!/usr/bin/env python3
"""Diamond/Pearl's data still in assembly (docs/dp.md) as one relocatable object for the PC build: tools/pokehg_asm.py's
rules (its docstring: host() turns the DS's mwasm data into GNU as for the host, natural() gives pointers C's alignment, a
.space in .bss is doubled for the 8-byte pointers C stores there, a table mixing numbers and pointers is the C side's to
turn into a struct), applied to the fork's tree: the objects of arm9/arm9.lsf that resolve to an assembly file with no
function (port_overlays.py --dp finds the C ones; an object with both takes its C). The SDK's own data (OS_, MI_, CTRDG_ ...
by name: SDK_RE) is libntr's and left out. The root is the tree (build/pokediamond, or one tool's --root); .include looks
in the file's directory, arm9/, arm9/asm, include/. A `.include "config.h"` (C defines) is dropped. Files that don't
assemble are listed in OUT.log and left out: their symbols are the link's undefined.

    python3 tools/pokedp_asm.py --cc 'clang --target=x86_64-linux-gnu' -o build/port/linux-dp/dp_data.o
    python3 tools/pokedp_asm.py --list             # the data .s files, in arm9.lsf's order
    python3 tools/pokedp_asm.py --stats            # counts: data files, SDK's, mixed pointer/number labels
    python3 tools/pokedp_asm.py --mixed OUT.tsv    # the labels mixing pointers and numbers
"""
import argparse, collections, math, os, re, shlex, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pokehg_asm as A  # noqa: E402
import port_overlays as PO  # noqa: E402
import pokedp_assets as ASSETS  # noqa: E402
import pokedp_records as RECORDS  # noqa: E402
import pokedp_statics as STATICS  # noqa: E402

ROOT = str(PO.DP_ROOT)
SDK_RE = re.compile(r"^(OS|MI|CTRDG|CARD|FS|GX|G2|G2S|G3|G3X|GXS|SND|SNDEX|PXI|PM|SPI|RTC|WM|WVR|WBT|DWC|DGT|CPS|SOC|SVC|PAD|"
                    r"TP|TS|MATH|MB|PRC|CP|EXI|FX|NNS|NvRAM|ARM|SSL|CTRDGi|ISD|DC|IC|NUM|VIB|TCL|HTTP|NHTTP|AC|SC|WFS|"
                    r"RUNTIME|MSL|ARM9)[_a-z]|^_")
INC_DIRS = ("arm9", "arm9/asm", "include", ".")


def dirs(root, src):
    return [os.path.dirname(src)] + [os.path.join(root, d) for d in INC_DIRS]


def parse(text, root):
    """arm9.lsf's data-only assembly objects, [(path relative to root, is_sdk)] in order, each once. An object with C is
    C's (port_overlays.py --dp); Autoload objects (SDK's TCM code) are not data of the game."""
    idx = PO.dp_index(root)
    out, seen, sect = [], set(), None
    for line in text.splitlines():
        w = line.split()
        if len(w) >= 2 and w[0] in ("Static", "Autoload", "Overlay"):
            sect = w[0]
        elif len(w) >= 2 and w[0] == "Object" and w[1].endswith(".o") and sect != "Autoload":
            c = idx.get(w[1][:-2], [])
            if any(p.endswith((".c", ".cpp")) for p in c):
                continue
            s = [p for p in c if p.endswith(".s")]
            if s and s[0] not in seen:
                seen.add(s[0])
                out.append(s[0])
    return out


def files(root=ROOT):
    """(data files, SDK data files): the .s objects of arm9.lsf that hold no function."""
    data, sdk = [], []
    for f in parse(open(os.path.join(root, "arm9/arm9.lsf")).read(), root):
        if A.FUNC.search(open(os.path.join(root, f), errors="replace").read()):
            continue
        (sdk if SDK_RE.match(os.path.splitext(os.path.basename(f))[0]) and f.startswith("arm9/asm/") else data).append(f)
    return data, sdk


def prep(text):
    """The preprocessed file without C's includes (host() would inline defines as assembly), and `.section .rodata` as host()
    knows it: `.rodata` (it becomes .data.rel.ro: the tables have pointers)."""
    text = "\n".join(l for l in text.splitlines() if not re.match(r'^\s*\.include\s+"[^"]*\.h"', l))
    text = re.sub(r'\bSDK_OVERLAY_OVERLAY_(\d+)_ID\b', lambda m: str(int(m.group(1))), text)   # (the linker's overlay IDs)
    return re.sub(r'(?m)^\s*\.section\s+\.rodata\b.*$', '\t.rodata', text)


def constants(src):
    """The cpp arguments for the constants headers the file takes with .include (prep() drops those lines)."""
    with open(src, errors="replace") as f:
        return [a for h in re.findall(r'(?m)^\s*\.include\s+"(constants/[^"]*\.h)"', f.read()) for a in ("-include", h)]


def bss_align(text):
    """Every label in .bss starts 16-aligned: clang takes a C array of 16 bytes or more that it only sees as `extern` for
    16-aligned (the x86-64 ABI) and clears it with movaps, while the assembly's section had no alignment at all (D/P's
    table of particle systems was at an odd address: a crash at its first write)."""
    out, bss = [], False
    for line in text.split('\n'):
        w = line.split(None, 1)
        if w and w[0] in ('.bss', '.data', '.rodata', '.text', '.section'):
            bss = w[0] == '.bss' or (w[0] == '.section' and w[1].startswith('.bss'))
        elif bss and re.match(r'[A-Za-z_]\w*:', line):
            out.append('\t.p2align 4')
        out.append(line)
    return '\n'.join(out)


def data_names():
    """{label: [name, ...]} of port/dp_data_names.tsv's assembly rows: the names C asks for the D/P labels (overlay data labels are
    no link symbols; a second global label at the same place makes one)."""
    out = {}
    p = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "port/dp_data_names.tsv")
    for ln in open(p) if os.path.exists(p) else []:
        w = ln.rstrip("\n").split("\t")
        if len(w) == 2 and not ln.startswith("#"):
            out.setdefault(w[1], []).append(w[0])
    return out


def alias_labels(text, names):
    """text with every label of names followed by its other names: `.global NAME` and `NAME:` at the same place."""
    out = []
    for line in text.split("\n"):
        out.append(line)
        m = re.match(r"([A-Za-z_]\w*):\s*$", line)
        for n in names.get(m[1], []) if m else []:
            out += ["\t.global " + n, n + ":"]
    return "\n".join(out)


NAMED = "port/asm_named.txt"
LABEL_DEF = re.compile(r"^([A-Za-z_]\w*):", re.M)


TYPE_SIZE = {"u8": 1, "s8": 1, "char": 1, "u16": 2, "s16": 2, "fx16": 2, "short": 2, "int": 4, "s32": 4, "u32": 4, "fx32": 4,
             "BOOL": 4, "VecFx32": 12, "GXRgb": 2, "charcode_t": 2}
EXTERN = re.compile(r"^extern\s+(?:const\s+)?(?:unsigned\s+)?(\w+)\s+(\w+)((?:\[\w+\])+);", re.M)
UNNAMED = re.compile(r"^extern\s+(?:const\s+)?struct(?: \w+)? (\{[^{}]*\}) (\w+)((?:\[\w+\])+);", re.M)
LOOSE = re.compile(r"^extern\s+__attribute__\(\(aligned\([1248]\)\)\)[^;(]*?\b(\w+)\s*(?:\[[^;]*)?;", re.M)
PLAIN = re.compile(r"^extern\s+(?!__attribute__)[^;(]*?\b(\w+)\s*(?:\[[^;]*)?;", re.M)
RENAME = re.compile(r"^#define (\w+) (\w+)$", re.M)
STRUCT = re.compile(r"^typedef struct(?: \w+)? \{([^{}]*)\} (\w+);", re.M)
FIELD = re.compile(r"(?:const )?(?:unsigned )?(\w+) (\w+)((?:\[\w+\])*);")


def struct_sizes(text):
    """{name: bytes} of the structs in text that hold numbers only (no pointer, no bit field, no struct of the game's)."""
    out = {}
    for body, name in STRUCT.findall(text):
        body = re.sub(r"//.*|/\*.*?\*/", "", body)
        size, align = 0, 1
        for part in filter(str.strip, re.split(r"(?<=;)", body)):
            m = FIELD.fullmatch(part.strip())
            dims = re.findall(r"\[(\w+)\]", m[3]) if m else []
            if not m or m[1] not in TYPE_SIZE or not all(map(str.isdigit, dims)):
                size = 0
                break
            n = TYPE_SIZE[m[1]]
            a = min(n, 4)
            size = -(-size // a) * a + n * math.prod(map(int, dims))
            align = max(align, a)
        if size:
            out[name] = -(-size // align) * align
    return out


def extents(text, renames, out, headers={}):
    """out = {label: bytes}: how much memory C declares at a label (`extern const int NAME[20][2];`, numbers and structs of
    numbers only; renames = the #defines of the file's plat/names header, headers = struct_sizes() of the include files)."""
    structs = {**headers, **struct_sizes(text)} if "extern" in text else {}
    for ty, name, dims in EXTERN.findall(text) + UNNAMED.findall(text):
        size = TYPE_SIZE.get(ty) or structs.get(ty, 0) or struct_sizes("typedef struct %s T;" % ty).get("T", 0)
        for d in re.findall(r"\[(\w+)\]", dims):
            size *= int(d, 0) if re.fullmatch(r"\d+|0x[0-9a-fA-F]+", d) else 0
        if size:
            label = renames.get(name, name)
            out[label] = max(size, out.get(label, 0))


def write_named(root):
    """NAMED: the data labels that C names and the bytes C declares there (0: not known; -1: every declaration says aligned(4),
    so clang expects no more), for data_align() (tools/pokedp_gen.py calls it on the tree it made; a file of its own, so that
    only a change of the list assembles the tables again)."""
    labels = set()
    for f in files(root)[0]:
        labels.update(LABEL_DEF.findall(open(os.path.join(root, f), errors="replace").read()))
    used, size, headers, sources = set(), {}, {}, []
    for top in ("plat", "arm9", "include"):
        for d, _, names in os.walk(os.path.join(root, top)):
            for n in sorted(names):
                if n.endswith((".c", ".h")):
                    text = open(os.path.join(d, n), errors="replace").read()
                    used.update(re.findall(r"[A-Za-z_]\w*", re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)))
                    if n.endswith(".h"):
                        headers.update(struct_sizes(text))
                    if "extern" in text:
                        sources.append((n, text))
    loose, plain, every = set(), set(), collections.defaultdict(set)
    for n, text in sources:
        h = os.path.join(root, "plat/names", n[:-2] + ".h")
        renames = dict(RENAME.findall(open(h).read())) if n.endswith(".c") and os.path.exists(h) else {}
        for a, b in renames.items():
            every[a].add(b)
        extents(text, renames, size, headers)
        loose.update(renames.get(x, x) for x in LOOSE.findall(text))
        plain.update((renames.get(x, x), n.endswith(".h")) for x in PLAIN.findall(text))
    strict = {x for x, _ in plain} | {y for x, header in plain if header for y in every[x]}   # (a header's name: any file's label)
    size.update((x, -1) for x in loose - strict if not size.get(x))
    with open(os.path.join(root, NAMED), "w") as o:
        o.write("".join("%s %d\n" % (x, size.get(x, 0)) for x in sorted(labels & used)))


def read_named(path):
    """{label: bytes} of write_named()'s file."""
    return {w[0]: int(w[1]) for w in map(str.split, open(path)) if w}


def data_align(text, named):
    """bss_align for the tables: a label that C names starts 16-aligned when its data is 16 bytes or more (clang reads such an
    array with movdqa: a crash or not by where the link put it). The labels after it that no C names are its data too (one C
    table the disassembly cut in pieces), so they stay where they are. So does a label inside the bytes C declares at an
    earlier one: `t[i][0]` and `t[i][1]` of one table are two labels, 4 bytes apart, and C names both (the ball throw's effect
    numbers: the second one 16-aligned gave every t[i][0] but the first a wrong number). A label C only declares aligned(4)
    (-1) stays where it is: a table of five numbers that another table points at began one label earlier (the target menu's
    results), and the gap gave its second number 0. named: read_named()'s, or a set."""
    lines, out, bss = text.split("\n"), [], False
    size, big = 0, set()
    declared = named if isinstance(named, dict) else {}
    left = 0   # the declared bytes still to come
    for k, line in enumerate(lines):
        s, m = line.split(None, 1), A.LABEL.match(line)
        if m and m[1] in named:
            if left <= 0 and declared.get(m[1], 0) >= 16:
                big.add(k)
            if left > 0:
                big.add(~k)
            left = max(left, declared.get(m[1], 0))
        elif s and s[0] in A.SECT:
            left = 0
        elif s and s[0] in BYTES:
            left -= (8 if s[0] == ".quad" else BYTES[s[0]]) * len(s[1].split(","))
        elif s and s[0] in (".space", ".skip", ".ascii", ".asciz", ".incbin"):
            left = 0
    for k in range(len(lines) - 1, -1, -1):
        s, m = lines[k].split(None, 1), A.LABEL.match(lines[k])
        if m:
            if m[1] in named:
                if size >= 16 and declared.get(m[1], 0) >= 0:
                    big.add(k)
                size = 0
        elif s and s[0] in A.SECT:
            size = 0
        elif s and s[0] in BYTES:
            size += (8 if s[0] == ".quad" else BYTES[s[0]]) * len(s[1].split(","))
        elif s and s[0] in (".space", ".skip", ".ascii", ".asciz", ".incbin"):
            size += 16   # (not counted: taken for a big one)
    for k, line in enumerate(lines):
        w = line.split(None, 1)
        if w and w[0] in A.SECT:
            bss = w[0] == ".bss" or (w[0] == ".section" and w[1].startswith(".bss"))
        if k in big and ~k not in big and not bss:
            out.append("\t.p2align 4")
        out.append(line)
    return "\n".join(out)


def joined(text, named):
    """The disassembly cuts one C table in pieces by labels no C names: such a piece that begins with a number in the middle of
    an 8-byte slot, has pointers further on and that no data here points at is the rest of the record before it (`.set LABEL, .`
    instead of a label). natural() would start it 8-aligned: a record {function, count, index} cut after its count got its
    index 4 bytes late (the first battle: the Pokemon's animation table sTransformFuncToParams)."""
    lines = text.split("\n")
    words = [l.split(None, 1) for l in lines]
    used = set(re.findall(r"[A-Za-z_]\w*", " ".join(w[1] for w in words if len(w) > 1 and w[0] in (".long", ".quad"))))
    off = ptrs = None   # since the last label the C or a table names
    for i, line in enumerate(lines):
        m, w = A.LABEL.match(line), words[i]
        if w and w[0] in A.SECT:
            off = None
        elif m:
            rest = []
            for n in range(i + 1, len(lines)):
                if A.LABEL.match(lines[n]) or words[n] and words[n][0] in A.SECT:
                    break
                if words[n] and words[n][0] in BYTES:
                    rest.append(words[n][0])
            if m[1] in named or m[1] in used:
                off, ptrs = 0, False
            elif off and off % 8 and ptrs and ".quad" in rest[1:] and rest[0] != ".quad":
                lines[i] = "\t.set %s, ." % m[1]
        elif off is not None and w and w[0] in BYTES:
            n = 8 if w[0] == ".quad" else BYTES[w[0]]
            ptrs = ptrs or n == 8
            off = -(-off // n) * n + n * len(w[1].split(","))
        elif off is not None and w and w[0] in (".space", ".skip", ".ascii", ".asciz", ".incbin"):
            off = None
    return "\n".join(lines)


NULL = re.compile(r"0|0x0+")
MINUS = {"0xffffffff": "-1", "-1": "-1", "0xfffffffe": "-2", "-2": "-2"}   # (a list's "no function" marks)
BYTES = {".long": 4, ".quad": 4, ".short": 2, ".hword": 2, ".2byte": 2, ".byte": 1}   # on the DS


MARK = re.compile(r"\s*\.set (dpasset_\d+), \.")


def null_columns(text, found=None, wide=None, ended=None):
    """A table of records with one pointer each (`.word 5, 2, 3, func`, then `.word 5, 2, 4, 0`): the 0 of a record without
    one stays 4 bytes in host()'s text, and every record after it is read 4 bytes off. Where a label's pointers (three or
    more) are in one column of a fixed stride and the other words of that column are all 0 (or the marks -1 and -2), those are
    pointers too: 8 bytes. wide gets {symbol of a row filled from the ROM: the offsets in it of the words widened here}."""
    lines = text.split("\n")
    heads = [k for k, l in enumerate(lines) if A.LABEL.match(l) or l.split()[:1] and l.split()[0] in A.SECT] + [len(lines)]
    for a, b in zip(heads, heads[1:]):
        if not A.LABEL.match(lines[a]):
            continue
        off, ptr, word, marks, fixed, end = 0, [], {}, [], True, False
        for k in range(a + 1, b):
            s = lines[k].split(None, 1)
            if not s or s[0] in (".global", ".globl"):   # (the next label's)
                continue
            if MARK.match(lines[k]):   # (pokedp_assets.asm_mark's)
                marks.append((off, MARK.match(lines[k])[1]))
                continue
            if s[0] in (".align", ".balign", ".p2align"):
                end = True
                continue
            if s[0] not in BYTES or end:   # (.space, .ascii ..., numbers after a gap: no table of records)
                fixed = False
                break
            items = s[1].split(",")
            if s[0] == ".quad":
                ptr.append(off)
            elif s[0] == ".long" and len(items) == 1:
                word[off] = (k, items[0].strip())
            off += BYTES[s[0]] * len(items)
        g = math.gcd(*[p - ptr[0] for p in ptr]) if ptr else 0
        if not fixed or len(ptr) < 3 or g < 8 or g % 4:
            continue
        col = [o for o in range(ptr[0] % g, off, g) if o not in set(ptr)]
        if col and all(o in word and (NULL.fullmatch(word[o][1]) or word[o][1].lower() in MINUS) for o in col):
            for o in col:
                at = max((m for m in marks if m[0] <= o), default=None)
                if at and wide is not None:
                    wide.setdefault(at[1], []).append(o - at[0])
                lines[word[o][0]] = "\t.quad " + MINUS.get(word[o][1].lower(), "0")
            if found is not None:
                found.append((lines[a].split(":")[0], g, len(ptr), len(col)))
        # {u32; pointer; u32}: C pads the record's end to the pointer's 8 bytes, so its last number takes 8 bytes too. The other
        # zeros are numbers: not natural()'s table of pointers and NULLs ("0+0" is no NULL to it)
        c = ptr[0] % g
        last = range(g - 4, off, g)
        if off % g == 0 and c != g - 4 and ((c + 7 & ~7) + 8 + g - c - 4) % 8 == 4 and all(o in word for o in last):
            ends = set(last)
            for o, (k, v) in word.items():
                if o in col:
                    continue
                if o in ends:
                    lines[k] = "\t.quad " + v
                    at = max((m for m in marks if m[0] <= o), default=None)
                    if at and wide is not None:
                        wide.setdefault(at[1], []).append(ASSETS.Last(o - at[0]))
                elif NULL.fullmatch(v):
                    lines[k] = "\t.long 0+0"
            if ended is not None:
                ended.append((lines[a].split(":")[0], g, off // g))
    return "\n".join(lines)


WIDE = {}   # assemble()'s null_columns(wide=): for the rows' registration


def assemble(cc, cpp_args, f, obj, root=ROOT, rows=()):
    """One .s to an object: (file, None) or (file, the first error line). rows: its tables that are blanks, filled from the
    ROM at start (tools/pokedp_assets.py): each gets a symbol."""
    src = os.path.join(root, f)
    inp = src
    if rows:
        text, found = ASSETS.asm_mark(open(src, errors="replace").read(), rows)
        if len(found) != len(rows):
            return f, "no table for the row " + next(r[5] for r in rows if r not in found)
        inp = obj + ".marked.s"
        open(inp, "w").write(text)
    alias = STATICS.asm_aliases(open(src, errors="replace").read())   # (file statics that are inside another label's memory)
    r = subprocess.run(cc + ["-E", "-P", "-x", "assembler-with-cpp", "-MD", "-MF", obj + ".d", "-I", os.path.dirname(src)] +
                       cpp_args + constants(src) + [inp], capture_output=True, text=True)
    if r.returncode:
        return f, (r.stderr.strip().splitlines() or ["cpp failed"])[0]
    seen = set()
    text = RECORDS.apply(A.host(prep(r.stdout), dirs(root, src), seen), RECORDS.load(), WIDE, names=RECORDS.targets())   # (records whose pointers the asm has as numbers)
    named = os.path.join(root, NAMED)
    named = read_named(named) if os.path.exists(named) else None
    if named:
        text = joined(text, named)
    text = A.natural(null_columns(text, wide=WIDE))
    text += "".join("\n\t.globl %s\n\t.set %s, %s + %d" % (s, s, l, o) for s, l, o in alias) + "\n"
    if rows:   # (.data.rel.ro is read-only once the program is loaded: the fill writes the tables after that)
        text = text.replace('\t.section .data.rel.ro,"aw"', '\t.data')
    if not A.MACHO:
        text = bss_align(text)
    text = alias_labels(text, data_names())
    if named:
        text = data_align(text, named)
    if not (A.COFF or A.MACHO):
        text = '\t.section .data.rel.ro,"aw"\n\t.p2align 3\n\t.data\n\t.p2align 3\n' + text   # (see pokehg_asm.assemble)
    with open(obj + ".d", "a") as d:
        d.write("\n" + " ".join(os.path.abspath(x) for x in sorted(seen) + [src]) + "\n")
    if A.COFF:
        text = A.coff_globals(text)
    if A.MACHO:
        text = A.macho(text)
    text = machine(text)
    r = subprocess.run(cc + ["-c", "-x", "assembler", "-", "-o", obj], input=text + "\n", capture_output=True, text=True)
    errs = [l for l in r.stderr.splitlines() if "error" in l]
    return f, (errs[0] if errs else "assembler failed") if r.returncode else None


def machine(text):
    """The data's .data and .bss as the machine's sections (port/machine/gnu_machine_section.h, macos_machine_section.h):
    port/src/machine.c puts them back at the in-process restart. In plain .data / .bss they kept the last boot's values
    (the soft reset's second boot saw CharTransfer's old manager and crashed in the opening)."""
    if A.MACHO:
        bss, data = "__DATA,__machbss,zerofill", "__DATA,__machdata"
        text = text.replace("\t.section __DATA,__bss,zerofill", "\t.section " + bss)
    else:
        bss, data = ('.dpmachbss,"bw"', '.dpmachdata,"dw"') if A.COFF else ('.dpmachbss,"aw",@nobits', '.dpmachdata,"aw",@progbits')
    text = re.sub(r"(?m)^[ \t]*(?:\.section[ \t]+)?\.bss\b(?!\.).*$", lambda m: "\t.section " + bss, text)
    return re.sub(r"(?m)^[ \t]*(?:\.section[ \t]+)?\.data\b(?!\.).*$", lambda m: "\t.section " + data, text)


def mixed(cc, cpp_args, fl, root):
    """[(file, label, ds_bytes, pad_added, ambiguous)] of the labels mixing pointers and numbers."""
    rows = []
    for f in fl:
        src = os.path.join(root, f)
        r = subprocess.run(cc + ["-E", "-P", "-x", "assembler-with-cpp"] + cpp_args + constants(src) + [src], capture_output=True, text=True)
        if r.returncode:
            continue
        rows += [(f,) + x for x in A.layout(A.natural(null_columns(A.host(prep(r.stdout), dirs(root, src)))))]
    return rows


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--cc", default="cc", help="the build's C compiler with its target flags")
    ap.add_argument("-o", "--output", help="the relocatable object")
    ap.add_argument("--depfile")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--stats", action="store_true")
    ap.add_argument("--root", default=ROOT)
    ap.add_argument("--mixed", metavar="OUT.tsv")
    ap.add_argument("-I", dest="inc", action="append", default=[], help="a cpp include dir (default: arm9, include)")
    a = ap.parse_args()
    root = os.path.abspath(a.root)
    A.C_DATA = A.c_data(root)
    fl, sdk = files(root)
    cc = shlex.split(a.cc)
    cpp_args = ["-DPM_ASM"] + [f"-I{os.path.join(root, d)}" for d in ("arm9", "include")] + [f"-I{d}" for d in a.inc]
    if a.stats or a.mixed:
        rows = mixed(cc, cpp_args, fl, root)
        print(f"{len(fl)} data .s files, {len(sdk)} SDK data files left out, {len(rows)} labels mix pointers and numbers "
              f"({sum(1 for r in rows if r[3])} padded by natural(), {sum(1 for r in rows if r[4])} ambiguous)")
        if a.mixed:
            with open(a.mixed, "w") as o:
                o.write("file\tlabel\tds_bytes\tpad_added\tambiguous\n")
                for r in rows:
                    o.write("\t".join(str(int(x) if isinstance(x, bool) else x) for x in r) + "\n")
        return
    if a.list or not a.output:
        print("\n".join(fl))
        return
    A.COFF = any("mingw" in x or "windows" in x for x in cc)
    A.MACHO = sys.platform == "darwin"
    with tempfile.TemporaryDirectory() as t:
        jobs = [(f, os.path.join(t, f"{i:05d}.o")) for i, f in enumerate(fl)]
        with ThreadPoolExecutor(int(os.environ.get("BW_JOBS", os.cpu_count() or 4))) as ex:
            rows = ASSETS.by_file(root)
            res = list(ex.map(lambda j: assemble(cc, cpp_args, j[0], j[1], root, rows.get(j[0], ())), jobs))
        bad = [(f, e) for f, e in res if e]
        unfilled = [f"{f}: {e}" for f, e in bad if rows.get(f)]
        if unfilled:
            sys.exit("pokedp_asm.py: files with tables to fill from the ROM are left out: " + "; ".join(unfilled[:8]))
        reg = os.path.join(t, "dp_rom_assets.c")
        open(reg, "w").write(ASSETS.reg_c([r for f, _ in jobs for r in rows.get(f, ())], WIDE))
        if subprocess.call(cc + ["-O1", "-c", reg, "-o", reg[:-2] + ".o"]):
            sys.exit("pokedp_asm.py: the tables' registration does not compile")
        if a.depfile:
            deps = {os.path.abspath(os.path.join(root, p)) for p in ["arm9/arm9.lsf", NAMED] + fl if os.path.exists(os.path.join(root, p))}
            for _, o in jobs:
                if os.path.exists(o + ".d"):
                    words = open(o + ".d").read().replace("\\\n", " ").split()
                    deps.update(w for w in words if not w.endswith(":") and not w.startswith(t + os.sep) and os.path.isfile(w))
            esc = lambda x: x.replace("\\", "/").replace(" ", "\\ ")
            with open(a.depfile, "w") as d:
                d.write(esc(a.output) + ": " + " ".join(esc(x) for x in sorted(deps)) + "\n")
        with open(a.output + ".log", "w") as lg:
            lg.write("".join(f"{f}\t{e}\n" for f, e in bad))
        objs = [o for (f, o), (_, e) in zip(jobs, res) if not e] + [reg[:-2] + ".o"]
        lst = os.path.join(t, "objs.txt")
        open(lst, "w").write("\n".join(objs) + "\n")
        if subprocess.call(cc + ["-r", "-nostdlib", "-o", a.output, "@" + lst]):
            sys.exit("pokedp_asm.py: the relocatable link failed")
    print(f"pokedp_asm.py: {len(objs) - 1} of {len(fl)} data files assembled" +
          (f"; the {len(bad)} left out: {a.output}.log" if bad else ""))


if __name__ == "__main__":
    main()
