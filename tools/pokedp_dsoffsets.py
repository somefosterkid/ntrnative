#!/usr/bin/env python3
"""Diamond/Pearl: DS offsets left in the C (port/dp_dsoffsets_allow.tsv).

A pointer is 4 bytes on the DS and 8 on the PC, so a DS offset behind a pointer names another field there. Three shapes:
  raw  a function adds a literal of more than 4 to a `void *` parameter or variable, to a value cast to a byte pointer, or to a
       byte pointer field (`arg0 + 0x224`, `(u8 *)p + 0x18`, `room->app + 0x22F4`)
  gap  a private struct view has a pointer, then a pad (4 bytes or more), then a field that is no pointer, and no SDK_PORT version:
       the pad may hide pointers
  pad  a private struct view in plat/notwin/*.h has a DS-sized pad (more than 4 bytes) before a pointer and no SDK_PORT version
  num  the same with no pointer in the view: a pad (8 bytes or more), then a number
Cure: the object's real struct, or the 64-bit offsets of it under SDK_PORT. A row that is right as it is goes into the allow file
(KIND, NAME, proven, why), one that only runs in online play (the PC answers "no connection" before it) as `online`; a row nobody has
judged or cured yet is listed there as `open`. A new row, or an allow row that matches nothing any more, fails the check; with --strict
(the meson test dp_dsoffsets) an open row fails it too.

  python3 tools/pokedp_dsoffsets.py DIR [--open] [--strict]   # DIR: the patched tree (tools/pokedp_gen.py, or an edit tree); --open lists the open rows
"""
import argparse, collections, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ALLOW = os.path.join(ROOT, 'port', 'dp_dsoffsets_allow.tsv')
KINDS, STATES = ('raw', 'pad', 'gap', 'num', 'ptrvar', 'ptrtab', 'used', 'size', 'hw'), ('proven', 'online', 'open')
STORE = os.path.join(ROOT, 'port', 'game', 'dp_store')   # hand-written files of the port: read like the pieces
COMMENT = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)
FUNC = re.compile(r'^[A-Za-z_][^;\n]*?\b(\w+)\(([^;{}]*)\)\s*\{(.*?)^\}', re.M | re.S)
VIEW = re.compile(r'typedef struct (\w+) \{\n(.*?)\n\} \w+;', re.S)
PAD = re.compile(r'\s*u8 \w+\[(0x[0-9A-Fa-f]+|\d+)\];')
VALUE = r'[a-z_]\w*(?:\[\w*\])?(?:(?:->|\.)\w+(?:\[\w*\])?)*'   # (a constant in capitals: a register's address)
NUM = r'(0x[0-9A-Fa-f]+|\d+)\b'
COND = re.compile(r'\s*#\s*(ifdef|ifndef|if|else|endif)\b\s*(.*)')


def host_text(text, port=False):
    """The text without the branches SDK_PORT turns off, and without the ones written for it unless `port`."""
    out, stack = [], []   # stack: [is an SDK_PORT test, this branch is compiled, this branch is the port's]
    for l in COMMENT.sub('', text).split('\n'):
        m = COND.match(l)
        if m:
            k, c = m[1], m[2].strip()
            if k == 'ifdef' and c == 'SDK_PORT': stack.append([True, True, True])
            elif k == 'ifndef' and c == 'SDK_PORT': stack.append([True, False, False])
            elif k in ('ifdef', 'ifndef', 'if'): stack.append([False, True, False])
            elif k == 'else' and stack and stack[-1][0]: stack[-1][1:] = [not stack[-1][1], not stack[-1][2]]
            elif k == 'endif' and stack: stack.pop()
            continue
        if any(not s[1] for s in stack) or (not port and any(s[2] for s in stack)): continue   # off, or written for the port
        out.append(l)
    return '\n'.join(out)


def byte_fields(text):
    """The names of the void * and u8 * fields of the structs in the text."""
    return {n for m in VIEW.finditer(text) for n in re.findall(r'^\s*(?:const )?(?:void|u8) \*\s*(\w+);', m[2], re.M)}


def raw_rows(text, fields=()):
    """[(function, the literals)] of the functions that add a DS offset to a void * parameter or variable, to any value they
    cast to a byte pointer, or to a byte pointer field of a struct (fields: the ones its headers have)."""
    out, text = [], host_text(text)
    field = '|'.join(sorted(map(re.escape, set(fields) | byte_fields(text)))) or r'\b\B'
    for m in FUNC.finditer(text):
        var = '|'.join(re.findall(r'void \*\s*(\w+)\b(?!\()', m[2] + ';' + m[3])) or r'\b\B'
        o = [a or b for a, b in re.findall(r'(?:(?<![\w.>])(?:%s)|(?:->|\.)(?:%s))\)? \+ %s|\((?:u8|void|char) \*\)\s*\(?%s\)? \+ %s' % (
            var, field, NUM, VALUE, NUM), m[3])]
        if any(int(x, 0) > 4 for x in o): out.append((m[1], ','.join(o)))
    return out


def pad_rows(text):
    """[(struct, the pointer behind the pad)] of the views without a port version."""
    out = []
    for m in VIEW.finditer(host_text(text)):
        pad = False
        for l in m[2].split('\n'):
            p = PAD.match(l)
            if p: pad = pad or int(p[1], 0) > 4
            elif pad and '*' in l: out.append((m[1], l.strip())); break
    return out


def gap_rows(text):
    """[(struct, the field behind the pad)] of the views where a pad between a pointer and another field may hide pointers."""
    out = []
    for m in VIEW.finditer(host_text(text)):
        ptr = pad = False
        for l in m[2].split('\n'):
            p = PAD.match(l)
            if p: pad = pad or ptr and int(p[1], 0) >= 4
            elif '*' in l: ptr = True
            elif pad and l.strip(): out.append((m[1], l.strip())); break
    return out


def num_rows(text):
    """[(struct, the number behind the pad)] of the views where nothing but a pad stands for the fields before a number."""
    out = []
    for m in VIEW.finditer(host_text(text)):
        pad = False
        for l in m[2].split('\n'):
            p = PAD.match(l)
            if p: pad = pad or int(p[1], 0) >= 8
            elif '*' in l: break
            elif pad and l.strip(): out.append((m[1], l.strip())); break
    return out


def sources(tree, with_store=True):
    """[path] of every piece and drafted header of the tree, plus the port's hand-written dp_store files"""
    fs = glob.glob(os.path.join(tree, 'plat/split/*.c')) + glob.glob(os.path.join(tree, 'plat/notwin/*.h')) + \
        glob.glob(os.path.join(tree, 'arm9/src/*.c')) + glob.glob(os.path.join(tree, 'hg/split/*.c'))
    return sorted(fs + (glob.glob(os.path.join(STORE, '*.c')) if with_store else []))


NUMDECL = re.compile(r'^(?:static |extern )?(?:const )?(?:s32|u32|int|unsigned int)\s+(\w+)\s*(?:=[^;]*)?;', re.M)
PTRDECL = re.compile(r'^(?:static |extern )?(?:const )?(?:struct )?\w+\s*\*+\s*(?:const )?(\w+)\s*(?:=[^;]*)?;|'
                     r'^(?:static |extern )?[\w ]+\(\*\s*(\w+)\)\([^;]*\);', re.M)
EXTNUM = re.compile(r'^\s*extern\s+(?:const\s+)?(?:volatile\s+)?(u32|s32|int|u8|u16|s16|BOOL|unsigned int|enum \w+)\s+(?:const\s+)?(\w+)\s*(\[[^;]*)?;', re.M)
HWLIT = re.compile(r'(?<![\w.])0x0?([4-7][0-9A-Fa-f]{6})\b')
ALLOCLIT = re.compile(r'\b(Heap_Alloc\w*|Heap_Calloc\w*|NARC_AllocAndReadWholeMember\w*|memset|MI_CpuClear\w*|MI_CpuFill\w*)\(([^;]*);')


def ptrvar_rows(texts):
    """{name: files}: a global declared as a 32-bit number in one file and as a pointer in another: a pointer cut in half"""
    num, ptr = collections.defaultdict(set), collections.defaultdict(set)
    for b, t in texts:
        t = host_text(t, True)
        for m in NUMDECL.finditer(t): num[m[1]].add(b)
        for m in PTRDECL.finditer(t): ptr[m[1] or m[2]].add(b)
    return {k: '%s | %s' % (sorted(num[k])[0], sorted(ptr[k])[0]) for k in set(num) & set(ptr) if not re.match(r'unk|pad', k)}


def table_labels(tree):
    """{label of a table of symbol words in the asm: first symbol}"""
    tab = {}
    for f in glob.glob(os.path.join(tree, 'arm9/overlays/*/asm/*.s')) + glob.glob(os.path.join(tree, 'arm9/asm/*.s')):
        lab = None
        for l in open(f, errors='replace'):
            m = re.match(r'^([A-Za-z_]\w*):', l)
            if m: lab = m[1]; continue
            m = re.match(r'\s+\.(?:word|long)\s+(?:[^;]*,\s*)?([A-Za-z_]\w*)', l)
            if m and lab: tab.setdefault(lab, m[1])
    return tab


def ptrtab_rows(tree, files):
    """{table: what}: a table of function or data pointers (in the asm) that a piece declares as numbers: its entries are 8 bytes
    here and the piece reads 4"""
    tab, rows = table_labels(tree), {}
    for f in files:
        t = host_text(open(f, errors="replace").read(), True)
        nf = os.path.join(tree, 'plat/names', os.path.basename(f)[:-2] + '.h')
        nm = dict(re.findall(r'#define (\w+) (\w+)', open(nf, errors='replace').read())) if os.path.exists(nf) else {}
        for ty, n, arr in EXTNUM.findall(t):
            r = nm.get(n, n)
            if r in tab and len(re.findall(r'(?<!&)\b%s\b' % n, t)) > 1:   # (only its address taken: the callee reads it by its own type)
                rows.setdefault(r, '%s%s %s in %s (entry %s)' % (ty, arr, n, os.path.basename(f), tab[r]))
    return rows


def pad_views(text):
    """{struct: its fields} of the private views with a byte pad and no SDK_PORT version"""
    return {m[1]: ' '.join(m[2].split()) for m in re.finditer(r'typedef struct (\w+) \{(.*?)\n\} \1;', host_text(text), re.S)
            if re.search(r'u8 \w+\[0x[0-9A-Fa-f]{1,4}\]', m[2])}


def pad_uses(text, views):
    """[(struct, how)]: the views whose sizeof or stride this file uses (an allocation or an array of the DS size, while the real
    struct holds pointers)"""
    out = []
    for n in set(re.findall(r'\b\w+\b', text)) & set(views):
        u = ['sizeof'] if re.search(r'sizeof\(%s\)' % n, text) else []
        for v in re.findall(r'\b%s \*(\w+)' % n, text):
            if re.search(r'(\b%s\+\+|\+\+%s\b|\b%s \+= |\b%s\[[^\]0]|\(%s \+ )' % (v, v, v, v, v), text): u.append('stride ' + v)
        if u: out.append((n, ','.join(sorted(set(u))) + ': ' + views[n][:70]))
    return out


def size_rows(text):
    """[(function, call)] of the allocations and clears with a literal size of a DS struct"""
    out = []
    for m in FUNC.finditer(host_text(text, True)):
        for c in ALLOCLIT.finditer(m[3] + ';'):
            if 'AT(' not in c[2] and re.search(r',\s*(0x[0-9A-Fa-f]{2,}|[0-9]{2,})\s*\)?\s*$', c[2].rstrip(')')):   # (AT(ds, host) is the judged size)
                out.append((m[1], c[1] + '(' + ' '.join(c[2].split())[:60]))
    return out


def hw_rows(text):
    """[(function, literal)] of the functions that use a DS hardware address (registers, palette, VRAM, OAM) as a number"""
    import pokedp_gen   # the generator turns the registers it knows (and the swap port) into libntr's names: only the rest is left
    return [(m[1], '0x' + h[0]) for m in FUNC.finditer(pokedp_gen.io_regs(host_text(text, True))) for h in [HWLIT.findall(m[3])] if h]


def scan_more(tree, rows):
    """the kinds that read the whole tree: ptrvar, ptrtab, used, size, hw (pieces and the port's dp_store files)"""
    files = sources(tree)
    texts = [(os.path.basename(f), open(f, errors='replace').read()) for f in files]
    for k, v in ptrvar_rows(texts).items(): rows.setdefault(('ptrvar', k), (v.split(' | ')[0], v))
    for k, v in ptrtab_rows(tree, files).items(): rows.setdefault(('ptrtab', k), (v.split(' in ')[-1].split(' ')[0], v))
    views = {}
    for (b, t), f in zip(texts, files):
        if 'plat/notwin' in f: views.update(pad_views(t))   # (the drafted pieces; the views are theirs)
    for (b, t), f in zip(texts, files):
        for kind, fn in (("used", lambda x: pad_uses(host_text(x), views)), ("size", size_rows), ("hw", hw_rows)):
            for n, w in fn(t): rows.setdefault((kind, n), (b, w))


def scan(tree):
    """{(kind, name): (file, what)} over the units the link takes and the private headers."""
    rows, lsf = collections.OrderedDict(), None
    p = os.path.join(tree, 'arm9', 'arm9.lsf')
    if os.path.exists(p): lsf = set(re.findall(r'Object (\S+)\.o', open(p).read()))
    heads = {os.path.basename(f): byte_fields(host_text(open(f, errors='replace').read())) for f in glob.glob(os.path.join(tree, 'plat/notwin/*.h'))}
    for kind, pat, fn in (('raw', 'plat/split/*.c', raw_rows), ('pad', 'plat/notwin/*.h', pad_rows), ('gap', 'plat/notwin/*.h', gap_rows), ('num', 'plat/notwin/*.h', num_rows)):
        for f in sorted(glob.glob(os.path.join(tree, pat))):
            b = os.path.basename(f)
            if kind == 'raw' and lsf is not None and b[:-2] not in lsf: continue
            t = open(f, errors='replace').read()
            more = [set().union(*(heads.get(h, ()) for h in re.findall(r'notwin/(\w+\.h)"', t)))] if kind == 'raw' else []
            for n, w in fn(t, *more): rows.setdefault((kind, n), (b, w))
    for f in sorted(glob.glob(os.path.join(STORE, '*.c'))):   # (f) the port's own files: raw offsets there are the port's to get right
        for n, w in raw_rows(open(f, errors='replace').read(), set()): rows.setdefault(('raw', n), (os.path.basename(f), w))
    scan_more(tree, rows)
    text = '\n'.join(host_text(open(f, errors='replace').read(), True) for p in ('split/*.c', 'notwin/*.h') for f in glob.glob(os.path.join(tree, 'plat', p)))
    uses = collections.Counter(re.findall(r'\b\w+\b', re.sub(r'(typedef struct \w+ \{|^\} \w+;)', '', text, flags=re.M)))
    for k in [k for k in rows if k[0] != 'raw' and not uses[k[1]]]: del rows[k]   # a view nothing uses
    return rows


def read_allow(path):
    out = {}
    for i, l in enumerate(open(path), 1):
        if not l.strip() or l.startswith('#'): continue
        c = l.rstrip('\n').split('\t')
        if len(c) != 4 or c[0] not in KINDS or c[2] not in STATES or not c[3].strip():
            raise ValueError('%s:%d: want KIND, NAME, proven|online|open, WHY' % (path, i))
        out[(c[0], c[1])] = (c[2], c[3])
    return out


def check(rows, allow, strict=False):
    """The problems: rows nobody allowed, allow rows without a match; `strict`: the open rows too."""
    return ['new %s %s (%s): %s' % (*k, *v) for k, v in rows.items() if k not in allow] + \
           ['stale allow row: %s %s' % k for k in allow if k not in rows] + \
           ['open %s %s: %s' % (*k, v[1]) for k, v in allow.items() if strict and v[0] == 'open' and k in rows]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('tree'); ap.add_argument('--open', action='store_true')
    ap.add_argument('--strict', action='store_true', help='an open row is a problem')
    a = ap.parse_args()
    rows, allow = scan(a.tree), read_allow(ALLOW)
    if not glob.glob(os.path.join(a.tree, 'plat/split/*.c')): sys.exit('pokedp_dsoffsets: no plat/split in ' + a.tree)
    bad = check(rows, allow, a.strict)
    for b in bad: print(b)
    if a.open:
        for k, v in allow.items():
            if v[0] == 'open': print('open %s %s: %s' % (*k, v[1]))
    n = collections.Counter((k[0], allow[k][0]) for k in rows if k in allow)
    print('pokedp_dsoffsets: %d problems; %s' % (
        len(bad), '; '.join(k + ''.join(' %d %s' % (n[k, s], s) for s in STATES) for k in KINDS)))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
