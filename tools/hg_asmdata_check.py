#!/usr/bin/env python3
"""Check upstream's PC-only typed copies of asm data (third_party/pokeheartgold/port/asmdata/*.c, docs/hgss.md "port/asmdata")
against the asm they replace, label by label.

The copies are generated upstream (port_asmdata.py, hk73) from the asm label and the C's extern type; a table whose C extern
is shorter than the asm (`extern void *ov96_0221D9C8;` over 10 words) came out as that shorter C type, and a reader indexing
past it ran into the next symbol (Pokeathlon crash, rp33). This tool reads both sides statically:

  truth  each data .s (preprocessed like pokehg_asm.py: cc -E -P -x assembler-with-cpp, the build's -I/-D): per label its
         section, offset, bytes up to the next label (alignment padding apart) and the 4-byte words that name a symbol (a
         pointer: pokehg_asm.word()'s rule) or not
  ours   each copy's header comment `/* NAME: asm F.s sec+0xOFF (N bytes) */` (the DS size the generator gave the copy) and
         its definition's `&symbol` count (the pointers it holds)

and lists, per symbol: SHORT (the copy's DS bytes < the asm's data bytes), PTR_AS_INT (fewer pointers than the asm words that
name a symbol), INT_AS_PTR (more), NO_LABEL (copy of a label the asm does not have). (The comment's section+offset is not
compared: the copies number .data's labels differently.) With --all also the coverage: asm labels holding pointers, copied /
SKIPPED.tsv (with its class) / left as asm (host-assembled by pokehg_asm.py: all-pointer tables, or mixed with numbers).

    python3 tools/hg_asmdata_check.py [--root DIR] [--cc clang] [--tsv OUT.tsv] [--all]   # exit 1 when a copy mismatches

--root: a tree with asm/ and port/asmdata/ (default build/pokeheartgold when it exists, else third_party/pokeheartgold).
--tsv: the truth table for every data label (symbol, overlay, section, size, data, ptrs, words: per 4-byte word P pointer,
Z literal 0, I other; file).
"""
import argparse, os, re, shlex, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
FUNC = re.compile(r"\b(thumb_func_start|arm_func_start|glabel|non_word_aligned_thumb_func_start)\b")
SYM = re.compile(r"[A-Za-z_.$][A-Za-z0-9_.$]*")
LABEL = re.compile(r"^([A-Za-z_.$][A-Za-z0-9_.$]*):")
SECTIONS = {".text": "text", ".rodata": "rodata", ".data": "data", ".bss": "bss", ".sinit": "sinit"}
ZEROS = ("0", "0x0", "0x00", "0x0000", "0x00000000", "0X0", "0x00000000,")
SIZES = {".word": 4, ".4byte": 4, ".long": 4, ".short": 2, ".hword": 2, ".2byte": 2, ".byte": 1}
EMIT = re.compile(r"^/\* (\w+): asm (\S+)\.s (\w+)\+0x([0-9A-Fa-f]+) \((\d+) bytes\)(?: \[([^\]]*)\])? \*/$")


def cut_comment(line):
    q = False
    for i, c in enumerate(line):
        if c == '"' and (i == 0 or line[i - 1] != "\\"):
            q = not q
        elif c == ";" and not q:
            return line[:i]
    return line


def items(args):
    out, depth, cur, q = [], 0, "", False
    for i, c in enumerate(args):
        if c == '"' and (i == 0 or args[i - 1] != "\\"):
            q = not q
        if not q:
            depth += (c == "(") - (c == ")")
        if c == "," and depth == 0 and not q:
            out.append(cur.strip())
            cur = ""
        else:
            cur += c
    return out + [cur.strip()] if cur.strip() else out


def is_ptr(item):
    """pokehg_asm.word()'s rule (a symbol in a .word is a pointer), except the linker's overlay IDs (absolute numbers)."""
    bare = re.sub(r"\b0[xX][0-9a-fA-F]+\b|\b\d+\b", "", item)
    return "\\" not in item and bool(SYM.search(bare)) and not re.fullmatch(r"SDK_OVERLAY_\w+_ID", item.strip())


def strlen(s):
    m = re.match(r'\s*"((?:[^"\\]|\\.)*)"', s)
    return len(bytes(m[1], "utf-8").decode("unicode_escape")) if m else 0


def parse_asm(text):
    """Labels of a preprocessed data .s: [{name, sec, off, size, data, ptrs, words}]: size to the next label or the
    section's end, data without the trailing alignment padding, words: P/I per 4-byte word."""
    res, cur, sec, off = [], None, "text", {}
    for raw in text.splitlines():
        line = cut_comment(raw).strip()
        m = LABEL.match(line)
        if m and not line.startswith("."):
            cur = {"name": m[1], "sec": sec, "off": off.get(sec, 0), "pieces": []}
            res.append(cur)
            line = line[m.end():].strip()
        if not line:
            continue
        w = line.split(None, 1)
        d, rest = w[0], (w[1] if len(w) > 1 else "")
        if d in SECTIONS or d == ".section":
            sec = SECTIONS.get(d) or rest.split(",")[0].strip().lstrip(".")
            cur = None
            continue
        if cur is None:
            continue
        pieces = []
        if d in SIZES:
            for x in items(rest):
                pieces.append((SIZES[d], "P" if SIZES[d] == 4 and is_ptr(x) else "Z" if SIZES[d] == 4 and x.strip() in ZEROS else "I"))
        elif d in (".ascii", ".asciz", ".string"):
            for x in items(rest):
                pieces.append((strlen(x) + (d != ".ascii"), "I"))
        elif d in (".space", ".skip"):
            n = items(rest)[0] if rest.strip() else "0"
            try:
                pieces.append((int(n, 0), "I"))
            except ValueError:
                pass
        elif d in (".balign", ".align", ".p2align"):
            try:
                n = int(items(rest)[0], 0)
            except (ValueError, IndexError):
                continue
            n = 1 << n if d == ".p2align" else n
            pieces.append(((-off.get(sec, 0)) % n if n else 0, "pad"))
        for p in pieces:
            cur["pieces"].append(p)
            off[sec] = off.get(sec, 0) + p[0]
    for r in res:
        p = r.pop("pieces")
        r["size"] = sum(b for b, _ in p)
        while p and p[-1][1] == "pad":
            p = p[:-1]
        r["data"] = sum(b for b, _ in p)
        kw, pos = {}, 0
        for b, k in p:
            if k in "PZ" and b == 4 and pos % 4 == 0:
                kw[pos // 4] = k
            pos += b
        r["ptrs"] = sum(k == "P" for _, k in p)   # (a pointer after odd bytes counts, though no word of `words`)
        r["words"] = "".join(kw.get(i, "I") for i in range((r["data"] + 3) // 4))
    return res


def parse_emitted(text):
    """The copies in one port/asmdata .c: [{name, file, sec, off, bytes, ptrs}]."""
    out, lines = [], text.split("\n")
    for i, ln in enumerate(lines):
        m = EMIT.match(ln)
        if not m:
            continue
        j = i + 1
        while j < len(lines) and not lines[j].strip():
            j += 1
        d = lines[j] if j < len(lines) else ""
        k = d.find(" = ")
        body = d[k:] if k >= 0 else ""
        ptrs = len(re.findall(r"&\s*(?!SDK_OVERLAY_)[A-Za-z_]", body))
        out.append({"name": m[1], "file": m[2], "sec": m[3], "off": int(m[4], 16), "bytes": int(m[5]), "ptrs": ptrs, "note": m[6] or ""})
    return out


def data_files(root):
    lsf = open(os.path.join(root, "main.lsf.in")).read()
    out = []
    for f in re.findall(r"Object\s+(\S+\.s)\b", lsf):
        p = os.path.join(root, f)
        if os.path.exists(p) and not FUNC.search(open(p, errors="replace").read()):
            out.append(f)
    return out


def cpp_args(root):
    a = ["-I" + os.path.join(root, d) for d in ("include", "asm/include", "lib/include", "files", "src", "asm", ".", "lib/spl/include", "gen", "gen/files")]
    return a + ["-DPM_ASM", "-DHEARTGOLD", "-fsigned-char", "-w"]


def truth(root, cc, only=None):
    """({label: row}, [files that did not preprocess]) for the data .s files (only: file stems to read, None = all)."""
    fl = [f for f in data_files(root) if only is None or os.path.basename(f)[:-2] in only]
    args = cpp_args(root)

    def one(f):
        r = subprocess.run(cc + ["-E", "-P", "-x", "assembler-with-cpp"] + args + [os.path.join(root, f)], capture_output=True, text=True)
        return f, (parse_asm(r.stdout) if r.returncode == 0 else None)
    tab, bad = {}, []
    with ThreadPoolExecutor(int(os.environ.get("BW_JOBS", os.cpu_count() or 4))) as ex:
        for f, rows in ex.map(one, fl):
            if rows is None:
                bad.append(f)
                continue
            for r in rows:
                r["file"] = os.path.basename(f)[:-2]
                tab[r["name"]] = r
    return tab, bad


def overlay(file):
    m = re.match(r"overlay_(\d+)_", file)
    return "ov" + m[1] if m else "arm9"


def compare(tab, emitted):
    """[(symbol, overlay, ours, asm, kind)] for every copy that does not match its asm label."""
    rows = []
    for e in emitted:
        t = tab.get(e["name"])
        ours = f'{e["bytes"]}B/{e["ptrs"]}p'
        if t is None:
            rows.append((e["name"], overlay(e["file"]), ours, "-", "NO_LABEL"))
            continue
        asm = f'{t["data"]}B/{t["ptrs"]}p {t["words"][:24]}'
        if e["bytes"] < t["data"]:
            rows.append((e["name"], overlay(e["file"]), ours, asm, "SHORT"))
        if e["ptrs"] < t["ptrs"]:
            rows.append((e["name"], overlay(e["file"]), ours, asm, "PTR_AS_INT"))
        elif e["ptrs"] > t["ptrs"]:
            rows.append((e["name"], overlay(e["file"]), ours, asm, "INT_AS_PTR"))
    return rows


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--root", default=None)
    ap.add_argument("--cc", default="clang")
    ap.add_argument("--tsv", help="write the truth table of every data label")
    ap.add_argument("--all", action="store_true", help="read every data .s and print the coverage (default: only the files the copies come from)")
    a = ap.parse_args()
    root = a.root or next(p for p in (os.path.join(ROOT, "build/pokeheartgold"), os.path.join(ROOT, "third_party/pokeheartgold")) if os.path.isdir(os.path.join(p, "port/asmdata")))
    d = os.path.join(root, "port/asmdata")
    emitted = []
    for f in sorted(os.listdir(d)):
        if f.endswith(".c"):
            emitted += parse_emitted(open(os.path.join(d, f), errors="replace").read())
    skipped = {}
    if os.path.exists(os.path.join(d, "SKIPPED.tsv")):
        for ln in open(os.path.join(d, "SKIPPED.tsv")).read().split("\n")[1:]:
            c = ln.split("\t")
            if len(c) >= 3:
                skipped[c[0]] = (c[1], c[2])
    tab, bad = truth(root, shlex.split(a.cc), None if (a.all or a.tsv) else {e["file"] for e in emitted})
    rows = compare(tab, emitted)
    for r in sorted(rows, key=lambda r: (r[4], r[1], r[0])):
        print("\t".join(r))
    kinds = {}
    for r in rows:
        kinds[r[4]] = kinds.get(r[4], 0) + 1
    print(f"copies: {len(emitted)}; mismatches: {len(rows)} in {len({r[0] for r in rows})} symbols " + " ".join(f"{k}={v}" for k, v in sorted(kinds.items())) +
          (f"; {len(bad)} files did not preprocess" if bad else ""))
    if a.all or a.tsv:
        names = {e["name"] for e in emitted}
        ptr = [t for t in tab.values() if t["ptrs"]]
        multi = [t for t in ptr if t["ptrs"] >= 2]
        sk = [t for t in ptr if t["name"] in skipped]
        print(f"labels: {len(tab)}; holding pointers: {len(ptr)} (>= 2: {len(multi)}); copied {sum(t['name'] in names for t in ptr)}, "
              f"SKIPPED {len(sk)} " + str({c: sum(skipped[t['name']][0] == c for t in sk) for c in sorted({skipped[t['name']][0] for t in sk})}) +
              f", left as asm {len(ptr) - sum(t['name'] in names for t in ptr) - len(sk)}")
        asm = [t for t in ptr if t["name"] not in names and t["name"] not in skipped]
        mix = [t for t in asm if "I" in t["words"]]
        print(f"left as asm: {len(asm) - len(mix)} hold only pointers and zeros, {len(mix)} mix pointers with numbers (8-byte pointers next to 4-byte numbers on the host)")
    if a.tsv:
        with open(a.tsv, "w") as o:
            o.write("symbol\toverlay\tsection\tsize\tdata\tptrs\twords\tfile\n")
            for t in sorted(tab.values(), key=lambda t: (t["file"], t["sec"], t["off"])):
                o.write("\t".join(map(str, (t["name"], overlay(t["file"]), t["sec"], t["size"], t["data"], t["ptrs"], t["words"], t["file"]))) + "\n")
    sys.exit(1 if rows else 0)


if __name__ == "__main__":
    main()
