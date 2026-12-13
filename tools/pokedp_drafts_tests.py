#!/usr/bin/env python3
import os, sys, unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pokedp_drafts as D  # noqa: E402

ROM = ['push {r4, lr}', 'ldrb r0, [r4, #0x1b]', 'ldrsh r1, [r4, r2]', 'lsrs r0, r0, #4', 'ldr r2, =0x12345', 'bl Next', 'str r0, [sp, #4]',
       'strh r0, [r4]', 'pop {r4, pc}']


class Drafts(unittest.TestCase):
    def test_functions(self):
        t = 'int a(void)\n{\n}\n#ifdef NONMATCHING\nvoid b(int x) {\n    if (x) {\n    }\n}\n#else\nasm void b(int x) {\n}\n#endif\n'
        self.assertEqual(D.functions(t, True), ['b'])
        self.assertEqual(D.functions(t, False)[0], 'a')

    def test_facts(self):
        f = D.facts(ROM)
        self.assertEqual(sorted(f['loads']), ['ldrb 0x1b', 'ldrsh [r]'])
        self.assertEqual((dict(f['stores']), dict(f['calls']), dict(f['shift'])), ({'strh 0x0': 1}, {'Next': 1}, {'lsr': 1}))
        self.assertEqual(dict(f['const']), {'0x12345': 1})

    def test_differ(self):
        self.assertEqual(D.differ(D.facts(ROM), D.facts(ROM)), [])
        signed = [l.replace('lsrs', 'asrs').replace('ldrb', 'ldrsb') for l in ROM]
        self.assertEqual(D.differ(D.facts(ROM), D.facts(signed)),
                         [('loads', ['ldrb 0x1b'], ['ldrsb 0x1b']), ('shift', ['lsr'], ['asr'])])
        empty = dict((k, lo) for k, lo, hi in D.differ(D.facts(ROM), D.facts(['bx lr'])))      # (a draft that does nothing)
        self.assertEqual((empty['calls'], empty['stores']), (['Next'], ['strh 0x0']))

    def test_c_listing(self):
        asm = 'f:\n\t.fnstart\n@ %bb.0:\n\tldr\tr0, .LCPI0_0\n\tbl\tNext\n\t.p2align\t2\n.LCPI0_0:\n\t.long\t74565\n.Lfunc_end0:\n'
        self.assertEqual(D.c_listing('f', asm), ['ldr r0, =0x12345', 'bl Next'])


if __name__ == '__main__':
    unittest.main()
