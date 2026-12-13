#!/usr/bin/env python3
import os, sys, unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clang.cindex as ci  # noqa: E402
import pokedp_args as A  # noqa: E402
import pokedp_returns as R  # noqa: E402


def unit(text, name='a.c'):
    tu = ci.Index.create().parse(name, args=['-Wno-everything'], unsaved_files=[(name, text)])
    return R.facts(tu, ci, name, A)


class Returns(unittest.TestCase):
    def test_verdict(self):
        self.assertEqual([R.verdict(*x) for x in (('s16', 'w'), ('w', 'u8'), ('s16', 'u8'), ('u16', 's16'), ('w', 'w'), ('w', '-'))],
                         ['RET', 'DEF', None, 'RET', None, None])

    def test_declaration(self):
        made = unit('int f(void) { return 0xFFFF; }')
        self.assertEqual([r[:3] for r in R.compare({'a.c': made, 'b.c': unit('short f(void); int g(void) { return f(); }')})],
                         [('RET', 'f', 's16 / w')])
        self.assertEqual(R.compare({'a.c': made, 'b.c': unit('short f(void); void g(void) { f(); }')}), [])   # (nobody reads it)

    def test_table(self):
        t = 'int f(void) { return 0xFFFF; } static int h(void) { return 1; } typedef short (*Size)(void);'
        rows = R.compare({'a.c': unit(t + 'struct { int a; Size s; } const tab[2] = {{1, (Size)f}, {2, (Size)h}};')})
        self.assertEqual([r[:3] for r in rows], [('PTR', 'f', 's16 / w'), ('PTR', 'h', 's16 / w')])
        self.assertEqual(R.compare({'a.c': unit(t + 'typedef int (*Ok)(void); Ok const tab[1] = {f};')}), [])


if __name__ == '__main__':
    unittest.main()
