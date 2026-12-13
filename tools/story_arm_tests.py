#!/usr/bin/env python3
"""Tests for tools/story_arm.py (Diamond/Pearl script commands from the ROM). Skipped without the base ROMs."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import story_arm  # noqa: E402

HAVE = all((story_arm.ROOT / "orig" / n).exists() for n in story_arm.ROMS.values())


@unittest.skipUnless(HAVE, "base ROMs not present")
class ArmTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.d = story_arm.load("dp")
        cls.p = story_arm.load("pe")

    def test_table_size(self):
        self.assertEqual(len(self.d["layouts"]), story_arm.CMD_COUNT)

    def test_diamond_and_pearl_read_alike(self):
        self.assertEqual(self.d, self.p)

    def test_modelled_commands(self):
        for k, (name, lay) in story_arm.PROVEN.items():
            self.assertEqual(self.d["layouts"][k], lay, name)

    def test_comparison_writers(self):
        for k in (11, 12, 17, 18, 32):   # the compare commands and CheckFlag
            self.assertIn(k, self.d["reg"])
        self.assertNotIn(30, self.d["reg"])   # SetFlag

    def test_global_ranges(self):
        g = [tuple(r) for r in self.d["globals"]]
        self.assertEqual(g[0][0], 10300)
        self.assertEqual(g[0][1], 0xFFFF)
        self.assertEqual(g[-1][0], 2000)
        for (s, e, _), (s2, e2, _) in zip(g, g[1:]):   # highest first, contiguous
            self.assertEqual(e2 + 1, s)


if __name__ == "__main__":
    unittest.main()
