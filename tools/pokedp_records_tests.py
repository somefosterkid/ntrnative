#!/usr/bin/env python3
"""tests of tools/pokedp_records.py: python3 tools/pokedp_records_tests.py"""
import os, sys, unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pokedp_records as R  # noqa: E402

ASM = """\t.global UNK_A
UNK_A:
\t.set dpasset_3, .
\t.byte 0x00, 0x00, 0x00, 0x00, 0, 0, 0x00, 0x00

\t.global UNK_B
UNK_B:
\t.byte 1, 2"""


class Records(unittest.TestCase):
    def test_pointer(self):
        wide, done = {}, set()
        out = R.apply(ASM, {'UNK_A': '0'}, wide, done).split('\n')
        self.assertEqual(wide, {'dpasset_3': [0]})
        self.assertEqual(done, {'UNK_A'})
        self.assertEqual(out.count('\t.quad 0'), 1)
        self.assertEqual(sum(l.startswith('\t.byte') for l in out), 5)   # (four numbers of UNK_A, UNK_B's line)
        self.assertEqual(out[-3:], ['\t.global UNK_B', 'UNK_B:', '\t.byte 1, 2'])

    def test_other_labels_stay(self):
        self.assertEqual(R.apply(ASM, {}), ASM)

    def test_offsets(self):
        self.assertEqual(R.offsets('4+12', 36), [4, 16, 28])
        self.assertEqual(R.offsets('0,8', 12), [0, 8])

    def test_names(self):
        asm = 'T:\n\t.byte 1, 0, 0, 0, 0, 0, 0, 0\n\t.byte 2, 0, 0, 0, 0, 0, 0, 0'
        out = R.apply(asm, {'T': '4+8'}, names={'T': ['f', 'g']}).split('\n')
        self.assertEqual([l for l in out if '.quad' in l], ['\t.quad f', '\t.quad g'])
        with self.assertRaises(ValueError):
            R.apply(asm, {'T': '4+8'}, names={'T': ['f']})

    def test_no_item_there(self):
        with self.assertRaises(ValueError):
            R.apply('X:\n\t.long 1, 2', {'X': '2'})

    def test_compare(self):
        asm = {'T': {k: '' if k == 8 else '0x00' for k in range(0, 16)}}
        rows = R.compare({'a.c': [('T', 'Rec []', 8, (0,), True)]}, asm)
        self.assertEqual([r[3:5] for r in rows], [('0', '-')])
        self.assertEqual(R.compare({'a.c': [('U', 'Rec', 8, (0,), False)]}, asm), [])

    def test_cut(self):
        rows = lambda n, *ptr: {k: '' if k in ptr else '0x00' for k in range(0, n, 4)}
        after, use = {'T': 'T_mid'}, {'a.c': [('T', 'Rec []', 20, (0,), True)]}
        cut = lambda **asm: [r[1:8] for r in R.cuts(use, asm, after)]
        self.assertEqual(cut(T=rows(12, 0), T_mid=rows(48)), [('T', 'Rec []', 20, 12, 'T_mid', 2, 20)])
        self.assertEqual(cut(T=rows(12, 0), T_mid=rows(48, 8, 28)), [])      # (the rest of the table has its own row)
        self.assertEqual(cut(T=rows(40, 0, 20), T_mid=rows(48)), [])         # (whole records: the next label is another table)
        use = {'a.c': [('T', 'Rec[3]', 60, (0, 20, 40), False)]}
        self.assertEqual([r[5:7] for r in cut(T=rows(40, 0, 20), T_mid=rows(20))], [(1, 40)])

    def test_table(self):
        self.assertEqual(R.load()['UNK_02105B48'], '36')
        names = R.targets()['ov83_0223AEB0']
        self.assertEqual((len(names), names[0], names[15]), (19, 'DoNothing', 'SetupEntriesCount'))


if __name__ == '__main__':
    unittest.main()
