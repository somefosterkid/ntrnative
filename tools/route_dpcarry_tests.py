#!/usr/bin/env python3
"""Tests for tools/route_dpcarry.py (Platinum legs on Diamond) over fake maps: python3 tools/route_dpcarry_tests.py"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import route_dpcarry as C  # noqa: E402


class Maps:
    def __init__(self, zones, tiles=None):
        self.z, self.t = zones, tiles or {}

    def zone(self, z):
        return self.z.get(z)

    def tile(self, z, x, y):
        return self.t.get((z, x, y))


def zone(warps=(), npcs=(), trigs=(), scrb=b"a"):
    return dict(warps=[dict(x=1, z=1, to=t) for t in warps], npcs=[dict(uid=u, x=2, z=2, scr=s, model=0) for u, s in npcs],
                triggers=[dict(x=3, z=3, scr=s, work=0, value=0) for s in trigs], bg=[], scrb=scrb)


def leg(name, start, pilot, end, save="-"):
    return dict(name=name, start=start, pilot=pilot, end=end, save=save, flags=[])


PT = Maps({1: zone([2], [(0, 10)], [5]), 2: zone([1, 600]), 3: zone([1], [(0, 10)], [5], b"b"), 600: zone()}, {(1, 4, 4): 0x0003, (1, 5, 5): 0x0003, (1, 6, 6): 0x0003})
DP = Maps({1: zone([2], [(0, 10)], [5]), 2: zone([1]), 3: zone([1], [(0, 11)], [6], b"c"), 600: zone()}, {(1, 4, 4): 0x0003, (1, 5, 5): 0x8003, (1, 6, 6): 0x0004})


def run(legs, **k):
    return {r["name"]: r for r in C.classify(legs, PT, DP, **k)}


def test_carry_check_refuse():
    r = run([leg("a", "NEWGAME", "Wf", "zone 1 1,1", "s0"), leg("w", "s0", "G:warp:2 Wf G:warp:1", "zone 1 2,2", "s1"),
             leg("n", "s1", "G:npc:0 Wf", "zone 1 2,2")])
    assert r["w"]["verdict"] == "carry" and r["w"]["start"] == 1 and r["w"]["end"] == 1, r["w"]
    assert r["n"]["verdict"] == "carry"
    r = run([leg("a", "NEWGAME", "Wf", "zone 3 1,1", "s0"), leg("n", "s0", "G:npc:0 Wf", "zone 3 1,1"), leg("t", "s0", "G:trig:0", "zone 3 1,1")])
    assert r["n"]["verdict"] == "refuse" and "person 3:0 differs" in r["n"]["why"][0], r["n"]
    assert r["t"]["verdict"] == "refuse" and "trigger 3:0" in r["t"]["why"][0]


def test_script_file_only_is_check():
    d = Maps({1: zone([2], [(0, 10)], [5], b"other"), 2: zone([1])})
    r = {x["name"]: x for x in C.classify([leg("a", "NEWGAME", "Wf", "zone 1 1,1", "s0"), leg("n", "s0", "G:npc:0 Wf", "zone 1 1,1")], PT, d)}
    assert r["n"]["verdict"] == "check" and "script file of zone 1" in r["n"]["why"][0]


def test_platinum_only_zone_and_missing_warp():
    r = run([leg("a", "NEWGAME", "Wf", "zone 2 1,1", "s0"), leg("p", "s0", "G:warp:600 Wf", "zone 600 1,1", "s1"), leg("q", "s1", "G:warp:1", "zone 1 1,1")])
    assert r["p"]["verdict"] == "refuse" and "Platinum-only" in " ".join(r["p"]["why"])
    assert r["q"]["behind"] == "p" and r["q"]["verdict"] == "refuse"   # starts in zone 600
    d = Maps({1: zone([2]), 2: zone([])})
    r = {x["name"]: x for x in C.classify([leg("a", "NEWGAME", "Wf", "zone 2 1,1", "s0"), leg("w", "s0", "G:warp:1", "zone 1 1,1")], PT, d)}
    assert r["w"]["verdict"] == "refuse" and "warp 2->1 is not in D/P" in r["w"]["why"][0]


def test_walls():
    r = run([leg("a", "NEWGAME", "Wf", "zone 1 1,1", "s0"), leg("t1", "s0", "G:4,4", "zone 1 4,4"), leg("t2", "s0", "G:5,5", "zone 1 5,5"),
             leg("t3", "s0", "G:6,6", "zone 1 6,6"), leg("t4", "s0", "G:7,7", "zone 1 7,7")])
    assert r["t1"]["verdict"] == "carry"
    assert r["t2"]["verdict"] == "refuse" and "wall in D/P" in r["t2"]["why"][0]
    assert r["t3"]["verdict"] == "check" and "behaviour differs" in r["t3"]["why"][0]
    assert r["t4"]["verdict"] == "carry"   # no land in Platinum either: nothing to compare
    # a leg that ends in another zone than the tracked one: the tile may be another map's, so a wall is only a check
    r = run([leg("a", "NEWGAME", "Wf", "zone 1 1,1", "s0"), leg("t", "s0", "G:5,5 Pa", "zone 3 1,1")])
    assert r["t"]["verdict"] == "check" and "uncertain" in r["t"]["why"][0]


def test_start_zone_of_unstored_saves_and_behind():
    legs = [leg("new", "NEWGAME", "Wf", "zone 2 1,1"), leg("look", "room", "Wf", "zone 2 1,1"), leg("x", "room", "G:warp:1", "zone 1 1,1", "sx"),
            leg("y", "sx", "G:npc:0", "zone 1 1,1")]
    r = run(legs)
    assert r["look"]["start"] == 2 and r["x"]["verdict"] == "carry" and r["y"]["behind"] is None
    # the new game's own leg is refused when the D/P file has one
    r = run(legs, have_dst={"new"})
    assert r["new"]["verdict"] == "refuse" and "its own new" in r["new"]["why"][0]


def test_plan_lines():
    rows = C.classify([leg("a", "NEWGAME", "Wf", "zone 1 1,1", "s0"), leg("n", "s0", "G:warp:600", "zone 1 1,1")], PT, DP)
    out = C.plan_lines(rows)
    assert out[-1].startswith("2 legs: carry 0, check 1, refuse 1") and " refuse " in out[1], out


def test_end_zone_is_read_from_the_end_field():
    rows = C.classify([leg("a", "NEWGAME", "G:warp:2", "zone 2 5,6", "s0"), leg("b", "s0", "G:warp:1", "zone 1 9,9")], PT, DP)
    assert (rows[0]["end"], rows[1]["start"], rows[1]["end"]) == (2, 2, 1), rows
    assert C.classify([leg("c", "NEWGAME", "Wf", "not a position")], PT, DP)[0]["end"] is None


def test_version_spot_and_map_notes():
    pt = Maps({220: zone([], [(1, 10)]), 1: zone([], [(0, 10)])})
    dp = Maps({220: zone([], [(1, 10)]), 1: zone([], [(7, 10)])})
    notes = []
    C.classify_leg(leg("s", "x", "G:trig:1", "zone 220 1,1"), 220, pt, dp, notes)
    assert any(n.startswith("VERSION: Spear Pillar") for n in notes), notes
    notes = []
    C.classify_leg(leg("s", "x", "G:npc:0", "zone 1 1,1"), 1, pt, dp, notes)   # same tile, another uid: a hard token with a hint
    v, why, _ = C.classify_leg(leg("s", "x", "G:npc:0", "zone 1 1,1"), 1, pt, dp)
    assert v == "refuse" and "D/P has uid 7 on that tile" in why[0], why


def test_emit_lines():
    import route_port as P
    legs = [leg("a", "NEWGAME", "Wf", "zone 1 1,1", "pt-s0"), leg("b", "pt-s0", "G:warp:2", "zone 2 1,1", "pt-s1"), leg("c", "pt-s1", "G:warp:600", "zone 1 1,1")]
    rows = C.classify(legs, PT, DP)
    text = "\n".join(P.emit_lines(legs, rows, "pt", "dp"))
    assert "a | NEWGAME | Wf | zone 1 1,1 | dp-s0" in text and "b | dp-s0 | G:warp:2 | zone 2 1,1 | dp-s1" in text, text
    assert "# CHECK: the new game's keys" in text and "# REFUSED: warp 2->600" in text and "\n# c | dp-s1 |" in text, text
    assert "pe-s0" in "\n".join(P.emit_lines(legs, rows, "pt", "pe"))


if __name__ == "__main__":
    bad = 0
    for name, fn in sorted(globals().items()):
        if name.startswith("test_"):
            try:
                fn()
                print("ok", name)
            except Exception as e:  # noqa: BLE001
                bad += 1
                print("FAIL", name, repr(e))
    sys.exit(1 if bad else 0)
