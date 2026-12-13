#!/usr/bin/env python3
"""Tests of tools/pokedp_statics.py on a small tree: a static in two pieces and a label."""
import os, sys, tempfile, unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pokedp_statics as S  # noqa: E402

ASM = '\t.bss\n\t.global ov01_02200000\nov01_02200000: ; 0x02200000\n\t.space 0x8\n\t.global ov01_02200010\nov01_02200010:\n\t.space 4\n'
DUAL = '#ifdef SDK_PORT\n%sT *sMan __asm__("dp_file_sMan")%s;\n#else\nstatic T *sMan;\n#endif\n\nvoid %s(void) {\n    sMan->x = 1;\n}\n'


class Statics(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.w = self.tmp.name
        self.put('arm9/asm/a.s', ASM)
        self.put('plat/split/file__a.c', DUAL % ('', ' __attribute__((weak))', 'a'))
        self.put('plat/split/file__b.c', DUAL % ('extern ', '', 'b'))
        self.put('plat/split/plat_notwin__c.c', 'extern T *ov01_02200000;\n\nvoid c(void) {\n    ov01_02200000 = 0;\n}\n')
        self.put('plat/names/file__b.h', '#define sMan ov01_02200000\n')

    def tearDown(self):
        self.tmp.cleanup()

    def put(self, p, t):
        p = os.path.join(self.w, p)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'w').write(t)
        return p

    def get(self, p):
        return open(os.path.join(self.w, p)).read()

    def table(self, t=''):
        return self.put('t.tsv', t)

    def test_names_header(self):
        self.assertEqual(S.apply(self.w, self.table()), 2)
        self.assertIn('T *sMan __asm__("ov01_02200000") __attribute__((weak));', self.get('plat/split/file__a.c'))
        self.assertIn('extern T *sMan __asm__("ov01_02200000");', self.get('plat/split/file__b.c'))
        self.assertEqual(S.check(self.w, self.table()), [])

    def test_static_rows(self):
        self.put('plat/split/file__a.c', 'static s8 sMic ATTRIBUTE_ALIGN(32);\nstatic struct {\n    int a;\n} sData;\n\nvoid a(void) {\n    sMic = sData.a;\n}\n')
        self.put('plat/split/file__b.c', 'static s8 sMic ATTRIBUTE_ALIGN(32);\n\nvoid b(void) {\n    sMic = 1;\n}\n')
        self.assertIn('a static in 2 pieces: file:sMic', S.check(self.w, self.table()))
        t = self.table('static\tfile\tsMic\tov01_02200010\t0\nstatic\tfile\tsData\tov01_02200000\t8\nknown\tother\n')
        S.apply(self.w, t)
        a = self.get('plat/split/file__a.c')
        self.assertIn('s8 sMic __asm__("ov01_02200010") __attribute__((weak)) ATTRIBUTE_ALIGN(32);', a)
        self.assertIn('struct {\n    int a;\n} sData __asm__("dp_file_sData") __attribute__((weak));', a)
        self.assertNotIn('static', a)
        self.assertEqual(S.check(self.w, t), [])
        self.assertEqual(S.asm_aliases(ASM, t), [('dp_file_sData', 'ov01_02200000', 8)])

    def test_no_such_variable(self):
        with self.assertRaises(SystemExit):
            S.apply(self.w, self.table('static\tfile\tsGone\tov01_02200000\t0\n'))

    def test_dedata(self):
        self.put('plat/split/file__a.c', 'static T *sMan;\n\nvoid a(void) {\n    sMan = 0;\n}\n')
        self.put('plat/split/file__b.c', 'void b(void) {\n}\n')
        self.put('plat/names/file__a.h', '/* dedata: a+c=ov01_02200000+0 */\n')
        self.assertEqual(S.check(self.w, self.table()), ['two memories: ov01_02200000 in file__a, and in plat_notwin__c'])
        self.assertEqual(S.check(self.w, self.table('known\tov01_02200000\n')), [])

    def test_no_memory(self):
        self.put('plat/split/file__a.c', 'void a(void) {\n}\n')
        self.put('plat/names/file__b.h', '')
        self.assertEqual(S.check(self.w, self.table()), ['no memory: dp_file_sMan (file__b)'])


if __name__ == '__main__':
    unittest.main()
