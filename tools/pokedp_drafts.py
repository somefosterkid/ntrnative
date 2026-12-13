#!/usr/bin/env python3
"""Diamond/Pearl: the C that no byte check proves, next to the ROM's code of the same function.

Every unit of port/files.tsv is linked into the DS ROM, so its C is proven by the bytes. Two groups are not: the functions of
port/game/dp_store (the decomp had no match when it was handed over) and the C of pret's `#ifdef NONMATCHING` blocks, whose DS side
is assembly. A draft there can be empty, can read a byte with the wrong sign or shift a number the wrong way, and it still builds.
This compiles each of them for the DS's own processor (clang, 32-bit ARM, Thumb, the unit's flags), disassembles the ROM's function,
and compares what does not depend on the compiler:

  calls   the functions called, with how often
  loads   the width and sign of each load, with its offset (the stack is left out)
  stores  the width of each store, with its offset
  shift   only one side shifts right arithmetically, or only one logically
  const   numbers (literal pool and immediates over 16) that only one side has

One line per function and kind: what only the ROM has (-) and what only the C has (+). A row is a question, not a fault: the two
compilers keep a pointer in a register at another offset, and widen or fold differently. docs/port-worker.md "Diamond/Pearl: drafts".

  python3 tools/pokedp_drafts.py [--work build/pokediamond] [--list] [--asm DIR] [FUNCTION...]
      --list: only the functions and their files; --asm DIR: both disassemblies, NAME.rom.s and NAME.c.s
"""
import argparse, collections, glob, os, re, struct, subprocess, sys, tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEF = re.compile(r'^(?!static inline|extern|typedef|#)[A-Za-z_][\w \t*]*?\b(\w+)\([^;{}]*\)\s*\{', re.M)
BLOCK = re.compile(r'^#\s*ifdef NONMATCHING\b[^\n]*\n(.*?)^#\s*(?:else|endif)\b', re.M | re.S)
LOADS, STORES = ('ldr', 'ldrb', 'ldrh', 'ldrsb', 'ldrsh'), ('str', 'strb', 'strh')
TARGET = ['--target=armv5te-none-linux-gnueabi', '-mthumb', '-mfloat-abi=soft', '-Oz', '-fno-inline', '-fno-builtin', '-fno-vectorize',
          '-fno-jump-tables', '-fno-stack-protector', '-fno-pic', '-w']
SAME = {'_ll_mul': '__aeabi_lmul', 'MIi_CpuClearFast': 'MI_CpuClearFast', 'MI_CpuFill8': 'MI_CpuClear8'}   # (one helper, two names)
ALIAS = {'PartyGaugeData_New': 'ov11_022569DC', 'TownMapContext_Init': 'TownMap_Init'}   # the C's name: port/dp_symbols.tsv's


def functions(text, blocks):
    """The functions text defines: all of them, or those inside `#ifdef NONMATCHING`."""
    parts = BLOCK.findall(text) if blocks else [text]
    return [m[1] for p in parts for m in DEF.finditer(p) if m[1] not in ('if', 'while', 'for', 'switch')]


def drafts(work):
    """[(function, file, is it one of dp_store's)]"""
    out = []
    for f in sorted(glob.glob(os.path.join(ROOT, 'port/game/dp_store/*.c'))):
        out += [(n, f, True) for n in functions(open(f, errors='replace').read(), False)]
    for top in ('arm9/src', 'arm9/overlays'):
        for d, _, fs in sorted(os.walk(os.path.join(work, top))):
            for f in sorted(x for x in fs if x.endswith('.c')):
                t = open(os.path.join(d, f), errors='replace').read()
                if 'NONMATCHING' in t:
                    out += [(n, os.path.join(d, f), False) for n in functions(t, True)]
    return out


def facts(lines):
    """What an ARM listing (`op operands`, one per line) does, as {kind: Counter}."""
    f = collections.defaultdict(collections.Counter)
    for l in lines:
        op, _, a = l.partition(' ')
        a = re.sub(r'\s+', ' ', a.strip())
        op = re.sub(r'\.[nw]$', '', op)
        if op in ('bl', 'blx') and not re.match(r'r\d+$', a):
            f['calls'][SAME.get(a, a)] += 1
        elif op in ('bl', 'blx', 'bx') and a != 'lr':
            f['calls']['(pointer)'] += op != 'bx'
        elif op in LOADS + STORES and '[' in a:
            m = re.search(r'\[(\w+)(?:, ?(#?)(-?\w+))?\]', a)
            if not m or m[1] in ('sp', 'pc', 'r13', 'r7' if '--r7' in l else 'sp'):
                continue
            f['loads' if op in LOADS else 'stores']['%s %s' % (op, m[3] and m[2] and hex(int(m[3], 0)) or ('[r]' if m[3] else '0x0'))] += 1
        elif op in ('asrs', 'asr', 'lsrs', 'lsr'):
            f['shift'][op[:3]] += 1
        m = re.search(r'(?:#|=)(-?(?:0x[0-9a-f]+|\d+))$', a)
        if m and '[' not in a and op[:3] not in ('lsl', 'lsr', 'asr', 'add', 'sub') and not op.startswith('b'):
            v = int(m[1], 0) & 0xffffffff
            if v > 16 and not 0x01ff8000 <= v < 0x02400000:   # (an address is a number in the ROM, a name in the C)
                f['const'][hex(v)] += 1
    return f


def differ(rom, c):
    """[(kind, only the ROM's, only the C's)]: calls and stores of a width with their count, the rest as sets."""
    out = []
    for k in ('calls', 'loads', 'stores', 'shift', 'const'):
        a, b = rom[k], c[k]
        lo, hi = (sorted((a - b).elements()), sorted((b - a).elements())) if k == 'calls' else (sorted(set(a) - set(b)), sorted(set(b) - set(a)))
        if lo or hi:
            out.append((k, lo, hi))
    return out


class Rom:
    def __init__(self, path):
        import capstone
        import pokedp_calls as K
        self.mods, _ = K.read_rom(path)
        syms = K.read_map(os.path.join(ROOT, 'port/dp_symbols.tsv'))
        self.by = {n: (r, a, s) for n, r, a, s in syms}
        self.at, self.any = {}, {}
        for n, r, a, s in syms:
            self.at.setdefault((r, a), n)
            self.any.setdefault(a, n)
        self.md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)

    def name(self, r, a):
        return self.at.get((r, a & ~1)) or self.at.get((-1, a & ~1)) or self.any.get(a & ~1)

    def listing(self, fn):
        r, a, s = self.by[fn]
        base, img = self.mods[r]
        word = lambda x: struct.unpack_from('<I', img, x - base)[0]
        pool, out, x = set(), [], a
        while x < a + s:
            if x in pool:
                x += 4
                continue
            i = next(self.md.disasm(img[x - base:x - base + 4], x), None)
            if i is None:
                x += 2
                continue
            op, at = i.op_str, None
            if i.mnemonic == 'ldr' and '[pc' in op:
                m = re.search(r'#(\w+)', op)
                at = ((x + 4) & ~3) + (int(m[1], 0) if m else 0)
                pool.add(at)
                op = '%s, =%s' % (op.split(',')[0], self.name(r, word(at)) or hex(word(at)))
            elif i.mnemonic in ('bl', 'blx') and op[0] == '#':
                op = self.name(r, int(op[1:], 0)) or op
            out.append('%s %s' % (i.mnemonic, op))
            x += i.size
        return out


def c_listing(fn, asm):
    """The function's lines of clang's assembly text, literal pool loads with their value."""
    m = re.search(r'^%s:\s*(?:@[^\n]*)?\n(.*?)^\.Lfunc_end' % re.escape(fn), asm, re.M | re.S)
    if not m:
        return None
    pool, lab = {}, None
    for l in m[1].split('\n'):
        if re.match(r'\.L\w+:', l):
            lab = l.split(':')[0]
        elif lab and (w := re.match(r'\s+\.long\s+(\S+)', l)):
            pool.setdefault(lab, w[1])
    out = []
    for l in m[1].split('\n'):
        l = l.split('@')[0].strip().replace('\t', ' ')
        if l and l[0] != '.' and not l.endswith(':'):
            l = re.sub(r'(ldr \w+), (\.L\w+)$', lambda k: '%s, =%s' % (k[1], hex(int(pool[k[2]], 0) & 0xffffffff) if re.match(r'-?\d', pool.get(k[2], 'x'))
                                                                     else pool.get(k[2], '?')), l)
            out.append(l)
    return out


def compile_c(path, store, work):
    """clang's ARM assembly text of a file, with the flags port/meson.build gives it; (text, errors)"""
    import pokedp_cc as C
    us = C.units(work)
    if store:
        gs = C.groups(us)
        u = next(l[0] for k, l in gs if set(k[1]) == set(gs[0][0][1]) | {'plat/build_dp'} and k[2] == gs[0][0][2])
        src = path
    else:
        u = next(x for x in us if os.path.join(work, x['file']) == path)
        src = os.path.join(work, u['src'])
    args = [a for a in C.unit_args(u, 'D', work) if not re.match(r'-(?:m(?!thumb)|W|g|O|fsyntax|f(?:sanitize|pic|PIC|cf-))', a)]
    args = [a for a in args if a not in ('-c', src, path, os.path.join(work, u['src']), u['src'])]
    with tempfile.TemporaryDirectory() as t:   # (the host's C headers, and the 32-bit stubs list it has no file for)
        os.makedirs(t + '/gnu')
        os.makedirs(t + '/bits')
        open(t + '/gnu/stubs-32.h', 'w').close()
        with open(t + '/bits/floatn.h', 'w') as f:   # (x86's has a 128-bit float, which ARM lacks)
            f.write(''.join('#define __HAVE_%s 0\n' % x for x in ('FLOAT128', 'DISTINCT_FLOAT128', 'FLOAT64X', 'FLOAT64X_LONG_DOUBLE'))
                    + '#include <bits/floatn-common.h>\n')
        host = ['-Dregparm(n)=', '-D__regparm__(n)=', '-D_Static_assert(...)=', '-ferror-limit=0', '-isystem', t] + [x for d in sorted(glob.glob('/usr/include/*-linux-gnu')) for x in ('-idirafter', d)]
        p = subprocess.run(['clang'] + args + TARGET + host + ['-S', '-o', '-', src], capture_output=True, text=True, errors='replace', cwd=work)
    return p.stdout, p.stderr


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('only', nargs='*')
    ap.add_argument('--work', default=os.path.join(ROOT, 'build/pokediamond'))
    ap.add_argument('--rom', default=os.path.join(ROOT, 'orig/baserom_d_us.nds'))
    ap.add_argument('--list', action='store_true')
    ap.add_argument('--asm', metavar='DIR')
    a = ap.parse_args()
    work = os.path.abspath(a.work)
    l = [x for x in drafts(work) if not a.only or x[0] in a.only]
    if a.list:
        for n, f, _ in l:
            print('%s\t%s' % (n, os.path.relpath(f, work if f.startswith(work) else ROOT)))
        return
    rom, done, bad, rows = Rom(a.rom), {}, 0, 0
    for n, f, store in l:
        if f not in done:
            done[f] = compile_c(f, store, work)
            if a.asm and done[f][1]:
                os.makedirs(a.asm, exist_ok=True)
                with open(os.path.join(a.asm, 'errors.txt'), 'a') as o:
                    o.write(done[f][1])
        c = c_listing(n, done[f][0])
        n0, n = n, ALIAS.get(n, n)
        if n not in rom.by or c is None:
            bad += 1
            print('%s\t%s' % (n0, 'no address in port/dp_symbols.tsv' if n not in rom.by else 'not compiled: ' + (re.findall(r'error: .*', done[f][1]) or ['?'])[0]))
            continue
        r = rom.listing(n)
        if a.asm:
            os.makedirs(a.asm, exist_ok=True)
            for e, t in (('rom', r), ('c', c)):
                with open(os.path.join(a.asm, '%s.%s.s' % (n, e)), 'w') as o:
                    o.write('\n'.join(t) + '\n')
        for k, lo, hi in differ(facts(r), facts(c)):
            rows += 1
            print('%s\t%s\t-%s\t+%s' % (n, k, ' '.join(x.replace(' ', ':') for x in lo), ' '.join(x.replace(' ', ':') for x in hi)))
    print('# %d functions, %d rows, %d not compared' % (len(l), rows, bad), file=sys.stderr)


if __name__ == '__main__':
    main()
