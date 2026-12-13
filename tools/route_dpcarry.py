#!/usr/bin/env python3
"""Which of Platinum's legs carry to Diamond (tools/route_port.py, `route.py port pt dp`). No game runs here and no file made from a ROM is
kept: the two ROMs are read when asked (the map events, the script files, the land data) and every leg of tools/routes/pt.txt gets
  carry   every token points at the same thing in both games: copy the line, replay it
  check   the line may still pass, a replay decides: the map's script file differs, a tile's behaviour differs, a token the check cannot
          follow, or the way there is not certain
  refuse  a token points at something else or at nothing (another warp, person or trigger, a Platinum-only map, a tile that is a wall in
          Diamond), or the leg is the new game's own (Diamond's intro is its own)
and the reasons. Map ids 0-558 are the same maps in both games. A leg whose start save is made by a refused leg is `behind` it: its own
verdict stands, but it cannot run before a writer has redone that leg. The zone a leg starts in is the end zone of the leg that stored its
start save; a save no leg stored (the new game's room) is the end zone of the new-game leg. Frame totals are never compared.
"""
import re
import struct
from pathlib import Path

NONE32 = 0xFFFFFFFF
PT_ONLY = 559          # map ids from here are Platinum's own (Distortion World, the extra rooms)
TOKEN = re.compile(r"^G:(?:(warp|npc|trig|door|bg|item|zone):)?([\d,\-]+)")
# where a script asks which version is running (GetGameVersion; storypath section 5): Diamond and Pearl hold the same script files and the
# answer differs. (zone, kind, id) with id None = any token in that zone. Not a verdict: the line gets a "# VERSION:" comment.
VERSION_SPOTS = {(65, "bg", 2): "Eterna: the BG event at 327,525 asks the version", (220, None, None): "Spear Pillar: the scene around the legendary asks the version",
                 (418, "npc", 4): "the Sandgem person whose script asks the version (and the Sinnoh dex and the birthday)", (445, "npc", 1): "Cynthia's grandparents' house: the person asks the version"}


class RomMaps:
    """a game's maps read from its ROM: zone(z) -> {warps, npcs, triggers, bg, scrb}, tile(z, x, y) -> the land data word or None"""

    def __init__(self, game, root=None):
        import atlas
        import atlas_gen4 as A
        self.A = A
        root = Path(root) if root else Path(__file__).resolve().parent.parent
        g = A.GEN4[game]
        rom = (root / "orig" / f"baserom_{g['rom']}_us.nds").read_bytes()
        self.attr = g["attr"]
        self.zones = A.build4(rom, game, atlas.arc_path, lambda m, n, w: [])["zones"]
        self.scr = atlas.arc_path(rom, g["scripts"])
        self.land = atlas.arc_path(rom, g["land"])
        self.mats = {k: A.parse_matrix4(m) for k, m in enumerate(atlas.arc_path(rom, g["matrix"]))}
        self.cache = {}

    def zone(self, z):
        if not 0 <= z < len(self.zones):
            return None
        h = self.zones[z]
        return dict(warps=h["warps"], npcs=h["npcs"], triggers=h["triggers"], bg=h["bg"], scrb=self.scr[h["script"]])

    def tile(self, z, x, y):
        if not 0 <= z < len(self.zones) or x < 0 or y < 0:
            return None
        m = self.mats[self.zones[z]["matrix"]]
        cx, cy = x // 32, y // 32
        if cx >= m["w"] or cy >= m["h"] or m["chunks"][cy * m["w"] + cx] == NONE32:
            return None
        cid = m["chunks"][cy * m["w"] + cx]
        if cid not in self.cache:
            self.cache[cid] = self.A.chunk_attrs4(self.land[cid], self.attr) if cid < len(self.land) else None
        a = self.cache[cid]
        return None if a is None else a[(y % 32) * 32 + x % 32]


def _warp_set(zone):
    return {w["to"] for w in zone["warps"]}


def _same(a, b, key):
    return key(a) == key(b)


def classify_leg(leg, start, src, dst, notes=None):
    """(verdict, reasons, end zone or None) of one leg from the zone `start` (None: unknown). notes: a list that gets the version spots the leg passes"""
    z, hard, soft, tiles, seen = start, [], [], [], set()
    m = re.match(r"zone (\d+) ", leg["end"] + " ")
    ez = int(m.group(1)) if m else None
    unknown = False
    if leg["start"] == "NEWGAME":
        soft.append("the new game's keys are timed for Platinum's intro: replay decides")
    elif z is None:
        soft.append("start zone unknown")
    for t in leg["pilot"].split():
        g = TOKEN.match(t)
        if not g:
            continue
        kind, v = g.group(1), g.group(2)
        if z is not None and z >= PT_ONLY:
            hard.append(f"Platinum-only zone {z}")
            break
        if kind == "zone":
            a, _, b = v.partition("-")
            z = int(b) if b.isdigit() else None
            unknown = unknown or z is None
            soft.append(f"G:zone path {v} (the way is searched in D/P's maps)")
            continue
        if z is None:
            continue
        seen.add(z)
        a, b = src.zone(z), dst.zone(z)
        if notes is not None:
            for key in ((z, kind, int(v) if v.isdigit() else None), (z, None, None)):
                if key in VERSION_SPOTS and "VERSION: " + VERSION_SPOTS[key] not in notes:
                    notes.append("VERSION: " + VERSION_SPOTS[key])
        if b is None:
            hard.append(f"zone {z} is not in D/P")
            break
        if kind == "warp":
            n = int(v)
            if n >= PT_ONLY:
                hard.append(f"warp {z}->{n}: Platinum-only zone")
                break
            if n in _warp_set(a) and n not in _warp_set(b):
                hard.append(f"warp {z}->{n} is not in D/P")
            z = n
        elif kind == "door":
            i = int(v)
            if i < len(a["warps"]):
                w = lambda q: (q["warps"][i]["x"], q["warps"][i]["z"], q["warps"][i]["to"]) if i < len(q["warps"]) else None   # noqa: E731
                if w(a) != w(b):
                    hard.append(f"door {z}:{i} differs")
                z = a["warps"][i]["to"]
            else:
                unknown, z = True, None
        elif kind == "npc":
            u = int(v)
            f = lambda q: [(n["x"], n["z"], n["scr"], n["model"]) for n in q["npcs"] if n["uid"] == u]   # noqa: E731
            if f(a) != f(b):
                at = [n for n in b["npcs"] if a and any((n["x"], n["z"]) == (m["x"], m["z"]) for m in a["npcs"] if m["uid"] == u)]
                hard.append(f"person {z}:{u} differs" + (f" (D/P has uid {at[0]['uid']} on that tile: map it by what its script does)" if at else ""))
            elif a["scrb"] != b["scrb"]:
                soft.append(f"script file of zone {z} differs")
        elif kind == "trig":
            i = int(v)
            f = lambda q: [(t["x"], t["z"], t["scr"], t["work"], t["value"]) for t in q["triggers"]][i:i + 1]   # noqa: E731
            if f(a) != f(b):
                hard.append(f"trigger {z}:{i} differs")
            elif a["scrb"] != b["scrb"]:
                soft.append(f"script file of zone {z} differs")
        elif kind == "bg":
            i = int(v)
            f = lambda q: [(e["x"], e["z"], e["scr"], e["type"]) for e in q["bg"]][i:i + 1]   # noqa: E731
            if f(a) != f(b):
                soft.append(f"sign/bg {z}:{i} differs")
        elif kind is None and "," in v:
            x, y = (int(c) for c in v.split(","))
            pa, pb = src.tile(z, x, y), dst.tile(z, x, y)
            if pa is not None and not pa >> 15 and (pb is None or pb >> 15):
                tiles.append(("hard", f"tile {z}:{x},{y} is {'missing' if pb is None else 'a wall'} in D/P"))
            elif pa is not None and pb is not None and (pa & 0xFF) != (pb & 0xFF):
                tiles.append(("soft", f"tile {z}:{x},{y} behaviour differs"))
    if ez is not None:
        seen.add(ez)
    if notes is not None:   # the map's own people and triggers: a key run (no token) can meet one that Platinum has elsewhere or not at all
        for q in sorted(seen):
            a, b = src.zone(q), dst.zone(q)
            if a and b and q < PT_ONLY:
                for k, what in (("npcs", "people"), ("triggers", "triggers")):
                    if [(n["x"], n["z"]) for n in a[k]] != [(n["x"], n["z"]) for n in b[k]]:
                        notes.append(f"MAP: the {what} of zone {q} are not at the same tiles in D/P ({len(a[k])} in Platinum, {len(b[k])} in D/P): a key run may meet one")
    if ez is not None and z is not None and z != ez:
        unknown = True   # the zone this walk tracked is not where the leg ends: a script moved the player, the tiles may be another map's
    for kind, why in tiles:
        (soft if kind == "soft" or unknown else hard).append(why + (" (zone path uncertain)" if unknown and kind == "hard" else ""))
    if ez is not None and ez >= PT_ONLY:
        hard.append(f"ends in Platinum-only zone {ez}")
    verdict = "refuse" if hard else "check" if soft else "carry"
    return verdict, hard + soft, ez


def classify(legs, src, dst, have_dst=()):
    """the verdicts of Platinum's legs, in file order: [{name, verdict, why, start, end, behind}]. have_dst: names the D/P file already has"""
    zone_of, made_by, out = {}, {}, []
    newgame_end = None
    for leg in legs:
        s = leg["start"]
        if s == "NEWGAME":
            start = None
        elif s in zone_of:
            start = zone_of[s]
        else:
            start = newgame_end   # a save no leg stored: the new game's room
        notes = []
        verdict, why, ez = classify_leg(leg, start, src, dst, notes)
        if s == "NEWGAME":
            newgame_end = ez
        if leg["name"] in have_dst and s == "NEWGAME":
            verdict, why = "refuse", [f"the D/P file has its own {leg['name']} (the intro differs)"]
        behind = made_by.get(s) if s in made_by else None
        if leg["save"] != "-":
            zone_of[leg["save"]] = ez
            made_by[leg["save"]] = leg["name"] if verdict == "refuse" else behind
        out.append(dict(name=leg["name"], verdict=verdict, why=why, start=start, end=ez, behind=behind, version=notes))
    return out


def plan_lines(rows):
    """the list for a writer, story order, then the counts"""
    out = []
    for i, r in enumerate(rows, 1):
        z = f"{'?' if r['start'] is None else r['start']}->{'?' if r['end'] is None else r['end']}"
        tail = ("; ".join(r["why"]) if r["why"] else "") + (f"  [behind {r['behind']}]" if r["behind"] else "")
        out.append(f"{i:3} {r['name']:<22} {r['verdict']:<6} {z:<10} {tail}".rstrip())
    n = {v: sum(r["verdict"] == v for r in rows) for v in ("carry", "check", "refuse")}
    out.append(f"{len(rows)} legs: carry {n['carry']}, check {n['check']}, refuse {n['refuse']}; behind a refused leg: {sum(bool(r['behind']) for r in rows)}")
    return out
