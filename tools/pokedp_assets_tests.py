#!/usr/bin/env python3
"""Tests for tools/pokedp_assets.py (no ROM, no build): where a row's symbol lands in an assembly label (a whole label, a run
of numbers after a pointer, inside a line), a number that reads 0 spelled so it stays a number, and a C table made writable,
moved out of its function and registered. With the vendored tree: every row of both games names a table that is there.

    python3 tools/pokedp_assets_tests.py        # prints "ok" per test, exits 1 on a failure
"""
import os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pokedp_assets as A  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TREE = os.path.join(ROOT, 'third_party/pokediamond')
BAD = []


def ok(what, cond):
    print(('ok   ' if cond else 'FAIL ') + what)
    if not cond:
        BAD.append(what)


def row(k, obj, off, n, path='a.s'):
    return (k, path, obj, off, n, '%s:%s' % (path, obj) + ('+%d' % off if off else ''), 'u8')


def asm():
    text = '\t.rodata\nfoo:\n\t.byte 0, 0\n\t.byte 0, 0\nbar:\n\t.word fn, 0, 0\n\t.word fn\n\t.word 0x0\n'
    out, found = A.asm_mark(text, [row(1, 'foo', 0, 4), row(2, 'bar', 4, 8), row(3, 'bar', 16, 4)])
    lines = out.split('\n')
    ok('asm: all rows found', len(found) == 3)
    ok('asm: a whole label', lines[lines.index('foo:') + 2] == '\t.set dpasset_1, .')
    at = lines.index('\t.set dpasset_2, .')
    ok('asm: a run inside a line', lines[at - 2] == '\t.word fn' and lines[at + 1] == '\t.word 0x00, 0x00')
    at = lines.index('\t.set dpasset_3, .')
    ok('asm: a run on its own line', lines[at + 1] == '\t.word 0x00')
    ok('asm: a row over a pointer or past the end is not placed',
       A.asm_mark(text, [row(1, 'bar', 0, 8), row(2, 'foo', 0, 5)])[1] == [])


def c():
    text = ('static const u8 sA[2] = { 0, 0 };\nconst u16 sB[] = { 0 };\nint f(int i)\n{\n    static const u8 t[] = { 0, 0, 0 };\n'
            '    return t[i] + sA[i];\n}\n')
    rs = [row(0, 'sA', 0, 2, 'x.c'), row(1, 'sB', 0, 2, 'x.c'), row(2, 't', 0, 3, 'x.c')]
    out, glob, miss = A.c_mark('x.c', text, rs)
    ok('c: const dropped, linkage kept', 'static u8 sA[2] __attr' in out and '\nu16 sB[] __attr' in out)
    ok('c: in .data, not .bss', out.count('__attribute__((section(BWPORT_DATA_SECTION))) =') == 3)
    ok("c: a function's table at file scope", out.index('hgasset_f_t[] __attr') < out.index('int f(int i)') and 'return hgasset_f_t[i]' in out)
    ok('c: registered for both games', out.count('PORT_AssetAdd("ADAE"') == 3 and out.count('PORT_AssetAdd("APAE"') == 3)
    ok('c: sizes checked', '_Static_assert(sizeof(sB) == 2' in out)
    ok('c: the file-scope names', glob == ['sB'] and not miss)
    reg = A.reg_c([row(0, 'sA', 0, 2, 'x.s'), row(1, 'sB', 4, 7, 'x.s')])
    n = reg.split('".bwhro"', 1)[1]
    ok('asm: the sizes the constructor reads are not in a section the ROM fill zeroes', 'kSize[] = {\n    2, 7,\n' in n and 'kSize[i]' in n)
    ok('c: a table that is gone is reported', len(A.c_mark('x.c', text, [row(0, 'sZ', 0, 2, 'x.c')])[2]) == 1)


def anonymous():
    text = 'int a;\nstatic const struct {\n    u8 x;\n    u8 y;\n} sP[] = {\n    { 0, 0 },\n};\n\nint f(void) { return sP[0].x; }\n'
    out = A.c_mark('x.c', text, [row(0, 'sP', 0, 2, 'x.c')])[0]
    ok('c: const before an unnamed struct', 'const struct' not in out and 'static struct {\n    u8 x;' in out and '} sP[] __attribute__((section(BWPORT_DATA_SECTION))) = {' in out)
    two = 'const T a = { 0 };\nvoid g(void) { }\nconst u8 b[] = { 0 };\n'
    out = A.c_mark('x.c', two, [row(0, 'b', 0, 1, 'x.c')])[0]
    ok('c: the function before a table is not its type', 'const T a' in out and 'void g(void) { }\nu8 b[]' in out)


def pointers():
    r = (0, 'x.c', 'sT', 0, 16, 'x.c:sT', 'u32,ptr')
    out, _, _ = A.c_mark('x.c', 'const T sT[2] = { { 0, f }, { 0, g } };\n', [r])
    ok('c: a table with pointers has the host\'s size and the row\'s layout', 'sizeof(sT) == 32' in out and '"u32,ptr");' in out)
    ds, host = bytes.fromhex('01000000aabbccdd02000000aabbccdd'), bytes.fromhex('01' + '00' * 7 + 'ee' * 8 + '02' + '00' * 7 + 'ff' * 8)
    ok('check: pointers left out', A.numbers(ds, 'u32,ptr', 4) == A.numbers(host, 'u32,ptr', 8) == bytes.fromhex('0100000002000000'))
    ok('c: a declaration with an assembly name', A.unconst_decls('extern const T a[2] __asm__("b");\n', 'a') ==
       'extern T a[2] __asm__("b");\n')


def tree():
    n = miss = 0
    for path, rs in A.by_file(TREE).items():
        text = open(os.path.join(TREE, path), encoding='latin-1').read()
        n += len(rs)
        miss += len(rs) - len(A.asm_mark(text, rs)[1]) if path.endswith('.s') else len(A.c_mark(path, text, rs)[2])
    ok('tree: every row has its table (%d rows)' % n, n > 2000 and miss == 0)


asm()
c()
pointers()
anonymous()
if os.path.exists(os.path.join(TREE, 'port/assets_d.tsv')):
    tree()
sys.exit(1 if BAD else 0)
