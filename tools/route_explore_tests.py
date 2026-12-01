#!/usr/bin/env python3
"""Tests for tools/route_explore.py (several hops + the table of targets), no game needed: python3 tools/route_explore_tests.py
(prints "ok" per test, exits 1 on a failure). The dumps are small made-up ones in route_map.c's format."""
import os
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import route_explore as E  # noqa: E402

HEAD = "map: H zone {z} player {p} y 0 facing 1 (V-blank 396, {why}) matrix 2x2 chunks; tiles 0..11 x 0..5 (gen4)\n"
GRID = """        0
    0 ############
    1 ##...D....##
    2 ##........##
    3 ##.....N..##
    4 ##........##
    5 ############
"""
LISTS = """warps (2, 2 shown):
  D0 5,1 1x1 -> zone 7 warp 0 (door, arrive facing 1)
  D1 9,3 1x1 -> zone 9 warp 2 (camera, arrive facing 1)
actors (2, 2 shown):
  N uid 8 at 6,2 (from 6,2) code 85 move 0
  N uid 3 at 7,3 (from 7,3) code 0 move 3 sees down 4 tiles
triggers (1, 1 shown):
  T0 3,3 1x1 script 11 (work 0x40b4 = 1, type 0)
BG events (1):
  b0 2,2 script 14 dir 3
story (H zone 6; the snapshot at V-blank 6 in zone 6)
changed since the snapshot (0):
"""


def dump(z=6, p="4,4", why="Md", grid=GRID):
    return HEAD.format(z=z, p=p, why=why) + grid + LISTS


def test_hop_tokens_keep_the_typed_order():
    pilot, hops = E.hop_tokens([("to_npc", "5"), ("to_warp", "3"), ("to", "4,5"), ("tok", "Pa Pa")], 20)
    assert pilot == "Md G:npc:5 Wf:20 Md G:warp:3 Wf:20 Md G:4,5 Wf:20 Md Pa Pa Wf:20 Md C", pilot
    assert hops == ["G:npc:5", "G:warp:3", "G:4,5", "Pa Pa"]
    assert E.hop_tokens([], 30)[0] == "Md C"


def test_options_collect_in_one_list():
    a = E.parser("hg").parse_args(["sav", "--to-npc", "5", "--to-warp", "3", "--to-npc", "6"])
    assert a.hops == [("to_npc", "5"), ("to_warp", "3"), ("to_npc", "6")] and a.wf == 30


def test_lists_read_warps_actors_triggers_and_bg_events():
    ls = E.lists(dump())
    assert [(w["n"], w["at"], w["zone"], w["camera"]) for w in ls["warps"]] == [(0, (5, 1), 7, False), (1, (9, 3), 9, True)]
    assert [(a["uid"], a["at"], a["move"], a["sees"]) for a in ls["actors"]] == [(8, (6, 2), 0, ""), (3, (7, 3), 3, "down 4")]
    assert ls["trigs"][0]["script"] == 11 and ls["trigs"][0]["work"] == "0x40b4"
    assert ls["bgs"][0]["at"] == (2, 2) and ls["bgs"][0]["script"] == 14


def test_mat_key_warp_says_which_key_it_wants():
    text = dump().replace("(door, arrive facing 1)", "(mat-key, arrive facing 1)")
    out = "\n".join(E.table("hg", text, scr={}))
    assert "-> zone 7 warp 0 (mat-key) free (stand on it and press up: G:warp / G:door / G:X,Z do)" in out, out
    assert "press" not in "\n".join(E.table("hg", dump(), scr={8: 120}))   # a door says nothing of the kind


def test_table_has_every_kind_with_its_reach():
    out = "\n".join(E.table("hg", dump(), scr={8: 120}))
    assert "targets in zone 6 (player at 4,4" in out
    assert "D0   5,1" in out and "-> zone 7 warp 0 (door) free" in out
    assert "scripted door: story.py hg who-warps 6" in out          # the camera warp
    assert "uid 8" in out and "script 120" in out and "sees down 4" in out
    assert "T0   3,3" in out and "script 11 when work 0x40b4 == 1" in out
    assert "b0   2,2" in out and "script 14" in out


def test_reach_names_what_is_in_the_way():
    wall = GRID.replace("    2 ##........##", "    2 ######N#####").replace("    3 ##.....N..##", "    3 ##........##")
    d = E.T.parse_dump(dump(grid=wall))
    assert E.reach(d, {(5, 1)}) == "via an actor"
    walled = wall.replace("######N#####", "############")
    assert E.reach(E.T.parse_dump(dump(grid=walled)), {(5, 1)}) == "via a wall"
    assert E.reach(E.T.parse_dump(dump()), {(4, 4)}) == "here"


def make_work(dumps, line):
    work = Path(tempfile.mkdtemp(prefix="explore-test-"))
    md = work / f"hg-{E.NAME}-map"
    md.mkdir()
    for n, (why, text) in enumerate(dumps, 1):
        (md / f"mapdump-{n:02d}-{why}.txt").write_text(text)
    return work, dict(line=line, verdict=line.split(": ")[1].split(" ")[0])


def run_report(work, r, hops, capsys=None):
    import io
    from contextlib import redirect_stdout
    buf = io.StringIO()
    with redirect_stdout(buf):
        rc = E.report("hg", "sv", "sv", hops, r, work)
    return rc, buf.getvalue()


def test_report_all_hops_done():
    work, r = make_work([("Md", dump(6, "4,4")), ("Md", dump(6, "5,2")), ("Md", dump(7, "3,3")), ("end", dump(7, "3,3"))],
                        "hg exploreleg: look zone 7 3,3 5s")
    rc, out = run_report(work, r, ["G:npc:8", "G:warp:0"])
    assert rc == 0, out
    assert "hop 1 G:npc:8: ok -> zone 6 at 5,2" in out and "hop 2 G:warp:0: ok -> zone 7 at 3,3 (a new zone, from 6)" in out
    assert "targets in zone 7" in out


def test_report_a_stopped_hop_says_where_and_why():
    log = "pilot: no path: G:warp:0: blocked by uid 8 at 6,2 (reachable doors lead to:zone 9)\n"
    work, r = make_work([("Md", dump(6, "4,4")), ("stuck", dump(6, "4,4", why="stuck"))], "hg exploreleg: stuck zone 6 4,4 11s")
    (work / "hg-exploreleg.log").write_text(log)
    rc, out = run_report(work, r, ["G:warp:0", "G:npc:3"])
    assert rc == 1
    assert "hop 1 G:warp:0: STOPPED (stuck) at zone 6 4,4" in out, out
    assert "targets in zone 6" in out and "uid 8" in out


def test_no_dump_is_said():
    work = Path(tempfile.mkdtemp(prefix="explore-test-"))
    rc, out = run_report(work, dict(line="hg exploreleg: hang zone 0 0,0 9s", verdict="hang"), [])
    assert rc == 1 and "no map dump" in out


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
