#!/usr/bin/env python3
"""python3 tools/pokedp_literals_tests.py: the rewrite on small C, compiled and run against a label's bytes."""
import os, re, subprocess, sys, tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pokedp_gen  # noqa: E402
import pokedp_literals as L  # noqa: E402

C = '''typedef struct { int a, b; } T;
static const struct {
    unsigned char x, y;
} tab[] = { { 1, 2 }, { 3, 4 } };
int f(void)
{
    T v = {
        1, 2
    };
    int w[2] = { 1, 2 };
    static const T s = { 9, 9 };
    return v.a * 1000 + w[1] * 100 + s.b * 10 + tab[1].x;
}
const char *g(void) { return "old"; }
'''
MAIN = '''#include <stdio.h>
const int LV[2] = { 5, 6 }, LW[2] = { 0, 7 }, LS[2] = { 0, 8 };
const unsigned char LT[4] = { 0, 0, 4, 0 };
const char LN[] = "new";
int f(void); const char *g(void);
int main(void) { printf("%d %s\\n", f(), g()); return 0; }
'''


def main():
    t = C
    for var, n, label in (('v', 8, 'LV'), ('w', 8, 'LW'), ('s', 8, 'LS'), ('tab', 4, 'LT'), ('"old"', 4, 'LN')):
        t = L.rewrite(t, var, n, label)
        assert t, var
    assert L.rewrite(C, 'nothere', 4, 'LV') is None
    with tempfile.TemporaryDirectory() as d:
        for n, s in (('a.c', t), ('b.c', MAIN), ('c.c', L.rewrite(C, 'v', 12, 'LV'))):
            open(os.path.join(d, n), 'w').write(s)
        cc = os.environ.get('CC', 'cc')
        if sys.platform != 'darwin':   # (the labels have no underscore there)
            subprocess.run([cc, '-o', 'x', 'a.c', 'b.c'], cwd=d, check=True)
            out = subprocess.run(['./x'], cwd=d, capture_output=True, text=True).stdout
            assert out == '5784 new\n', out
        r = subprocess.run([cc, '-c', 'c.c'], cwd=d, capture_output=True, text=True)
        assert r.returncode and re.search('dp_literals.tsv', r.stderr), 'a wrong size compiles'
    io = pokedp_gen.io_regs('*(s16 *)0x04000050 = 0; *(s32 *)0x04001000 &= 1; *(s32 *)0x04000540 = 1; x = 0x04000050;')
    assert io == ('*(s16 *)REG_BLDCNT_ADDR = 0; *(s32 *)REG_DB_DISPCNT_ADDR &= 1; '
                  'G3_SwapBuffers((GXSortMode)1, (GXBufferMode)0); x = 0x04000050;'), io
    rs = L.rows()
    assert len(set(r[:2] for r in rs)) == len(rs), 'a literal twice'
    print('pokedp_literals_tests: ok, %d rows' % len(rs))


if __name__ == '__main__':
    main()
