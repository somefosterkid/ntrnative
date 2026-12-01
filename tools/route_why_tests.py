#!/usr/bin/env python3
"""Tests for tools/route_why.py (why a walk did not get through), no game needed: python3 tools/route_why_tests.py
(prints "ok" per test, exits 1 on a failure). The logs are small excerpts of real stuck runs (no game text)."""
import os
import sys
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import route_why as W  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
MUD = """pilot: G: 543,847 -> waypoint 543,847
pilot: event during G at V-blank 9578 (zone 371, 543,847)
pilot: tile here 543,847: behavior 0xa5 DeepMud
pilot: tile up 543,846: behavior 0x00
pilot: tile down 543,848: behavior 0xa5 DeepMud
pilot: tile left 542,847: behavior 0xa5 DeepMud
pilot: tile right 544,847: behavior 0xa5 DeepMud
"""
LEDGE = """pilot: stuck at 10,12 (G: 13 re-plans without a step)
pilot: tile here 10,12: behavior 0x00
pilot: tile up 10,11: behavior 0x38 collision
pilot: tile down 10,13: behavior 0x00 no-enter-D
pilot: tile left 9,12: behavior 0x00
pilot: tile right 11,12: behavior 0x00
"""
OLD = "pilot: no path: G:warp:137: blocked by uid 20 at 366,335 (reachable doors lead to:zone 101)\n"


def test_norm_makes_a_log_line_find_its_format():
    assert W.norm("pilot: stuck at 10,12 (G: 13 re-plans without a step)") in W.norm("fprintf(stderr, \"pilot: stuck at %d,%d (G: %d re-plans without a step)\n\", a)")


def test_locate_names_the_pilot_function():
    where = W.locate(ROOT, "pilot: stuck at 10,12 (G: 13 re-plans without a step)")
    assert where.startswith("port/src/route_test.c:") and "in " in where and where.endswith("()"), where
    ev = W.locate(ROOT, "pilot: event during G at V-blank 9578 (zone 371, 543,847)")
    assert "route_test.c" in ev and "?()" not in ev, ev   # the header's comment quoting the line is not the fprintf


def test_deep_mud_is_named_with_its_rule():
    out = "\n".join(W.diagnose(ROOT, "pt", MUD))
    assert "event during G" in out and "tile here  543,847: behavior 0xa5 DeepMud" in out, out
    assert "rule: DeepMud" in out and "5 direction changes" in out and "try:" in out


def test_a_blocked_direction_is_named_from_the_neighbours():
    out = "\n".join(W.diagnose(ROOT, "hg", LEDGE))
    assert "up is a collision tile" in out and "entering down is blocked" in out, out


def test_a_log_without_tile_lines_uses_the_dump_grid():
    dump = "map: H zone 6 player 4,4 y 0 facing 1 (V-blank 9, stuck) matrix 2x2 chunks; tiles 0..11 x 0..5 (gen4)\n        0\n" + "".join(
        f"    {z} ##........##\n" for z in range(6))
    out = "\n".join(W.diagnose(ROOT, "hg", OLD, dump))
    assert "no path: G:warp:137" in out and "the grid at the player (4,4" in out, out


def test_no_refusal_says_so():
    assert "no pilot refusal" in "\n".join(W.diagnose(ROOT, "hg", "pilot: G: 1,2\n"))


if __name__ == "__main__":
    bad = 0
    for name, fn in sorted(globals().items()):
        if name.startswith("test_"):
            try:
                fn()
                print("ok", name)
            except AssertionError as e:
                bad += 1
                print("FAIL", name, e)
    sys.exit(1 if bad else 0)
