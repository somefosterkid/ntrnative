#!/usr/bin/env python3
"""tools/pokedp_statics.py: one memory for a file static of Diamond/Pearl's C, however many pieces use it.

The C of one Platinum or HeartGold file is many pieces (plat/split/FILE__FUNC.c), each its own object. A static of the file is
then, on the PC, as many variables as there are pieces, plus the assembly's label where a piece names that (`#define sX LABEL`
in its names header, a drafted piece's `extern T LABEL`, or the DS build's `/* dedata: FUNC+off=LABEL+off */`). The DS link has
one of them. The main menu wrote its state to one and read the other.

tools/pokedp_gen.py calls apply() on the patched tree:
  - `T sX __asm__("dp_FILE_sX")` (the port's shared name, often with no definition at all) takes the label's name when a names
    header of the piece, or of the file's other pieces, says which label sX is, or when the assembly has a label of that name
  - port/dp_statics.tsv has the ones no header says:
      static FILE VAR LABEL OFF   every piece's `static T VAR` (or its shared name) is the memory at LABEL + OFF
      known NAME                  the check's finding is right as it is (the line's comment says why)
    OFF is the HOST's offset (a struct view's, with its 8-byte pointers).
tools/pokedp_asm.py calls asm_aliases() for each assembly file: the labels + offsets get their symbols there.
The definitions in C stay weak: the assembly's memory (twice the DS's size) wins, or the C's own when no assembly has the label.

    python3 tools/pokedp_statics.py --check [WORK]     # the statics that still have more than one memory, or none
"""
import collections, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WORK = os.path.join(ROOT, 'build/pokediamond')
TABLE = os.path.join(ROOT, 'port/dp_statics.tsv')
LABEL = r'(?:ov\d\d_|UNK_)02[0-9A-F]{6}'


def rows(path=TABLE):
    out = []
    for l in open(path):
        if l.strip() and not l.startswith('#'):
            f = l.rstrip('\n').split('\t')
            out.append(('static', f[1], f[2], f[3], int(f[4], 0)) if f[0] == 'static' else tuple(f[:3]))
    return out


def tu(stem):
    return stem.split('__')[0]


def shared(file, var):
    return 'dp_%s_%s' % (file, var)


def name(label, off, file, var):
    """The symbol of a static row."""
    return label if not off else shared(file, var)


def read(work, sub, ext):
    return {os.path.basename(p)[:-len(ext)]: open(p, encoding='latin-1').read()
            for p in sorted(glob.glob(os.path.join(work, sub, '*' + ext)))}


def asm_labels(work):
    """{label: section} of the tree's assembly."""
    out = {}
    for p in sorted(glob.glob(os.path.join(work, 'arm9/**/*.s'), recursive=True)):
        s = 'text'
        for l in open(p, encoding='latin-1'):
            m = re.match(r'\s*(?:\.section\s+)?\.(bss|data|rodata|text)\b', l)
            if m:
                s = m[1]
            m = re.match(r'(\w+):', l)
            if m:
                out[m[1]] = s
    return out


def c_defs(texts):
    """Names defined with data at file scope, not static."""
    return {m[1] for t in texts for m in
            re.finditer(r'(?m)^(?!extern|static|typedef|return|#)\w[\w ]*?[ *]+(\w+)(?:\[[^\]\n]*\])*\s*=', t)}


ASMNAME = re.compile(r'(?m)^((?:extern )?[^\n;(){}#]*?\b(\w+)(?:\[[^\]\n]*\])* __asm__\(")(dp_\w+)("\))')


def names_of(nam):
    """({(piece, var): label}, {(file, var): {label}}) of the names headers."""
    own, by = {}, collections.defaultdict(set)
    for s, t in nam.items():
        for m in re.finditer(r'(?m)^#define (\w+) (%s)$' % LABEL, t):
            own[s, m[1]] = m[2]
            by[tu(s), m[1]].add(m[2])
    return own, by


def labels(txt, nam, sec, cdef):
    """{shared name: label} for the names whose label is known."""
    own, by = names_of(nam)
    gdef = {v: l for (_, v), l in own.items()}
    seen = collections.defaultdict(list)
    for s, t in txt.items():
        for m in ASMNAME.finditer(t):
            seen[m[3]].append((s, m[2]))
    out = {}
    for k, l in seen.items():
        c = {by_l for s, v in l for by_l in ([own[s, v]] if (s, v) in own else by.get((tu(s), v), ()))}
        if len(c) > 1:   # (two objects' names: a variable is in .bss or .data)
            c = {x for x in c if sec.get(x) in ('bss', 'data')}
        if not c:
            c = {gdef.get(v, v) for _, v in l if v in sec or v in cdef}   # (a C definition's link name is its names header's label)
        if len(c) == 1:
            out[k] = c.pop()
    return out


def rename(text, var, sym):
    """Every file-scope declaration of `var` in a piece with the asm name `sym`; a static one becomes a weak definition."""
    pat = re.compile(r'\b%s((?:\[[^\]\n]*\])*)((?:\s+ATTRIBUTE_ALIGN\(\d+\))?)((?: __asm__\("\w+"\))?)((?: __attribute__\(\(weak\)\))?)(?=\s*[=;])'
                     % re.escape(var))
    i = 0
    while True:
        m = pat.search(text, i)
        if not m:
            return text
        a = text.rfind('\n', 0, m.start()) + 1
        if text[a:m.start()].startswith('} '):   # (a struct's: where it begins)
            a = max(text.rfind('\n' + k, 0, a) for k in ('static struct', 'extern struct', 'struct', 'typedef')) + 1
        head = text[a:m.start()]
        if not re.match(r'(static |extern )?[A-Za-z]', head) or re.match(r'typedef|return\b|#', head) or (head.count('{') != head.count('}')):
            i = m.end()
            continue
        ext = head.startswith('extern ')
        head = re.sub(r'^static ', '', head)
        new = '%s%s%s __asm__("%s")%s%s' % (head, var, m[1], sym, '' if ext else ' __attribute__((weak))', m[2])
        text = text[:a] + new + text[m.end():]
        i = a + len(new)


def apply(work=WORK, table=TABLE):
    """Rewrites the pieces; the number of files changed."""
    txt, nam = read(work, 'plat/split', '.c'), read(work, 'plat/names', '.h')
    old = dict(txt)
    bad = []
    for r in rows(table):
        if r[0] == 'static':
            _, file, var, label, off = r
            for s in [s for s in txt if tu(s) == file or s == file]:
                txt[s] = rename(txt[s], var, name(label, off, file, var))
            if not any(txt[s] != old[s] for s in txt if tu(s) == file or s == file):
                bad.append('%s:%s' % (file, var))
    if bad:
        raise SystemExit('pokedp_statics: rows with no such variable: ' + ' '.join(bad))
    mine = {name(l, o, f, v) for _, f, v, l, o in (r for r in rows(table) if r[0] == 'static')}
    lab = labels(txt, nam, asm_labels(work), c_defs(txt.values()))
    for s, t in txt.items():
        if '"dp_' in t:
            txt[s] = ASMNAME.sub(lambda m: m[1] + (m[3] if m[3] in mine else lab.get(m[3], m[3])) + m[4], t)
    n = 0
    for s in txt:
        if txt[s] != old[s]:
            open(os.path.join(work, 'plat/split', s + '.c'), 'w', encoding='latin-1').write(txt[s])
            n += 1
    return n


def asm_aliases(text, table=TABLE):
    """The (symbol, label, offset) an assembly file has to define."""
    al = []
    for r in rows(table):
        if r[0] == 'static' and r[4] and re.search(r'(?m)^%s:' % r[3], text):
            al.append((shared(r[1], r[2]), r[3], r[4]))
    return sorted(set(al))


def used(text, var):
    """Is `var` read or written in the piece's code (not only declared)?"""
    return bool(re.search(r'(?m)^[ \t]+.*\b%s\b' % re.escape(var), re.sub(r'(?s)/\*.*?\*/|//[^\n]*', '', text)))


def check(work=WORK, table=TABLE):
    """[line] of the statics with more than one memory, or none, in the generated tree."""
    txt, nam, sec = read(work, 'plat/split', '.c'), read(work, 'plat/names', '.h'), asm_labels(work)
    out, defs, use = [], set(), collections.defaultdict(set)
    tab = {(shared(f, v), l) for _, f, v, l, o in (r for r in rows(table) if r[0] == 'static')}
    cdef = c_defs(txt.values())
    for s, t in txt.items():
        for m in ASMNAME.finditer(t):
            if 'extern ' not in m[1]:
                defs.add(m[3])
            elif used(t, m[2]):
                use[m[3]].add(s)
    defs |= {k for k, _ in tab}
    for k in sorted(set(use) - defs):
        out.append('no memory: %s (%s)' % (k, sorted(use[k])[0]))
    who = collections.defaultdict(set)   # label -> pieces that name it in C
    for s in txt:
        own = {m[1]: m[2] for m in re.finditer(r'(?m)^#define (\w+) (%s)$' % LABEL, nam.get(s, ''))}
        for v, l in own.items():
            if used(txt[s], v) and not re.search(r'\b%s[^\n;]*__asm__\("(?!%s")' % (v, l), txt[s]):
                who[l].add(s)
        for l in set(re.findall(r'\b%s\b' % LABEL, txt[s])):
            who[l].add(s)
    seen = set()
    for s, t in sorted(nam.items()):
        for l in sorted(set(re.findall(r'/\* dedata: \w+\+\w+=(%s)\+' % LABEL, t))):
            if sec.get(l) not in ('bss', 'data') or s in who[l] or not who[l] or any(x[1] == l and x[0] in txt.get(s, '') for x in tab):
                continue
            out.append('two memories: %s in %s, and in %s' % (l, s, sorted(who[l])[0]))
    st = collections.defaultdict(list)
    for s, t in txt.items():
        for m in re.finditer(r'(?m)^static (?!const\b|inline\b)[\w ]+?[ *]+(\w+)(?:\[[^\]\n]*\])*(?:\s+ATTRIBUTE_ALIGN\(\d+\))?\s*(=\s*[^{\s]|;)', t):
            if used(t, m[1]) and '__asm__' not in m[0]:
                st[tu(s), m[1]].append(s)
        for m in re.finditer(r'(?ms)^static struct[^;(){}]*\{[^{}]*\} (\w+);', t):
            st[tu(s), m[1]].append(s)
    for (f, v), l in sorted(st.items()):
        if len(l) > 1:
            if re.search(r'(?m)^#(?:else|if)[^\n]*\nstatic [^\n;]*\b%s\b' % v, txt[l[0]]):
                continue   # (the DS side of an #ifdef whose other side has the shared name)
            out.append('a static in %d pieces: %s:%s' % (len(l), f, v))
    known = {r[1] for r in rows(table) if r[0] == 'known'}
    return [l for l in out if not known & set(re.split(r'[\s,:]+', l))]


if __name__ == '__main__':
    if '--check' not in sys.argv:
        sys.exit(__doc__)
    a = [x for x in sys.argv[1:] if x != '--check']
    res = check(a[0] if a else WORK)
    print('\n'.join(res + ['pokedp_statics: %d problems' % len(res)]))
    sys.exit(bool(res))
