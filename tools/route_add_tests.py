#!/usr/bin/env python3
"""Tests for tools/route_add.py (route.py GAME add), no game needed: python3 tools/route_add_tests.py   (prints "ok" per test,
exits 1 on a failure)"""
import os
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import route_add as A  # noqa: E402

SPEC = "gym-out | b-badge3 | Pa G:warp:31 Wf S W30 | ? | b-r4-0"
DUMP = """map: B zone 31 player 17,62
story (B zone 31; the snapshot at V-blank 6 in zone 31)
changed since the snapshot (4):
  flag 0x0280 = 0 (was 1; V-blank 400, zone 31)
  flag 0x0320 = 1 (was 0; V-blank 400, zone 31)
  work 0x40af = 3 (was 2; V-blank 410, zone 31)
  flag 0x0101 = 1 (was 0; V-blank 420, zone 31) FLAG_SOMETHING
temp flags set now: none
"""


def test_parse_spec():
    s = A.parse_spec(SPEC)
    assert s == dict(name="gym-out", start="b-badge3", tokens="Pa G:warp:31 Wf S W30", end="?", save="b-r4-0", flags="")
    assert A.parse_spec("a | NEWGAME | Pa S | zone 7 12,4 | - | encounters quick")["flags"] == "encounters quick"
    assert A.parse_spec("a | s | Pa | zone 29 -3,4 | -")["end"] == "zone 29 -3,4"
    for bad in ("a | b | c | d", "a b | s | Pa | ? | -", "a | s | | ? | -", "a | s | Pa | nowhere | -", "a | s | Pa | ? | x y", "a|b|c|?|-|f|g"):
        try:
            A.parse_spec(bad)
        except ValueError:
            continue
        raise AssertionError("accepted " + bad)


def test_parse_spec_file():
    legs = A.parse_spec_file("# one\n\ndesc: first leg\na | s | Pa | ? | x\n#two\nb | x | Pa | ? | -\n")
    assert legs == [("a | s | Pa | ? | x", ["# one"], "first leg"), ("b | x | Pa | ? | -", ["#two"], None)]


def routes(text):
    d = Path(tempfile.mkdtemp())
    (d / "tools/routes").mkdir(parents=True)
    (d / "tools/routes/b.txt").write_text(text)
    return d, d / "tools/routes/b.txt"


def test_write_leg_adds_after_the_last_leg_and_keeps_a_trailing_note():
    d, p = routes("# head\nold | s | Pa | zone 1 1,1 | x\n# NEXT: a note\n")
    spec = A.parse_spec(SPEC)
    assert A.write_leg(p, spec, ["why", "# more"]) == "added"
    assert p.read_text() == ("# head\nold | s | Pa | zone 1 1,1 | x\n# why\n# more\n"
                             "gym-out | b-badge3 | Pa G:warp:31 Wf S W30 | zone 0 0,0 | b-r4-0\n# NEXT: a note\n")


def test_write_leg_replaces_a_leg_and_its_comments_only_when_given_new_ones():
    d, p = routes("a | s | Pa | zone 1 1,1 | x\n# about b\nb | s | Pa | zone 2 2,2 | y | quick\nc | s | Pa | zone 3 3,3 | z\n")
    spec = dict(A.parse_spec("b | t | Pa W1 | zone 5 5,5 | y2"))
    assert A.write_leg(p, spec, []) == "replaced"   # comments stay
    assert p.read_text() == "a | s | Pa | zone 1 1,1 | x\n# about b\nb | t | Pa W1 | zone 5 5,5 | y2\nc | s | Pa | zone 3 3,3 | z\n"
    assert A.write_leg(p, spec, ["new"]) == "replaced"   # the old comment block goes
    assert p.read_text() == "a | s | Pa | zone 1 1,1 | x\n# new\nb | t | Pa W1 | zone 5 5,5 | y2\nc | s | Pa | zone 3 3,3 | z\n"
    A.write_leg(p, A.parse_spec("c | t | Pa | ? | -  | encounters"), [])
    assert p.read_text().splitlines()[-1] == "c | t | Pa | zone 0 0,0 | - | encounters"
    # a name that is another's prefix is not it
    A.write_leg(p, A.parse_spec("b | u | Pa | ? | -"), [])
    assert "\nb | u | Pa | zone 0 0,0 | -\n" in p.read_text() and p.read_text().count("\nb | ") == 1


def test_readme_add_once():
    d = Path(tempfile.mkdtemp())
    (d / "README").write_text("b-old   something")   # no final newline
    assert A.readme_add(d, "b-r4-0", "b-r4-0   text") is True
    assert A.readme_add(d, "b-r4-0", "b-r4-0   other") is False
    assert A.readme_add(d, "b-old", "b-old   other") is False
    assert (d / "README").read_text() == "b-old   something\nb-r4-0   text\n"
    assert A.readme_line("b-r4-0", "Black: out", A.parse_spec(SPEC), "b") == "b-r4-0".ljust(14) + " Black: out   (route b gym-out from b-badge3)"


def test_story_changes_lists_named_then_set_flags_then_work_then_cleared():
    assert A.story_changes(DUMP) == ["flag 0x0101 = 1 FLAG_SOMETHING", "flag 0x0320 = 1", "work 0x40af = 3 (was 2)", "flag 0x0280 = 0"]
    assert A.story_changes("changed since the snapshot (0):\ntemp flags set now: none\n") == []
    assert A.story_changes("") == []


OUT_OK = """b gym-out: look zone 31 17,62 4s v=1237 map=/w/b-gym-out-map/ (end learned: zone 31 17,62)
--- /w/b-gym-out-map/mapdump-02-end.txt
""" + DUMP + """
0/1 ok in 3 s; 0 game frames in 2 leg seconds (0 frames/s)
"""
OUT_REP = """b gym-out: ok zone 31 17,62 4s v=1237
--- /w/b-gym-out-map/mapdump-02-end.txt
""" + DUMP + """b gym-out: repeat x3 SAME zone 31 17,62 v=1237 save=a0cfd4145e
1/1 ok in 9 s; 3000 game frames in 12 leg seconds (250 frames/s)
"""


def test_parse_output():
    r = A.parse_output(OUT_OK, "b", "gym-out")
    assert (r["verdict"], r["learned"], r["repeat"], r["dump"]) == ("look", "zone 31 17,62", None, "/w/b-gym-out-map/mapdump-02-end.txt")
    assert "changed since the snapshot (4)" in r["dump_text"] and "ok in" not in r["dump_text"]
    r = A.parse_output(OUT_REP, "b", "gym-out")
    assert (r["verdict"], r["same"], r["learned"]) == ("ok", True, None)
    assert "temp flags" in r["dump_text"] and "repeat" not in r["dump_text"]
    r = A.parse_output(OUT_REP.replace("SAME zone 31 17,62 v=1237 save=a0cfd4145e", "DIFFERENT v 1 / 2 / 3"), "b", "gym-out")
    assert r["same"] is False and r["repeat"].endswith("v 1 / 2 / 3")
    assert A.parse_output("route: no such leg: x\n", "b", "x")["line"] is None


def test_why_prefers_the_pilots_reason_then_a_crash():
    w = Path(tempfile.mkdtemp())
    (w / "b-x.log").write_text("pilot: event off\npilot: no path: no path from 1,2 to warp:9 (G token G:warp:9)\npilot: stuck: no path at V-blank 5\n")
    assert A.why(w, "b", "x") == "pilot: no path: no path from 1,2 to warp:9 (G token G:warp:9)"
    (w / "b-y.log").write_text("pilot: event off\nCRASH at foo.c:12\npilot: stuck\n")
    assert A.why(w, "b", "y") == "CRASH at foo.c:12"
    (w / "b-z.log").write_text("pilot: event off\npilot: stuck\n")
    assert A.why(w, "b", "z") == "pilot: stuck"
    assert A.why(w, "b", "none") == ""


class Fake:
    """a route.py stand-in: scripted outputs, the argv of each call kept"""

    def __init__(self, outs):
        self.outs, self.calls = list(outs), []

    def __call__(self, argv):
        self.calls.append(argv)
        return self.outs.pop(0)


def ctx_for(d, store_msg="stored X: add its line to the README"):
    work = d / "work"
    work.mkdir()
    saves = d / "saves"
    saves.mkdir()
    stored = []

    def store(save, out, replace):
        stored.append((save, str(out), replace))
        return store_msg
    return dict(root=d, saves=saves, work=work, store=store), stored


def test_add_leg_learns_then_repeats_then_stores_and_writes_the_readme():
    d, p = routes("")
    ctx, stored = ctx_for(d)
    f = Fake([OUT_OK, OUT_REP])
    ok, out = A.add_leg("b", A.parse_spec(SPEC), ["why"], "Black: out of the gym", False, ctx, runner=f)
    assert ok and len(out) <= 8, out
    assert f.calls == [["gym-out", "--map", "--learn", "--repeat", "2"], ["gym-out", "--map", "--no-build", "--repeat", "2"]]   # (no repeat line in the first: the serial way)
    assert out[0].startswith("b gym-out: ok zone 31 17,62") and out[0].endswith("(added, end learned)") and "map=" not in out[0]
    assert out[1].startswith("story: 4 changed: flag 0x0101 = 1 FLAG_SOMETHING; flag 0x0320 = 1;")
    assert out[2] == "repeat x3 SAME zone 31 17,62 v=1237 save=a0cfd4145e"
    assert out[3] == "stored b-r4-0.bin + README line" and out[4].startswith("end dump: ")
    assert stored == [("b-r4-0", str(ctx["work"] / "b-gym-out.save.bin"), "")]
    assert (ctx["saves"] / "README").read_text() == "b-r4-0".ljust(14) + " Black: out of the gym   (route b gym-out from b-badge3)\n"
    assert p.read_text() == "# why\ngym-out | b-badge3 | Pa G:warp:31 Wf S W30 | zone 0 0,0 | b-r4-0\n"   # the placeholder end: the fake route.py does not learn


def test_add_leg_learns_and_repeats_in_one_route_py_run_when_route_py_did_the_repeats():
    d, p = routes("")
    ctx, stored = ctx_for(d)
    one = OUT_REP.replace("b gym-out: ok zone 31 17,62 4s v=1237", "b gym-out: ok zone 31 17,62 4s v=1237 (end learned: zone 31 17,62)", 1)
    f = Fake([one])
    ok, out = A.add_leg("b", A.parse_spec(SPEC), [], "Black: out of the gym", False, ctx, runner=f)
    assert ok and len(f.calls) == 1 and f.calls[0] == ["gym-out", "--map", "--learn", "--repeat", "2"], f.calls
    assert out[0] == "b gym-out: ok zone 31 17,62 4s v=1237 (added, end learned)", out
    assert "repeat x3 SAME zone 31 17,62 v=1237 save=a0cfd4145e" in out and any(l.startswith("stored b-r4-0.bin") for l in out), out
    assert stored == [("b-r4-0", str(ctx["work"] / "b-gym-out.save.bin"), "")]


def test_add_leg_with_an_end_runs_once_and_does_not_learn():
    d, p = routes("")
    ctx, stored = ctx_for(d, "not stored: b-r4-0.bin exists (--replace b-r4-0 works for b2-* and w2-* only)")
    f = Fake([OUT_REP])
    ok, out = A.add_leg("b", A.parse_spec(SPEC.replace("?", "zone 31 17,62")), [], "", False, ctx, runner=f)
    assert f.calls == [["gym-out", "--map", "--repeat", "2"]]
    assert ok and out[0].endswith("(added)") and out[-2].startswith("NOT STORED: b-r4-0.bin exists"), out
    assert not (ctx["saves"] / "README").exists()


def test_add_leg_failures_say_why_and_where_the_dump_is():
    d, p = routes("")
    ctx, stored = ctx_for(d)
    (ctx["work"] / "b-gym-out.log").write_text("pilot: no path: no path from 1,2 to warp:9 (G token G:warp:9)\npilot: stuck: no path at V-blank 5\n")
    stuck = "b gym-out: stuck zone 29 32,5 2s map=/w/b-gym-out-map/\n--- /w/b-gym-out-map/mapdump-01-stuck.txt\n" + DUMP + "\n0/1 ok in 3 s\n"
    ok, out = A.add_leg("b", A.parse_spec(SPEC), [], "", False, ctx, runner=Fake([stuck]))
    assert not ok and len(out) <= 8
    assert out[0] == "b gym-out: stuck zone 29 32,5 2s (added)"
    assert out[-3].startswith("  > no path: G:warp:9: ") and out[-2].startswith("  > try: ")   # tools/route_triage.py's lines
    assert out[-1] == "FAILED (stuck): dump /w/b-gym-out-map/mapdump-01-stuck.txt"
    assert stored == []
    ok, out = A.add_leg("b", A.parse_spec(SPEC), [], "", False, ctx, runner=Fake(["route: no such leg: gym-out\n"]))
    assert not ok and out[0].startswith("no verdict from route.py: route: no such leg")


def test_add_leg_does_not_store_a_repeat_that_differs():
    d, p = routes("")
    ctx, stored = ctx_for(d)
    diff = OUT_REP.replace("SAME zone 31 17,62 v=1237 save=a0cfd4145e", "DIFFERENT save a / b / c")
    ok, out = A.add_leg("b", A.parse_spec(SPEC.replace("?", "zone 31 17,62")), [], "", False, ctx, runner=Fake([diff]))
    assert not ok and out[-1].startswith("NOT STORED") and stored == []


def test_add_leg_look_leg_and_no_save_and_replace():
    d, p = routes("")
    ctx, stored = ctx_for(d)
    look = "b lk: look zone 31 1,1 3s map=/w/b-lk-map/\n--- /w/b-lk-map/mapdump-01.txt\n" + DUMP + "\n"
    ok, out = A.add_leg("b", A.parse_spec("lk | s | Pa Md C | zone 0 0,0 | -"), [], "", False, ctx, runner=Fake([look]))
    assert ok and out[-1] == "look leg: the map dump is /w/b-lk-map/mapdump-01.txt"
    rep = OUT_REP.replace("gym-out", "ns")
    ok, out = A.add_leg("b", A.parse_spec("ns | s | Pa | zone 31 17,62 | -"), [], "", False, ctx, runner=Fake([rep]))
    assert ok and out[-1].startswith("no save (save is -)")
    ok, out = A.add_leg("b", A.parse_spec("ns | s | Pa | zone 31 17,62 | w2-x"), [], "", True, ctx, runner=Fake([rep]))
    assert stored == [("w2-x", str(ctx["work"] / "b-ns.save.bin"), "w2-x")]   # --replace passes the save's name to route.py's store


def test_final_dump_finds_the_repeat_s_copy():
    w = Path(tempfile.mkdtemp())
    (w / "b-x-r2-map").mkdir()
    (w / "b-x-r2-map/mapdump-02.txt").write_text("m")
    assert A.final_dump(w, "b", "x", str(w / "b-x-map/mapdump-02.txt")) == str(w / "b-x-r2-map/mapdump-02.txt")
    (w / "b-x-map").mkdir()
    (w / "b-x-map/mapdump-02.txt").write_text("m")
    assert A.final_dump(w, "b", "x", str(w / "b-x-map/mapdump-02.txt")) == str(w / "b-x-map/mapdump-02.txt")


def test_route_py_dispatches_add_and_rejects_a_bad_spec_before_running_anything():
    r = subprocess.run([sys.executable, os.path.join(HERE, "route.py"), "b", "add", "only | three | fields"], capture_output=True, text=True)
    assert r.returncode == 2 and "need name | start | tokens | end | save" in r.stdout, (r.stdout, r.stderr)


def test_add_honours_bwport_routes_dir():
    """BWPORT_ROUTES_DIR set: the leg goes to GAME.txt there (created when missing) and tools/routes/ stays untouched"""
    d, p = routes("")
    other = Path(tempfile.mkdtemp())
    before = p.read_text()
    old = os.environ.get("BWPORT_ROUTES_DIR")
    os.environ["BWPORT_ROUTES_DIR"] = str(other)
    try:
        ctx, _ = ctx_for(d)
        f = Fake([OUT_OK, OUT_REP])
        ok, out = A.add_leg("b", A.parse_spec(SPEC), [], "", False, ctx, runner=f)
        assert ok, out
        assert (other / "b.txt").read_text() == "gym-out | b-badge3 | Pa G:warp:31 Wf S W30 | zone 0 0,0 | b-r4-0\n"
        assert p.read_text() == before
        del os.environ["BWPORT_ROUTES_DIR"]
        assert A.routes_file(d, "b") == d / "tools/routes/b.txt"
    finally:
        if old is None:
            os.environ.pop("BWPORT_ROUTES_DIR", None)
        else:
            os.environ["BWPORT_ROUTES_DIR"] = old


def test_look_passes_full_map_to_route():
    """route.py GAME look SAVE --full-map: the flag reaches the route.py run (it was an unknown argument before)"""
    seen = []

    class R:
        stdout = ""

    def fake(cmd, **kw):
        seen.append(cmd)
        return R()

    d = tempfile.mkdtemp()
    Path(d, "s1.bin").write_bytes(b"x")
    old = A.subprocess.run
    A.subprocess.run = fake
    try:
        for extra, want in (([], False), (["--full-map"], True)):
            seen.clear()
            rc = A.look("b", ["s1", "Pa"] + extra + ["--no-build"], HERE + "/..", d, d, None)
            assert rc == 1 and len(seen) == 1 and ("--full-map" in seen[0]) == want and "--map" in seen[0], seen
    finally:
        A.subprocess.run = old

HG_SPEC = "gym-out | hg-y | Pa G:warp:31 Wf S W30 | ? | hg-z"


def both_root(extra_ss=""):
    d = Path(tempfile.mkdtemp())
    (d / "tools/routes").mkdir(parents=True)
    (d / "tools/routes/hg.txt").write_text("a | NEWGAME | Pa | zone 1 1,1 | hg-x\nb | hg-x | Pa | zone 2 2,2 | hg-y\n# tail note\n")
    (d / "tools/routes/ss.txt").write_text("a | NEWGAME | Pa | zone 1 1,1 | ss-x\nb | ss-x | Pa | zone 2 2,2 | ss-y\n" + extra_ss)
    return d


def game_out(text, g):
    return text.replace("b gym-out", g + " gym-out")


def test_write_leg_after_a_named_leg():
    d, p = routes("a | s | Pa | zone 1 1,1 | x\nb | s | Pa | zone 2 2,2 | y\nc | s | Pa | zone 3 3,3 | z\n")
    A.write_leg(p, A.parse_spec("n | s | Pa | zone 4 4,4 | -"), [], after="a")
    assert [l.split(" |")[0] for l in p.read_text().splitlines()] == ["a", "n", "b", "c"]
    A.write_leg(p, A.parse_spec("m | s | Pa | zone 4 4,4 | -"), [], after="nope")   # unknown predecessor: the end
    assert p.read_text().splitlines()[-1].startswith("m |")


def test_twin_dp_pe():
    assert [A.twin_name(x) for x in ("dp-start", "NEWGAME", "-", "pe-x")] == ["pe-start", "NEWGAME", "-", "pe-x"]
    d = Path("/r")
    assert A.seg_paths(d, "dp_segA.txt", True) == (d / "tools/routes/dp_segA.txt", d / "tools/routes/pe_segA.txt")
    assert A.TWINS == {"hg": "ss", "dp": "pe"}
    r = subprocess.run([sys.executable, os.path.join(HERE, "route.py"), "pe", "add", HG_SPEC, "--both"], capture_output=True, text=True)
    assert r.returncode == 2 and "--both is for" in r.stderr, (r.stdout, r.stderr)


def test_twin_name_and_seg_paths():
    assert [A.twin_name(x) for x in ("hg-segD-seam", "NEWGAME", "-", "hg-x")] == ["ss-segD-seam", "NEWGAME", "-", "ss-x"]
    d = Path("/r")
    assert A.seg_paths(d, "hg_segD.txt", True) == (d / "tools/routes/hg_segD.txt", d / "tools/routes/ss_segD.txt")
    assert A.seg_paths(d, "/x/hg_segD.txt", False) == (Path("/x/hg_segD.txt"), None)
    try:
        A.seg_paths(d, "segD.txt", True)
    except ValueError:
        pass
    else:
        raise AssertionError("a --both segment file without the hg prefix was accepted")


def test_add_checked_both_runs_hg_then_ss_after_the_same_predecessor_and_prints_one_line_each():
    d = both_root("c | ss-y | Pa | zone 3 3,3 | ss-c\n")
    ctx, stored = ctx_for(d)
    fh = Fake([game_out(OUT_OK, "hg"), game_out(OUT_REP, "hg")])
    fs = Fake([game_out(OUT_REP, "ss")])
    ok, lines = A.add_checked("hg", True, A.parse_spec(HG_SPEC), ["why"], "HG: out of the gym", False, ctx, runners=dict(hg=fh, ss=fs))
    assert ok and len(lines) == 2, lines
    assert lines[0].startswith("hg gym-out: ok zone 31 17,62") and " SAME" in lines[0] and "stored" in lines[0], lines
    assert lines[1].startswith("ss gym-out: ok zone 31 17,62") and " SAME" in lines[1], lines
    assert [s[0] for s in stored] == ["hg-z", "ss-z"]
    hg = (d / "tools/routes/hg.txt").read_text().splitlines()
    ss = (d / "tools/routes/ss.txt").read_text().splitlines()
    assert hg[-3] == "# why" or hg[2] == "# why", hg
    assert hg[3] == "gym-out | hg-y | Pa G:warp:31 Wf S W30 | zone 0 0,0 | hg-z", hg   # after b; the tail note stays last (the fake does not learn)
    assert hg[-1] == "# tail note"
    assert ss[2] == "# why" and ss[3] == "gym-out | ss-y | Pa G:warp:31 Wf S W30 | zone 31 17,62 | ss-z" and ss[4].startswith("c |"), ss
    assert fs.calls[0][:1] == ["gym-out"] and "--learn" not in fs.calls[0] and "--no-build" in fs.calls[0]   # ss: the hg end, no build
    readme = (d / "saves/README").read_text()
    assert "hg-z " in readme and "ss-z " in readme and "(route ss gym-out from ss-y)" in readme, readme


def test_add_checked_ss_that_ends_elsewhere_exits_not_ok_and_keeps_hg():
    d = both_root()
    ctx, stored = ctx_for(d)
    bad = game_out(OUT_REP, "ss").replace("zone 31 17,62", "zone 31 17,63")
    ok, lines = A.add_checked("hg", True, A.parse_spec(HG_SPEC), [], "", False, ctx,
                              runners=dict(hg=Fake([game_out(OUT_OK, "hg"), game_out(OUT_REP, "hg")]), ss=Fake([bad])))
    assert not ok and any("ss DIFFERS from hg" in l and "17,63" in l for l in lines), lines
    assert [s[0] for s in stored][:1] == ["hg-z"] and "gym-out | hg-y" in (d / "tools/routes/hg.txt").read_text()


def test_add_checked_hg_failure_skips_ss():
    d = both_root()
    ctx, stored = ctx_for(d)
    fs = Fake([])
    ok, lines = A.add_checked("hg", True, A.parse_spec(HG_SPEC), [], "", False, ctx,
                              runners=dict(hg=Fake(["route: no such leg\n"]), ss=fs))
    assert not ok and fs.calls == [] and not stored and "ss.txt" and "gym-out" not in (d / "tools/routes/ss.txt").read_text()


def test_add_checked_refuses_a_name_that_exists_in_either_file_and_changes_nothing():
    for which in ("hg", "ss"):
        d = both_root()
        pth = d / "tools/routes" / f"{which}.txt"
        pth.write_text(pth.read_text() + f"gym-out | {which}-y | Pa | zone 1 1,1 | -\n")
        before = {f: (d / "tools/routes" / f).read_text() for f in ("hg.txt", "ss.txt")}
        ctx, _ = ctx_for(d)
        f = Fake([])
        ok, lines = A.add_checked("hg", True, A.parse_spec(HG_SPEC), [], "", False, ctx, runners=dict(hg=f, ss=f))
        assert not ok and lines[0].startswith(f"REFUSED: {which} gym-out is already in {which}.txt") and f.calls == [], lines
        assert before == {f: (d / "tools/routes" / f).read_text() for f in ("hg.txt", "ss.txt")}


def test_add_checked_segment_writes_the_segment_files_and_not_hg_txt():
    d = both_root()
    (d / "tools/routes/hg_segD.txt").write_text("r44 | hg-x | Pa | zone 5 5,5 | hg-sd1\n")
    (d / "tools/routes/ss_segD.txt").write_text("r44 | ss-x | Pa | zone 5 5,5 | ss-sd1\n")
    before = (d / "tools/routes/hg.txt").read_text()
    ctx, _ = ctx_for(d)
    seen = []

    def runner(g):
        def f(argv):
            seen.append((g, argv))
            return game_out(OUT_OK if "--learn" in argv else OUT_REP, g)
        return f
    ok, lines = A.add_checked("hg", True, A.parse_spec(HG_SPEC.replace("hg-y", "hg-sd1")), [], "", False, ctx, segment="hg_segD.txt",
                              runners=dict(hg=runner("hg"), ss=runner("ss")))
    assert ok, lines
    assert (d / "tools/routes/hg.txt").read_text() == before
    assert (d / "tools/routes/hg_segD.txt").read_text().splitlines()[-1] == "gym-out | hg-sd1 | Pa G:warp:31 Wf S W30 | zone 0 0,0 | hg-z"
    assert (d / "tools/routes/ss_segD.txt").read_text().splitlines()[-1] == "gym-out | ss-sd1 | Pa G:warp:31 Wf S W30 | zone 31 17,62 | ss-z"


def test_route_py_add_rejects_bad_both_arguments_before_running_anything():
    for argv, msg in ((["b", "add", HG_SPEC, "--both"], "--both is for"), (["hg", "add", HG_SPEC, "--parallel"], "--parallel needs --both")):
        r = subprocess.run([sys.executable, os.path.join(HERE, "route.py")] + argv, capture_output=True, text=True)
        assert r.returncode == 2 and msg in r.stderr, (r.stdout, r.stderr)
    r = subprocess.run([sys.executable, os.path.join(HERE, "route.py"), "hg", "add", HG_SPEC, "--both", "--segment", "segD.txt"],
                       capture_output=True, text=True)
    assert r.returncode == 2 and "must start with hg" in r.stdout, (r.stdout, r.stderr)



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
