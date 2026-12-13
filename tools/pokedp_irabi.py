#!/usr/bin/env python3
"""Diamond/Pearl: no call site hands a callee fewer bits than it reads, read off the compiler's own types.

win64 extends neither an 8/16-bit argument (the caller leaves garbage above it) nor an 8/16-bit result (the callee does), so a
declaration narrower than the definition reads garbage there and is right on Linux. tools/hg_abi_scan.py finds such
declarations in the text and tools/pokedp_abi.py rewrites them; this is the proof for what was built: every unit of a win64
build dir is compiled to LLVM IR (no optimizer; about 12 minutes for the 7,500 units with 8 jobs) and each call is compared
with the definition of the function it links to.

  NARROW  an argument of fewer bits than the definition's parameter
  RET     a result read with more bits than the definition returns

    python3 tools/pokedp_irabi.py --build build/port/win64-dp --ir DIR [-j 8] [--check]

DIR keeps the IR: a unit that is there is not compiled again (a new DIR after a change). --check: exit 1 when a row is left that is
not in tools/hg_abi_exceptions.txt or a constant the definition takes as uintptr_t (32 to 64 bits: x64 clears the upper half)."""
import argparse, collections, glob, json, multiprocessing, os, re, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hg_abi_scan as S  # noqa: E402

NAME = re.compile(r'@(?:"(?:\\01)?([^"]+)"|([\w.$]+))\(')
TYPE = re.compile(r'(?:^|\s)(void|i\d+|ptr|float|double|\[[^\]]*\]|%[\w."]+|\{[^}]*\}|<[^>]*>|\.\.\.)(?=\s|$)')


def compile_unit(job):
    cwd, cmd, src, ll = job
    if os.path.exists(ll):
        return None
    cmd = re.sub(r'^ccache ', '', cmd)
    cmd = re.sub(r' -MD -MQ \S+ -MF \S+', '', cmd)
    cmd = re.sub(r' -o \S+ -c ', ' -o %s.tmp -S -emit-llvm -Xclang -disable-llvm-passes -g0 -w -c ' % ll, cmd)
    r = subprocess.run(cmd, shell=True, cwd=cwd, capture_output=True, text=True)
    if r.returncode == 0:
        os.replace(ll + '.tmp', ll)
        return None
    return src + ': ' + r.stderr[:200]


def pieces(s):
    out, d, cur, q = [], 0, '', False
    for ch in s:
        q ^= ch == '"'
        if not q:
            d += (ch in '([{<') - (ch in ')]}>')
            if ch == ',' and d == 0:
                out.append(cur.strip()); cur = ''
                continue
        cur += ch
    return out + [cur.strip()] if cur.strip() else out


def closing(s, i):
    """the index of the parenthesis that closes the one at i"""
    d, q = 0, False
    for j in range(i, len(s)):
        q ^= s[j] == '"'
        if not q:
            d += (s[j] == '(') - (s[j] == ')')
            if d == 0:
                return j
    return len(s)


def last_type(s):
    t = TYPE.findall(s)
    return t[-1] if t else '?'


def first_type(s):
    m = TYPE.search(s)
    return m.group(1) if m else '?'


def unit(text):
    """(definitions {name: (result, [parameters])} that other units see, [(caller, callee, result, [arguments], result read)])"""
    defs, calls, own = {}, [], set()
    for fn in re.split(r'(?m)^(?=define )', text)[1:]:
        fn = fn.split('\n}', 1)[0]
        head = fn.split('\n', 1)[0]
        m = NAME.search(head)
        name = m.group(1) or m.group(2)
        if ' internal ' in head[:m.start()]:
            own.add(name)
        else:
            defs[name] = (last_type(head[:m.start()]), [first_type(p) for p in pieces(head[m.end():closing(head, m.end() - 1)])])
        for line in fn.split('\n')[1:]:
            res, sep, rest = line.partition(' call ')
            m = NAME.search(rest) if sep else None
            if not m or (m.group(2) or '').startswith('llvm.'):
                continue
            pre = re.sub(r'\([^()]*\)\s*$', '', rest[:m.start()])   # `call i32 (ptr, ...) @f(`: the function type's parameters
            if '(' in pre.replace('range(', ''):
                continue   # a call through a pointer: the name is an argument's
            reg = res.split('=')[0].strip()
            read = bool(reg) and len(re.findall(re.escape(reg) + r'(?![\w.])', fn)) > 1
            calls.append((name, m.group(1) or m.group(2), last_type(pre),
                          [first_type(p) for p in pieces(rest[m.end():closing(rest, m.end() - 1)])], read))
    return defs, [c for c in calls if c[1] not in own]


def read_unit(path):
    return unit(open(path, errors='replace').read())


def bits(t):
    return int(t[1:]) if re.fullmatch(r'i\d+', t) else None


def compare(units):
    """Counter of (kind, function, slot, caller's bits, definition's bits)"""
    defs = collections.defaultdict(list)
    for d, _ in units:
        for n, v in d.items():
            defs[n].append(v)
    rows = collections.Counter()
    for _, calls in units:
        for _, n, res, args, read in calls:
            for dres, dps in defs.get(n, ()):
                for i, (a, b) in enumerate(zip(args, dps)):
                    if bits(a) and bits(b) and bits(a) < bits(b):
                        rows['NARROW', n, i, bits(a), bits(b)] += 1
                if read and bits(res) and bits(dres) and bits(dres) < bits(res):
                    rows['RET', n, 'return', bits(res), bits(dres)] += 1
    return rows


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--build', default='build/port/win64-dp')
    ap.add_argument('--ir', required=True)
    ap.add_argument('-j', type=int, default=int(os.environ.get('BW_JOBS') or 8))
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args(argv)
    ir = os.path.abspath(a.ir)
    os.makedirs(ir, exist_ok=True)
    db = json.loads(subprocess.run(['ninja', '-t', 'compdb'], cwd=a.build, capture_output=True, text=True, check=True).stdout)
    jobs = {e['output']: (os.path.abspath(a.build), e['command'], e['file'], os.path.join(ir, e['output'].replace('/', '_') + '.ll'))
            for e in db if 'libdp' in e['output'] and e['file'].endswith('.c')}
    with multiprocessing.get_context('fork').Pool(a.j) as p:
        bad = [x for x in p.imap_unordered(compile_unit, jobs.values(), 8) if x]
        rows = compare(p.map(read_unit, [j[3] for j in jobs.values() if os.path.exists(j[3])], 20))
    for x in bad:
        print('NOT COMPILED', x)
    left, exc = 0, S.exceptions()
    for (kind, n, slot, x, y), k in sorted(rows.items(), key=str):
        why = 'exception' if n in exc else 'uintptr_t' if (x, y) == (32, 64) else ''
        left += not why
        print(kind, n, slot, 'i%d' % x, 'i%d' % y, 'x%d' % k, why, sep='\t')
    print('%d units, %d rows, %d left' % (len(jobs), len(rows), left))
    return 1 if a.check and (left or bad or not jobs) else 0


if __name__ == '__main__':
    sys.exit(main())
