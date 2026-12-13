#!/usr/bin/env python3
"""tools/pokedp_allocs.py: a literal allocation and its clear are doubled, copies and other clears are not, sizeof stays."""
import os, sys, unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pokedp_allocs as A  # noqa: E402


class Allocs(unittest.TestCase):
    def test_alloc_and_clear(self):
        t, n, left = A.double('p = Heap_Alloc(4U, 0x24U);\nmemset(p, 0, 0x24U);\nmemset(q, 0, 0x30);\n')
        self.assertEqual(t, 'p = Heap_Alloc(4U, 0x24U * 2);\nmemset(p, 0, 0x24U * 2);\nmemset(q, 0, 0x30);\n')
        self.assertEqual((n, len(left)), (2, 1))

    def test_the_other_forms(self):
        t, n, _ = A.double('a = FieldEffectManager_HeapAllocInit(arg0->unk_04, 0x60U, 0, 0U);\nMIi_CpuClearFast(0U, a, 0x60U);\nMI_CpuFill8(a, 0U, 0x60U);')
        self.assertEqual((n, t.count('0x60U * 2')), (3, 3))

    def test_what_stays(self):
        for s in ('Heap_Alloc(4, sizeof(X))', 'Heap_Alloc(4, n * 4)', 'MI_CpuCopy16(a, b, 0x24)', 'MI_CpuFill8(a, 0xFF, 0x24);'):
            self.assertEqual(A.double(s)[:2], (s, 0))

    def test_a_block_of_another_piece(self):
        self.assertEqual(A.double('MI_CpuFill8(temp_r7, 0U, 0x15E8U);', 'ov73_021D7640')[1], 1)

    def test_the_library_s_memory(self):
        self.assertEqual(A.library('u8 nitroManagerBuffer[3840] ATTRIBUTE_ALIGN(32);'), 'u8 nitroManagerBuffer[WM_SYSTEM_BUF_SIZE] ATTRIBUTE_ALIGN(32);')


if __name__ == '__main__':
    unittest.main()
