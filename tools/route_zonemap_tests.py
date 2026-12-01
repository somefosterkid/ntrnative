#!/usr/bin/env python3
"""Tests for tools/route_zonemap.py (the synthetic parts; the ROM read is exercised by `route.py ss explore ... --full`)."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import route_zonemap as Z  # noqa: E402


def test_regions_split_by_a_wall_and_join_by_a_ledge_jump():
    lab, jumps = Z.regions([list(r) for r in ("..#..", "..v..", "..#..", ".....")])
    assert lab[(0, 0)] == lab[(0, 3)] == lab[(4, 3)] and not jumps   # joined round the bottom
    lab, jumps = Z.regions([list(r) for r in ("..#", "###", "#.#")])
    assert lab[(0, 0)] != lab[(1, 2)]


def test_ledge_jump_links_the_two_sides():
    lab, jumps = Z.regions([list(r) for r in ("#.#", "#v#", "#.#")])
    assert jumps == {(lab[(1, 0)], lab[(1, 2)])}


def test_overlay_marks_boulder_rock_tree_item_door():
    zd = dict(bg=[dict(x=0, z=0)], triggers=[dict(x=1, z=0, w=1, h=1)], warps=[dict(x=2, z=0)],
              npcs=[dict(x=3, z=0, model=84), dict(x=4, z=0, model=85), dict(x=5, z=0, model=86), dict(x=6, z=0, model=1, item=1)])
    assert Z.overlay([list("." * 7)], zd) == ["bTDBSci"]


def test_ss_route41_island_matches_the_live_dump():
    # rows 340-342 x232..245 of a live BWPORT_MAPDUMP_FULL dump (zone 95, Whirl Islands' east door D 237,340): the chunk's
    # land data has an extra header section (u16 at 0x12), so its attributes do not start at 0x14 (the map was all wrong)
    if not (Z.atlas.ROOT / "orig" / "baserom_ss_us.nds").exists():
        print("  skip: no SoulSilver ROM")
        return
    kinds, beh, zd = Z.load("ss", 95)
    rows = Z.overlay(kinds, zd)
    assert [rows[z][232:246] for z in (340, 341, 342)] == [".####D####.~##", "..........####", ".........b##~~"]


if __name__ == "__main__":
    n = 0
    for k, v in sorted(globals().items()):
        if k.startswith("test_"):
            v()
            n += 1
    print(f"route_zonemap_tests: {n} ok")
