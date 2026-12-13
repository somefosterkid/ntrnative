#!/usr/bin/env python3
"""Diamond/Pearl: the arguments a piece's call leaves out because the DS still has them in their registers.

A matched draft may write `f();` for a function that takes the caller's own first argument: the DS code is the same, r0
holds it already. A PC compiler gives the callee whatever its register held. tools/pokedp_args.py finds these (its ARITY
rows); port/dp_args.tsv says what each call has to pass (read from the DS code: what the register holds at the call), and
tools/pokedp_gen.py writes it into the generated tree: the function's declaration in that file loses its parameter list,
the calls get the rest of their arguments.

    from pokedp_fwdargs import apply; apply(WORK)
    python3 tools/pokedp_fwdargs.py --check [WORK]      # every row finds its file and a short call (the clean tree: patches on)"""
import os, re, sys

TABLE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'port', 'dp_args.tsv')


def rows(path=TABLE):
    out = []
    for line in open(path):
        if line.strip() and not line.startswith('#'):
            out.append(line.rstrip('\n').split('\t'))
    return out


def find(work, name):
    for d in ('plat/split', 'arm9/src'):
        p = os.path.join(work, d, name + '.c')
        if os.path.exists(p):
            return p
    return None


def call_end(text, i):
    """text[i] is the opening parenthesis: (index of the closing one, number of arguments)"""
    depth = commas = 0
    for j in range(i, len(text)):
        c = text[j]
        if c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
            if not depth:
                inner = text[i + 1:j].strip()
                return j, 0 if inner in ('', 'void') else commas + 1
        elif c == ',' and depth == 1:
            commas += 1
    raise ValueError('unbalanced call')


def fix(text, func, have, add):
    """the text with `func`'s declaration unprototyped and the missing arguments in its calls: (text, calls changed)"""
    add = [a.strip() for a in add.split(' | ')]
    out, pos, n = [], 0, 0
    for m in re.finditer(r'\b%s\(' % re.escape(func), text):
        end, args = call_end(text, m.end() - 1)
        line = text[text.rfind('\n', 0, m.start()) + 1:m.start()]
        out.append(text[pos:m.end()])
        if re.match(r'[A-Za-z_][\w *]*$', line) and text[end + 1:end + 2] == ';' and line.split()[0] != 'return':   # a declaration
            out.append('')
        elif args == have:
            inner = text[m.end():end].strip()
            out.append((inner + ', ' if have else '') + add[min(n, len(add) - 1)])
            n += 1
        else:
            out.append(text[m.end():end])
        pos = end
    return ''.join(out) + text[pos:], n


def apply(work, table=None, write=True):
    """the rows that did not find their call (a patch or the original changed)"""
    bad = []
    for name, func, have, add in table if table is not None else rows():
        path = find(work, name)
        if path is None:
            bad.append((name, func, 'no such file'))
            continue
        text = open(path, encoding='latin-1').read()
        new, n = fix(text, func, int(have), add)
        if not n:
            bad.append((name, func, 'no call with %s arguments' % have))
        elif write:
            with open(path, 'w', encoding='latin-1') as f:
                f.write(new)
    return bad


if __name__ == '__main__':
    a = [x for x in sys.argv[1:] if not x.startswith('-')]
    if '--check' not in sys.argv or not a:
        sys.exit(__doc__)
    b = apply(a[0], write=False)
    for r in b:
        print('pokedp_fwdargs: %s: %s: %s' % r)
    print('pokedp_fwdargs: %d rows, %d without their call' % (len(rows()), len(b)))
    sys.exit(1 if b else 0)
