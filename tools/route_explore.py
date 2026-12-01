#!/usr/bin/env python3
"""route.py GAME explore SAVE [--to-warp ZONE | --to-npc N | --to-trig N | --to-bg N | --to-item N | --to X,Z | --tok "TOKENS"] ... [--wf N]

Several hops of a look in ONE run: starts from SAVE (a library name or a .bin path), walks to each target in the order given
(G:warp:ZONE, G:npc:N, G:trig:N, G:bg:N, G:item:N, G:X,Z; --tok adds raw pilot tokens as a hop), settles --wf frames (default 30) and
writes a map dump after each hop. Prints, per hop, where the pilot stood afterwards (zone x,z) or where it stopped and why
(route_triage's lines), then the TABLE of targets of the map the run ended on: warps (to which zone), actors (uid, the script
that talking to it runs, how they move, the trainers' sight), triggers, BG events (signs), each with whether the planner finds a
way to it. With no hop it is just the table of the start map. The run's own copy of the save is used: the library is never touched.
Sample: route.py hg explore hg-out2 --to-warp 61 --to-npc 3      Tests: python3 tools/route_explore_tests.py"""
import argparse
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

import route_triage as T

NAME = "exploreleg"
PLACEHOLDER = "zone 0 0,0"
MAXROWS = 40
WIDTH = 170
HOPS = {"to_warp": "G:warp:%s", "to_npc": "G:npc:%s", "to_trig": "G:trig:%s", "to_bg": "G:bg:%s", "to_item": "G:item:%s", "to": "G:%s"}
NEAR = ((0, 1), (0, -1), (1, 0), (-1, 0))


class Hop(argparse.Action):
    """every --to-* option appends (kind, value) to ONE list: the hops keep the order they were typed in"""
    def __call__(self, parser, ns, values, option_string=None):
        ns.hops.append((self.dest, values))


def parser(game):
    ap = argparse.ArgumentParser(prog=f"route.py {game} explore", description=__doc__.split("\n\n")[0],
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.set_defaults(hops=[])
    ap.add_argument("save", help="the start save: a name in the library or a .bin path")
    for opt, what in (("to-warp", "warp by its destination ZONE, as G:warp:ZONE (the table's \"-> zone\")"), ("to-npc", "actor uid"), ("to-trig", "trigger number (T<n>)"),
                      ("to-bg", "BG event number (b<n>: a sign, a hidden item)"), ("to-item", "item ball uid")):
        ap.add_argument("--" + opt, dest=opt.replace("-", "_"), action=Hop, metavar="N", help="hop: walk to the " + what)
    ap.add_argument("--to", dest="to", action=Hop, metavar="X,Z", help="hop: walk to the tile X,Z")
    ap.add_argument("--tok", dest="tok", action=Hop, metavar="TOKENS", help="hop: raw pilot tokens (a talk's answers, a key)")
    ap.add_argument("--wf", type=int, default=30, help="settle frames after each hop (default 30)")
    ap.add_argument("--no-build", action="store_true")
    ap.add_argument("--full", action="store_true", help="Gen 4: after the table, the WHOLE map of the zone the run ended in, read from the ROM "
                    "(tools/route_zonemap.py: every chunk, field-move objects, walkable regions and their doors), not the loaded window")
    return ap


def hop_tokens(hops, wf):
    """(the pilot string, the hops' tokens): Md (the start map), then per hop `TOKEN Wf:N Md`, then C"""
    out, names = ["Md"], []
    for kind, val in hops:
        tok = val.strip() if kind == "tok" else HOPS[kind] % val.replace(" ", "")
        names.append(tok)
        out += [tok, f"Wf:{wf}", "Md"]
    return " ".join(out + ["C"]), names


def dump_files(mapdir):
    """(the run's Md dumps in order, the stopping dump or None): the last `stuck` / `timeout` dump ends a run that did not finish"""
    files = sorted(Path(mapdir).glob("mapdump-*.txt"))
    stop = [f for f in files if re.search(r"-(stuck|timeout)\.txt$", f.name)]
    mds = [f for f in files if not re.search(r"-(stuck|timeout|end)\.txt$", f.name)]
    return mds, (stop[-1] if stop else None)


def where(text):
    """(zone, (x, z)) of a dump's header, or None"""
    d = T.parse_dump(text)
    return (d["zone"], d["player"]) if d["zone"] is not None else None


def pos(at, rail):
    return "%d,%d" % at if at else "rail[" + (rail or "?") + "]"


# ---------------------------------------------------------------- the table of one dump
def lists(text):
    """the dump's lists as dicts, beyond what route_triage.parse_dump keeps (a warp's type, an actor's move and sight, a BG event)"""
    out = dict(warps=[], actors=[], trigs=[], bgs=[])
    for l in text.splitlines():
        if l.startswith("story ("):
            break
        m = re.match(r"\s+D(\d+) (?:(-?\d+),(-?\d+)|rail\[(\S+)\]) (\d+)x(\d+) -> zone (\d+) warp (\d+) \(([^,)]*)(?:, arrive facing (\d))?", l)
        if m:
            out["warps"].append(dict(n=int(m.group(1)), at=(int(m.group(2)), int(m.group(3))) if m.group(2) else None, rail=m.group(4),
                                     w=int(m.group(5)), h=int(m.group(6)), zone=int(m.group(7)), dest=int(m.group(8)), type=m.group(9),
                                     camera="(camera" in l, facing=int(m.group(10)) if m.group(10) else None))
        m = re.match(r"\s+N uid (\d+) at (-?\d+),(-?\d+)(?: y -?\d+)? \(from [^)]*\) code (\d+) move (\d+)(.*)", l)
        if m:
            sees = re.search(r"sees (.*?) (\d+) tiles", m.group(6))
            out["actors"].append(dict(uid=int(m.group(1)), at=(int(m.group(2)), int(m.group(3))), rail=None, code=int(m.group(4)),
                                      move=int(m.group(5)), sees=f"{sees.group(1)} {sees.group(2)}" if sees else "",
                                      other="other layer" in m.group(6)))
        m = re.match(r"\s+N uid (\d+) at rail\[(\S+)\] code (\d+) move (\d+)", l)
        if m:
            out["actors"].append(dict(uid=int(m.group(1)), at=None, rail=m.group(2), code=int(m.group(3)), move=int(m.group(4)), sees="", other=False))
        m = re.match(r"\s+T(\d+) (?:(-?\d+),(-?\d+)|rail\[(\S+)\]) (\d+)x(\d+) script (\d+) \(work (0x[0-9a-f]+) = (\d+)", l)
        if m:
            out["trigs"].append(dict(n=int(m.group(1)), at=(int(m.group(2)), int(m.group(3))) if m.group(2) else None, rail=m.group(4),
                                     w=int(m.group(5)), h=int(m.group(6)), script=int(m.group(7)), work=m.group(8), want=int(m.group(9))))
        m = re.match(r"\s+b(\d+) (?:(-?\d+),(-?\d+)|rail\[(\S+)\]) script (\d+) dir (\d+)", l)
        if m:
            out["bgs"].append(dict(n=int(m.group(1)), at=(int(m.group(2)), int(m.group(3))) if m.group(2) else None, rail=m.group(4),
                                   script=int(m.group(5)), dir=int(m.group(6))))
    return out


def tiles(at, w=1, h=1):
    return {(at[0] + i, at[1] + j) for i in range(w) for j in range(h)} if at else set()


def beside(at):
    return {(at[0] + x, at[1] + z) for x, z in NEAR} if at else set()


def reach(d, goals):
    """how the planner sees the way from the player to the goal tiles: 'free', 'via an actor', 'no way', 'here', or '' (cannot say)"""
    if not goals or not d["grid"] or d["player"] is None:
        return ""
    if d["player"] in goals:
        return "here"
    path = T.blockers(d, goals)
    if path is None:
        return "no way"
    if not path:
        return "free"
    kinds = []
    for cls, _ in path:
        n = T.NAMES.get(cls, cls)
        if n not in kinds:
            kinds.append(n)
    return "via " + ", ".join(kinds)


def stand_hint(w):
    """a mat-key warp (Gen 4: the tile fires when its key is pressed on it) is not 'free' to reach: the walk must end pressing the key"""
    if w["type"] != "mat-key" or w["facing"] is None or w["rail"]:
        return ""
    return f" (stand on it and press {('up', 'down', 'left', 'right')[w['facing'] ^ 1]}: G:warp / G:door / G:X,Z do)"


def scripts_of(game, zone):
    """{uid: script id} of the zone's actors from story.py's data (the script a talk runs); {} when the game data is not there"""
    try:
        import story
        g = story.Game(game)
        return {a["uid"]: a["scr"] for a in g.atlas["zones"][zone]["npcs"]}
    except Exception:
        return {}


def table(game, text, scr=None):
    """the lines of the target table for a dump's text"""
    d, ls = T.parse_dump(text), lists(text)
    scr = scr if scr is not None else (scripts_of(game, d["zone"]) if d["zone"] is not None else {})
    out = [f"targets in zone {d['zone']} (player at {d['player'][0]},{d['player'][1]}; reach = the planner's view from there):"]

    def section(title, rows):
        if not rows:
            return
        out.append(f"{title} ({len(rows)}):")
        out.extend("  " + T.cut(r, WIDTH) for r in rows[:MAXROWS])
        if len(rows) > MAXROWS:
            out.append(f"  ... {len(rows) - MAXROWS} more")
    section("warps  --to-warp ZONE (G:warp:ZONE walks to a door that leads there)", [
        f"D{w['n']:<3} {pos(w['at'], w['rail']):<10} {w['w']}x{w['h']} -> zone {w['zone']} warp {w['dest']} ({w['type']}"
        + (f", scripted door: story.py {game} who-warps {d['zone']}" if w["camera"] else "") + f") {reach(d, tiles(w['at'], w['w'], w['h']))}"
        + stand_hint(w)
        for w in ls["warps"]])
    section("actors --to-npc N (talk or fight) | --to-item N", [
        f"uid {a['uid']:<4} {pos(a['at'], a['rail']):<10} code {a['code']} move {a['move']}"
        + (f" script {scr[a['uid']]}" if a["uid"] in scr else "") + (f" sees {a['sees']}" if a["sees"] else "")
        + (" (other layer)" if a["other"] else "") + " " + reach(d, beside(a["at"])) for a in ls["actors"]])
    section("triggers --to-trig N (the scene runs when the player stands on the tile)", [
        f"T{t['n']:<3} {pos(t['at'], t['rail']):<10} {t['w']}x{t['h']} script {t['script']} when work {t['work']} == {t['want']} "
        + reach(d, tiles(t["at"], t["w"], t["h"])) for t in ls["trigs"]])
    section("BG events --to-bg N (signs, hidden items: the player stands next to it)", [
        f"b{b['n']:<3} {pos(b['at'], b['rail']):<10} script {b['script']} dir {b['dir']} " + reach(d, beside(b["at"])) for b in ls["bgs"]])
    if len(out) == 1:
        out.append("  (nothing listed: the dump has no warps, actors, triggers or BG events)")
    return out


# ---------------------------------------------------------------- the run
def start_save(save, saves):
    """(name in the library or a temporary one, env BWPORT_SAVES or None, error text)"""
    if save.endswith(".bin") or "/" in save:
        p = Path(save)
        if not p.exists():
            return None, None, f"no such save file {save}"
        tmp = Path(tempfile.mkdtemp(prefix="explore-saves-"))
        (tmp / "explorestart.bin").write_bytes(p.read_bytes())
        return "explorestart", str(tmp), ""
    if not (Path(saves) / f"{save}.bin").exists():
        return None, None, f"no save {save} in {saves}"
    return save, None, ""


def main(game, argv, root, saves, work, store):
    a = parser(game).parse_args(argv)
    import route_add
    name, env_saves, err = start_save(a.save, saves)
    if err:
        print("route explore: " + err)
        return 2
    pilot, hops = hop_tokens(a.hops, a.wf)
    routes = Path(tempfile.mkdtemp(prefix="explore-routes-"))
    (routes / f"{game}.txt").write_text(f"{NAME} | {name} | {pilot} | {PLACEHOLDER} | -\n")
    env = dict(os.environ, BWPORT_ROUTES_DIR=str(routes))
    if env_saves:
        env["BWPORT_SAVES"] = env_saves
    p = subprocess.run([sys.executable, str(Path(root) / "tools/route.py"), game, NAME, "--map", "--full-map"] + (["--no-build"] if a.no_build else []),
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace", stdin=subprocess.DEVNULL, env=env)
    r = route_add.parse_output(p.stdout, game, NAME)
    if r["line"] is None:
        print("no verdict from route.py: " + route_add.cut(" | ".join(p.stdout.strip().splitlines()[-3:])))
        return 1
    return report(game, a.save, name, hops, r, work, a.full)


def report(game, save, name, hops, r, work, full=False):
    """print the hops and the table; the exit code is 0 when every hop was done"""
    import route_add
    import route_triage
    mapdir = Path(work) / f"{game}-{NAME}-map"
    mds, stop = dump_files(mapdir)
    texts = [f.read_text(errors="replace") for f in mds]
    if not texts and not stop:
        print(route_add.cut(re.sub(r" map=\S+", "", r["line"])))
        print("no map dump: the game did not reach the field")
        return 1
    done = max(len(texts) - 1, 0)
    prev = where(texts[0]) if texts else None
    print(f"start {save}: " + (f"zone {prev[0]} at {prev[1][0]},{prev[1][1]}" if prev else "?"))
    for i in range(min(done, len(hops))):
        cur = where(texts[i + 1])
        moved = f"zone {cur[0]} at {cur[1][0]},{cur[1][1]}" if cur else "?"
        if cur and prev and cur[0] != prev[0]:
            moved += f" (a new zone, from {prev[0]})"
        print(f"hop {i + 1} {hops[i]}: ok -> {moved}")
        prev = cur
    ok = r["verdict"] == "look" and done == len(hops)
    if not ok:
        tok = hops[done] if done < len(hops) else "(after the last hop)"
        st = where(stop.read_text(errors="replace")) if stop else prev
        print(f"hop {done + 1} {tok}: STOPPED ({r['verdict']}) at " + (f"zone {st[0]} {st[1][0]},{st[1][1]}" if st else "?"))
        leg = dict(name=NAME, start=name, pilot=" ".join(hops[done:done + 1]), end=route_add.PLACEHOLDER, save="-", flags=[])
        at = r["line"].split(": ", 1)[1].split(" ", 1)[-1] if ": " in r["line"] else ""
        lines = route_triage.triage(game, leg, r["verdict"], route_triage.load_logs(work, game, NAME, at))
        print("\n".join(lines) or route_add.cut(route_add.why(work, game, NAME)))
    last = stop.read_text(errors="replace") if stop else (texts[-1] if texts else "")
    if last:
        print("\n".join(table(game, last)))
    if full and last:
        at = where(last)
        try:
            import route_zonemap
            print("\n".join(route_zonemap.report(game, at[0])) if at else "--full: no zone in the dump")
        except (KeyError, FileNotFoundError, ImportError) as e:   # a Gen 5 game has no ROM-side zone map here
            print(f"--full: no whole-zone map for {game} ({type(e).__name__}: {e})")
    print(f"dumps: {mapdir}")
    return 0 if ok else 1
