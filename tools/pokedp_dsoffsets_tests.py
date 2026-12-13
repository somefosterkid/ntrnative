#!/usr/bin/env python3
"""Tests of tools/pokedp_dsoffsets.py: planted faults of both shapes, the cured forms, the allow file."""
import os, sys, tempfile, unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pokedp_dsoffsets as D

RAW = 'void *f(void *arg0) {\n    return arg0 + 0x224;\n}\n'
PAD = 'typedef struct V {\n    u8 pad[0x84];\n    void *p;\n} V;\n'


class T(unittest.TestCase):
    def test_raw(self):
        self.assertEqual(D.raw_rows(RAW), [('f', '0x224')])
        self.assertEqual(D.raw_rows('s32 g(void *a) {\n    return *(s32 *)((u8 *)a + 8);\n}\n'), [('g', '8')])
        self.assertEqual(D.raw_rows('void *f(void *arg0) {\n    return arg0 + AT(0x224, 0x338);\n}\n'), [])
        self.assertEqual(D.raw_rows('void *f(void *arg0) {\n    return arg0 + 4; // arg0 + 0x224\n}\n'), [])

    def test_raw_port_branch(self):
        self.assertEqual(D.raw_rows('void *f(void *a) {\n#ifdef SDK_PORT\n    return a + 0x338;\n#else\n    return a + 0x224;\n#endif\n}\n'), [])
        self.assertEqual(D.raw_rows('void *f(void *a) {\n#ifdef OTHER\n    return a + 0x338;\n#endif\n}\n'), [('f', '0x338')])

    def test_raw_other_values(self):
        room = 'typedef struct R {\n    int n;\n    u8 *app;\n} R;\n'
        use = 'void *g(s32 a, R *r) {\n    return r->app + 0x22F4 + (0x590 * a);\n}\n'
        self.assertEqual(D.raw_rows(room + use), [('g', '0x22F4')])
        self.assertEqual(D.raw_rows(use, {'app'}), [('g', '0x22F4')])   # (the struct is in the header)
        self.assertEqual(D.raw_rows(use), [])
        self.assertEqual(D.raw_rows('s32 f(M *m) {\n    void *d;\n    d = Get(m);\n    Show((W *)((u8 *)d + 0x18));\n    Hide(d + 0x48);\n}\n'), [('f', '0x18,0x48')])
        self.assertEqual(D.raw_rows('void f(void) {\n    Clear((void *)(HW_PLTT + 0x200));\n}\n'), [])   # a register

    def test_ptrvar(self):
        a = 'extern s32 gMan;\ns32 f(void) {\n    return gMan;\n}\n'
        b = 'extern Man *gMan;\n'
        self.assertEqual(list(D.ptrvar_rows([('a.c', a), ('b.c', b)])), ['gMan'])
        self.assertEqual(D.ptrvar_rows([('a.c', a), ('b.c', b.replace('Man *', 'uintptr_t '))]), {})
        self.assertEqual(D.ptrvar_rows([('a.c', '#ifdef SDK_PORT\nextern uintptr_t gMan;\n#else\n' + a.split('\n')[0] + '\n#endif\n'), ('b.c', b)]), {})

    def test_ptrtab(self):
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(os.path.join(d, 'arm9/asm')); os.makedirs(os.path.join(d, 'plat/names'))
            open(os.path.join(d, 'arm9/asm/x.s'), 'w').write('sTab:\n\t.word Fn_A, Fn_B\n')
            f = os.path.join(d, 'p.c')
            open(f, 'w').write('extern u32 sTab[];\nvoid g(int i) {\n    Call(sTab[i]);\n}\n')
            self.assertEqual(list(D.ptrtab_rows(d, [f])), ['sTab'])
            open(f, 'w').write('extern u32 sTab;\nvoid g(void) {\n    Use(&sTab);\n}\n')   # (only its address)
            self.assertEqual(D.ptrtab_rows(d, [f]), {})

    def test_used_pad(self):
        v = 'typedef struct E {\n    u8 unk_00[0x5C];\n    void *p;\n} E;\n'
        self.assertEqual(D.pad_views(v), {'E': 'u8 unk_00[0x5C]; void *p;'})
        self.assertEqual(D.pad_views('#ifdef SDK_PORT\n' + v.replace('0x5C', '0x60') + '#else\n' + v + '#endif\n'), {})   # (a port version)
        self.assertEqual(D.pad_views(v.replace('u8 unk_00[0x5C];', 'u32 a;')), {})
        views = D.pad_views(v)
        self.assertEqual([n for n, _w in D.pad_uses('void f(void) {\n    x = Heap_Alloc(1, 3 * sizeof(E));\n}\n', views)], ['E'])
        self.assertEqual([n for n, _w in D.pad_uses('void f(E *e) {\n    e++;\n}\n', views)], ['E'])
        self.assertEqual(D.pad_uses('void f(E *e) {\n    e->p = 0;\n}\n', views), [])

    def test_size(self):
        self.assertEqual(D.size_rows('void f(void) {\n    x = Heap_Alloc(HEAP_ID_BATTLE, 136);\n}\n')[0][0], 'f')
        self.assertEqual(D.size_rows('void f(void) {\n    memset(p, 0, 0x28);\n}\n')[0][0], 'f')
        self.assertEqual(D.size_rows('void f(void) {\n    x = Heap_Alloc(1, AT(0x24U, 0x28));\n}\n'), [])
        self.assertEqual(D.size_rows('void f(void) {\n    x = Heap_Alloc(1, sizeof(E));\n    memset(x, 0, 4);\n}\n'), [])

    def test_hw(self):
        self.assertEqual(D.hw_rows('void f(void) {\n    *(u16 *)0x05000000 = 0;\n}\n'), [('f', '0x5000000')])
        self.assertEqual(D.hw_rows('void f(void) {\n    *(s32 *)0x04000000 &= 1;\n}\n'), [])   # (the generator makes it REG_DISPCNT_ADDR)
        self.assertEqual(D.hw_rows('void f(void) {\n    Show(HW_BG_VRAM, 0x2000000);\n}\n'), [])

    def test_store_files(self):
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(os.path.join(d, 'tree/plat/split')); os.makedirs(os.path.join(d, 'store'))
            open(os.path.join(d, 'store/s.c'), 'w').write(RAW)
            old, D.STORE = D.STORE, os.path.join(d, 'store')
            try:
                self.assertEqual(D.scan(os.path.join(d, 'tree'))[('raw', 'f')], ('s.c', '0x224'))
            finally:
                D.STORE = old

    def test_gap(self):
        v = 'typedef struct G {\n    void *p;\n    u8 unk_04[0x1C];\n    u8 x;\n} G;\n'
        self.assertEqual(D.gap_rows(v), [('G', 'u8 x;')])
        self.assertEqual(D.gap_rows(v.replace('void *p', 'u32 p')), [])
        self.assertEqual(D.gap_rows(v.replace('    u8 x;\n', '')), [])   # (a pad at the end moves nothing)
        self.assertEqual(D.gap_rows('#ifdef SDK_PORT\n' + v + '#else\n' + v + '#endif\n'), [])

    def test_pad(self):
        self.assertEqual(D.pad_rows(PAD), [('V', 'void *p;')])
        self.assertEqual(D.pad_rows(PAD.replace('0x84', '8')), [('V', 'void *p;')])   # (two pointers)
        self.assertEqual(D.pad_rows(PAD.replace('0x84', '4')), [])
        self.assertEqual(D.pad_rows(PAD.replace('void *p', 'u32 p')), [])

    def test_num(self):
        v = 'typedef struct N {\n    u8 unk_00[0x58];\n    u32 x;\n} N;\n'
        self.assertEqual(D.num_rows(v), [('N', 'u32 x;')])
        self.assertEqual(D.num_rows(v.replace('0x58', '4')), [])
        self.assertEqual(D.num_rows(v.replace('u32 x', 'void *x')), [])   # (pad_rows has it)
        self.assertEqual(D.num_rows('#ifdef SDK_PORT\n' + v + '#else\n' + v + '#endif\n'), [])

    def test_strict(self):
        rows, allow = {('num', 'N'): ('n.h', 'x')}, {('num', 'N'): ('open', 'not judged')}
        self.assertEqual(D.check(rows, allow), [])
        self.assertEqual(D.check(rows, allow, True), ['open num N: not judged'])
        self.assertEqual(D.check(rows, {('num', 'N'): ('online', 'w')}, True), [])

    def test_pad_port_version(self):
        self.assertEqual(D.pad_rows('#ifdef SDK_PORT\n' + PAD + '#else\n' + PAD + '#endif\n'), [])
        self.assertEqual(D.pad_rows('#ifdef SDK_PORT\nint x;\n#endif\n' + PAD), [('V', 'void *p;')])   # a port branch elsewhere cures nothing

    def test_tree_and_allow(self):
        with tempfile.TemporaryDirectory() as t:
            for d in ('plat/split', 'plat/notwin', 'arm9'): os.makedirs(os.path.join(t, d))
            for f, s in (('plat/split/a.c', RAW), ('plat/split/dead.c', RAW.replace('f(', 'dead(')), ('plat/notwin/v.h', PAD + PAD.replace('V', 'Unused')), ('plat/split/b.c', 'V *v;\n'), ('arm9/arm9.lsf', '    Object a.o\n')):
                open(os.path.join(t, f), 'w').write(s)
            rows = D.scan(t)
            self.assertEqual(list(rows), [('raw', 'f'), ('pad', 'V')])
            self.assertEqual(len(D.check(rows, {})), 2)
            al = os.path.join(t, 'allow.tsv')
            open(al, 'w').write('# c\nraw\tf\tproven\tno pointer before it\npad\tV\topen\tnot judged\n')
            self.assertEqual(D.check(rows, D.read_allow(al)), [])
            open(al, 'a').write('pad\tGone\tproven\tx\n')
            self.assertEqual(D.check(rows, D.read_allow(al)), ['stale allow row: pad Gone'])
            open(al, 'w').write('raw\tf\tproven\t\n')
            self.assertRaises(ValueError, D.read_allow, al)

    def test_allow_file_reads(self):
        self.assertTrue(D.read_allow(D.ALLOW))


if __name__ == '__main__':
    unittest.main()
