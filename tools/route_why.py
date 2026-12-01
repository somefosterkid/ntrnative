#!/usr/bin/env python3
"""route.py GAME why-stuck SAVE TOKENS [--no-build]   |   route.py GAME why-stuck --log RUN.log [--dump DUMP.txt]

Why a walk did not get through, in 5-8 lines so that a writer needs no source reading: plays TOKENS from SAVE (one run, the leg's own
copy of the save), then reads the run's log: the pilot's last refusal and the function + line in port/ that printed it, the tile the
player stood on and the four around it as the game sees them (behaviour byte and name, collision, the directions it does not let the
player leave by / enter from: Gen 4 prints them at a stuck / event line), the rule that follows, and what to try. Gen 5 and
older logs have no tile lines: then the dump's grid next to the player and route_triage's reading stand in. Tests: python3 tools/route_why_tests.py"""
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

import route_triage as T

NAME = "whyleg"
PLACEHOLDER = "zone 0 0,0"
SOURCES = ("port/src/route_test.c", "port/game/route_gen4.c", "port/src/route_map.c")
# a tile kind (the behaviour name Pr4_TileInfo prints) -> the rule the game applies to it, and what the writer can do
RULES = {
    "DeepMud": ("a step onto it starts a field task (FieldTask_StuckInDeepMud) that ends only after 5 direction changes; the pilot just waits (route_test.c G: walk: an event is on)",
                "press two different directions in turn on the tile until the task ends (pilot gap: ticket), or a route that avoids the mud"),
    "Ice": ("sliding ice: a step slides on until a wall; the planner plans the slides (route_slide.c)", "G:X,Z to a tile the slide can end on, or a step-by-step Ka: press"),
    "Waterfall": ("a waterfall wall: climbed only from the water in front, surfing", "F:surf first, then F:waterfall"),
    "Surfable": ("water: walked only surfing", "F:surf (the HM must be usable) or a bridge"),
    "BikeSlope": ("a bike slope: a walker slides back, only the bicycle's top speed climbs it", "Bk and the bicycle's fast gear (Platinum), else another way"),
    "Table": ("a table: a wall to the player, talked over", "G:npc / G:bg next to it"),
    "PC": ("a PC / machine tile: a wall, used by A facing it", "G:bg next to it"),
    "Sand": ("sand: walkable, slow", ""), "Snow": ("snow: walkable, no bicycle", ""), "DeepSnow": ("deep snow: walkable, slow", ""),
}
DIRS = {"U": "up", "D": "down", "L": "left", "R": "right"}


def norm(s):
    """a log or source line with every number / conversion as # (so a log line finds the fprintf that made it)"""
    s = re.sub(r"%[-0-9.*]*[a-zA-Z]+", "#", s)
    s = re.sub(r"-?\b(?:0x[0-9a-f]+|\d+)\b", "#", s)
    return re.sub(r"#(?:[,.:x]#)+", "#", s)


def locate(root, line):
    """'file:line in Function' of the fprintf in port/ that printed the log line (the pilot function that refused), or ''"""
    key = norm(line)
    key = key[:key.find("#")] if "#" in key[8:] else key
    key = key.strip()[:48]
    if len(key) < 12:
        return ""
    for k in (key, " ".join(key.split()[:3])):   # the whole text before the first number, else its first words ("pilot: no path:")
        for rel in SOURCES:
            p = Path(root) / rel
            if not p.exists():
                continue
            src = p.read_text(errors="replace").splitlines()
            for i, l in enumerate(src):
                if "\"" in l and not l.lstrip().startswith("//") and k in norm(l.replace('\\"', "")):
                    fn = next((m.group(1) for j in range(i, -1, -1) if (m := re.match(r"^(?:static )?[\w *]+?[ *](\w+)\(.*\) \{$", src[j]))), "?")
                    return f"{rel}:{i + 1} in {fn}()"
    return ""


def tiles(log):
    """{'here': (x, z, text), 'up': ...} from the LAST group of `pilot: tile NAME X,Z: ...` lines"""
    out = {}
    for m in re.finditer(r"^pilot: tile (here|up|down|left|right) (-?\d+),(-?\d+): (.*)$", log, re.M):
        if m.group(1) == "here":
            out = {}
        out[m.group(1)] = (int(m.group(2)), int(m.group(3)), m.group(4))
    return out


def tile_words(txt):
    """(behaviour name or '', collision, leave-blocked dirs, enter-blocked dirs) of a Pr4_TileInfo text"""
    m = re.match(r"behavior 0x[0-9a-f]+(?: ([A-Za-z0-9]+))?", txt)
    name = m.group(1) if m and m.group(1) not in (None, "collision", "no") else ""
    lv = re.search(r"no-leave-([UDLR]+)", txt)
    en = re.search(r"no-enter-([UDLR]+)", txt)
    return name or "", " collision" in txt, lv.group(1) if lv else "", en.group(1) if en else ""


def diagnose(root, game, log, dump=""):
    """the why-stuck lines for a run's log (and its end dump's text)"""
    lines = log.splitlines()
    key = [l for l in lines if re.match(r"pilot: (stuck|no path|event during|hang|timeout|save)", l)]
    out = []
    if not key:
        out.append("no pilot refusal in the log: the run did not stop on a walk; last pilot line: " +
                   T.cut(next((l for l in reversed(lines) if l.startswith("pilot:")), "(none)"), 150))
    else:
        last = key[-1]
        out.append(T.cut(last, 200))
        where = locate(root, last)
        if where:
            out.append(f"refused by: {where}")
    ts = tiles(log)
    if ts:
        for k in ("here", "up", "down", "left", "right"):
            if k in ts:
                x, z, txt = ts[k]
                out.append(f"  tile {k:<5} {x},{z}: {txt}")
        name, coll, lv, en = tile_words(ts["here"][2]) if "here" in ts else ("", False, "", "")
        rule = RULES.get(name) or RULES.get(re.sub(r"WithGrass$", "", name))
        if rule:
            out.append(f"rule: {name}: {rule[0]}")
            if rule[1]:
                out.append(f"try: {rule[1]}")
        else:
            blocked = []
            for k, (x, z, txt) in ts.items():
                if k == "here":
                    continue
                n2, c2, l2, e2 = tile_words(txt)
                d = {"up": "U", "down": "D", "left": "L", "right": "R"}[k]
                if c2:
                    blocked.append(f"{k} is a collision tile")
                if d in lv:
                    blocked.append(f"leaving {k} is blocked by this tile's behaviour")
                if e2 and d in e2:
                    blocked.append(f"entering {k} is blocked by that tile's behaviour")
                if n2 in RULES and n2 not in ("Sand", "Snow", "DeepSnow"):
                    blocked.append(f"{k} is {n2}: {RULES[n2][0]}")
            out.append("rule: " + ("; ".join(dict.fromkeys(blocked)) if blocked else "the tiles around are plain (a moving actor, a scene or a task holds the player, not the map)"))
    elif dump:
        d = T.parse_dump(dump)
        if d["player"]:
            px, pz = d["player"]
            row = lambda z: "".join(d["grid"].get((x, z), " ") for x in range(px - 3, px + 4))
            out.append(f"the grid at the player ({px},{pz}; @ is the player, # wall, N actor, ~ water):")
            out.extend("    " + row(z) for z in range(pz - 2, pz + 3))
    return out


def main(game, argv, root, saves, work, store):
    import argparse
    ap = argparse.ArgumentParser(prog=f"route.py {game} why-stuck", description=__doc__.split("\n\n")[0],
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("save", nargs="?")
    ap.add_argument("tokens", nargs="*", help="pilot tokens to play (one argument or several)")
    ap.add_argument("--log", help="read this run log instead of running")
    ap.add_argument("--dump", help="its map dump (with --log)")
    ap.add_argument("--no-build", action="store_true")
    a = ap.parse_args(argv)
    if a.log:
        print("\n".join(diagnose(root, game, Path(a.log).read_text(errors="replace"), Path(a.dump).read_text(errors="replace") if a.dump else "")))
        return 0
    if not a.save:
        ap.error("give SAVE TOKENS or --log")
    import route_add
    import route_explore
    name, env_saves, err = route_explore.start_save(a.save, saves)
    if err:
        print("route why-stuck: " + err)
        return 2
    toks = [t for x in a.tokens for t in x.split()]
    routes = Path(tempfile.mkdtemp(prefix="why-routes-"))
    (routes / f"{game}.txt").write_text(f"{NAME} | {name} | {' '.join(toks)} Md C | {PLACEHOLDER} | -\n")
    env = dict(os.environ, BWPORT_ROUTES_DIR=str(routes))
    if env_saves:
        env["BWPORT_SAVES"] = env_saves
    p = subprocess.run([sys.executable, str(Path(root) / "tools/route.py"), game, NAME, "--map"] + (["--no-build"] if a.no_build else []),
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace", stdin=subprocess.DEVNULL, env=env)
    r = route_add.parse_output(p.stdout, game, NAME)
    if r["line"] is None:
        print("no verdict from route.py: " + route_add.cut(" | ".join(p.stdout.strip().splitlines()[-3:])))
        return 1
    print(route_add.cut(re.sub(r" map=\S+", "", r["line"])))
    logs = T.load_logs(work, game, NAME, r["line"].split(": ", 1)[1].split(" ", 1)[-1])
    print("\n".join(diagnose(root, game, logs["log"] + "\n" + logs["game"], logs["dump"])))
    if r["verdict"] not in ("ok", "look"):
        print("\n".join(T.triage(game, dict(name=NAME, start=name, pilot=" ".join(toks), end=PLACEHOLDER, save="-", flags=[]), r["verdict"], logs)))
    return 0 if r["verdict"] in ("ok", "look") else 1
