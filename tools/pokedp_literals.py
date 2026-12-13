#!/usr/bin/env python3
"""tools/pokedp_literals.py: the pieces' literals that are Diamond/Pearl's on the DS and Platinum's in the C.

A piece of plat/split is Platinum's C with one function kept. Its names header can say `/* dedata: FUNC+off=LABEL+off */`:
the DS build drops the data the piece's C makes (a local's initializer, a static table, a string) and has the function read
the D/P label. So the values in the C were never compared with the ROM's, and some are Platinum's: the opening's char
transfer had room for 1 task where D/P has 5. The PC compiles the C's values.

port/dp_literals.tsv lists the ones that differ (piece, variable, size, label). pokedp_gen.py calls apply(), which makes each
read the label, which tools/pokedp_asm.py's dp_data.o has, filled from the player's ROM for either game:
  T v = {...};                the label's bytes are copied over v right after it (a size that differs is a compile error)
  static const T v[] = {...}; v is the label
  "name"                      (variable column: the string itself) the label
A literal with pointers in it can't be listed: the host's are wider.

    python3 tools/pokedp_literals.py --check [WORK]     # every row finds its literal; nothing written
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WORK = os.path.join(ROOT, 'build/pokediamond')
TABLE = os.path.join(ROOT, 'port/dp_literals.tsv')


def rows(path=TABLE):
    """[(piece, variable, bytes, label)]"""
    out = []
    for l in open(path):
        if l.strip() and not l.startswith('#'):
            piece, var, n, label = l.rstrip('\n').split('\t')
            out.append((piece, var, int(n), label))
    return out


def end_of_init(text, i):
    """The index after the `;` that ends the initializer whose `{` is at i."""
    d = 0
    while True:
        d += {'{': 1, '}': -1}.get(text[i], 0)
        i += 1
        if d == 0:
            break
    return text.index(';', i) + 1


def rewrite(text, var, n, label):
    """`text` with the literal of `var` read from `label`; None when there is not exactly one."""
    if var.startswith('"'):
        if text.count(var) != 1:
            return None
        return text.replace(var, '({ extern const char dplit_s[] __asm__("%s"); dplit_s; })' % label)
    pat = re.compile(r'(?m)^([ \t]*)((?:static |const )*)((?:struct |union )?(?:\w+|\{[^{}]*\}))(\s+)%s((?:\[[^\]]*\])*)\s*=\s*\{' % re.escape(var))
    ms = list(pat.finditer(text))
    if len(ms) != 1:
        return None
    m = ms[0]
    end = end_of_init(text, m.end() - 1)
    if 'static' in m[2]:
        rest = ''.join(re.findall(r'\[[^\]]*\]', m[5])[1:])
        count = '' if m[3].endswith('}') else '%d / sizeof(%s%s)' % (n, m[3], rest)   # (an unnamed struct's stays open)
        dim = m[5] and '[%s]%s' % (count, rest)
        return '%s%sextern const %s%s%s%s __asm__("%s");%s' % (text[:m.start()], m[1], m[3], m[4], var, dim, label, text[end:])
    if 'const' in m[2]:
        return None
    add = (' _Static_assert(sizeof(%s) == %d, "dp_literals.tsv"); { extern const char dplit_%s[] __asm__("%s"); '
           '__builtin_memcpy(&%s, dplit_%s, %d); }' % (var, n, var, label, var, var, n))
    return text[:end] + add + text[end:]


def apply(work=WORK, table=TABLE, write=True):
    bad, files = [], {}
    for piece, var, n, label in rows(table):
        p = os.path.join(work, 'plat/split/%s.c' % piece)
        if p not in files:
            files[p] = open(p, encoding='latin-1').read() if os.path.exists(p) else ''
        new = rewrite(files[p], var, n, label)
        if new is None:
            bad.append('%s:%s' % (piece, var))
        else:
            files[p] = new
    if bad:
        raise SystemExit('pokedp_literals: rows whose literal is not there (once): ' + ' '.join(bad))
    if write:
        for p, t in files.items():
            open(p, 'w', encoding='latin-1').write(t)
    return len(files)


if __name__ == '__main__':
    if '--check' not in sys.argv:
        sys.exit(__doc__)
    a = [x for x in sys.argv[1:] if x != '--check']
    print('pokedp_literals: %d pieces, %d literals' % (apply(a[0] if a else WORK, write=False), len(rows())))
