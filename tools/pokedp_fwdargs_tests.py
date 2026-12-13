#!/usr/bin/env python3
"""tools/pokedp_fwdargs.py: the declaration, the call with none, the call with some, two calls with different values."""
import os, sys, tempfile, unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pokedp_fwdargs as F  # noqa: E402


class FwdArgs(unittest.TestCase):
    def test_none(self):
        t = 's32 f(void);\n\nvoid g(int *a) {\n    if (f() != 0) {\n        h(a);\n    }\n}\n'
        new, n = F.fix(t, 'f', 0, 'a')
        self.assertEqual(n, 1)
        self.assertIn('s32 f();', new)
        self.assertIn('if (f(a) != 0)', new)

    def test_some_and_two_calls(self):
        t = 'void f(u16 *a);\nvoid g(S *s) {\n    f(&s->x[0]);\n    f(&s->x[0]);\n    f(&s->x[0], 7);\n}\n'
        new, n = F.fix(t, 'f', 1, '4 | 0')
        self.assertEqual(n, 2)
        self.assertIn('f(&s->x[0], 4);\n    f(&s->x[0], 0);\n    f(&s->x[0], 7);', new)

    def test_a_call_in_a_return_is_a_call(self):
        new, n = F.fix('int f(void);\nint g(int a) {\n    return f();\n}\n', 'f', 0, 'a')
        self.assertEqual((n, 'return f(a);' in new), (1, True))

    def test_apply_tells_what_is_gone(self):
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(d + '/plat/split')
            open(d + '/plat/split/x.c', 'w').write('int f(void);\nvoid g(int a) {\n    f();\n}\n')
            t = [('x', 'f', '0', 'a'), ('y', 'f', '0', 'a')]
            self.assertEqual([r[0] for r in F.apply(d, t)], ['y'])
            self.assertIn('f(a);', open(d + '/plat/split/x.c').read())
            self.assertEqual(len(F.apply(d, t)), 2)   # (done already: nothing left to change)

    def test_the_table(self):
        for r in F.rows():
            self.assertEqual(len(r), 4, r)


if __name__ == '__main__':
    unittest.main()
