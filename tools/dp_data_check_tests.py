#!/usr/bin/env python3
"""Tests of dp_data_check.py with made-up data (no ROM): python3 tools/dp_data_check_tests.py"""
import os
import random
import shutil
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import dp_data_check as dc   # noqa: E402

R = random.Random(7)
OURS, THEIRS, HOST = (bytes(R.randrange(1, 256) for _ in range(400)) for _ in range(3))


def rows(*items):
    return {r[0]: r for r in dc.check([i + (0,) for i in items], [dc.Game(data=OURS), dc.Game(data=OURS)], [('platinum', dc.Game(data=THEIRS + OURS[:40]))])}


class Check(unittest.TestCase):
    def test_kinds(self):
        r = rows(('fine', '.rodata', OURS[40:200], []), ('theirs', '.rodata', THEIRS[8:100], []), ('host', '.data', HOST[:64], []),
                 ('zero', '.data', bytes(64), []), ('small', '.data', THEIRS[:6], []), ('both', '.rodata', OURS[:40], []))
        self.assertEqual(sorted(r), ['host', 'theirs'])
        self.assertEqual(r['theirs'][4], {'platinum': 92})
        self.assertEqual(r['host'][4], {})

    def test_pointer_slots_cut_the_pieces(self):
        d = OURS[:16] + b'\x11' * 8 + OURS[90:120] + b'\x22' * 8
        self.assertEqual(rows(('t', '.data', d, [(16, 8), (54, 8)])), {})
        self.assertEqual(list(rows(('t', '.data', d, []))), ['t'])

    def test_one_changed_row(self):
        d = bytearray(THEIRS)
        d[:200] = OURS[200:]
        d[100:104] = b'\x01\x02\x03\x04'
        g = [dc.Game(data=OURS)] * 2
        r = dc.check([('t', '.rodata', bytes(d[:200]), [], 0)], g, [('platinum', dc.Game(data=bytes(d)))])
        self.assertEqual(r[0][3:], (4, {'platinum': 18}))

    @unittest.skipUnless(shutil.which('gcc') and sys.platform == 'linux' and os.uname().machine == 'x86_64', 'needs an x86-64 gcc')
    def test_object_file(self):
        with tempfile.TemporaryDirectory() as t:
            with open(t + '/a.c', 'w') as f:
                f.write('extern int x; int use(const unsigned char *); int f(int i) { const unsigned char own[9] = {9, 8, 7, 6, 5, 4, 3, 2, i}; return use(own); }\n'
                        ' const unsigned char tab[12] = {1,2,3,4,5,6,7,8,9,10,11,13};\n'
                        'struct { int *p; int v; } rec = { &x, 77 }; static short own[3] = {1, 2, 3}; short *q(void) { return own; }\n')
            subprocess.run(['gcc', '-c', '-O1', '-o', t + '/a.o', t + '/a.c'], check=True)
            with open(t + '/a.o', 'rb') as f:
                it = {i[0]: i for i in dc.elf_items(f.read())}
        self.assertEqual(it['tab'][2], bytes([1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 13]))
        self.assertEqual(it['rec'][3], [(0, 8)])
        self.assertEqual(it['rec'][2][8], 77)
        self.assertEqual(len(it['own'][2]), 6)


if __name__ == '__main__':
    unittest.main()
