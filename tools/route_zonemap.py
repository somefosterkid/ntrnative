#!/usr/bin/env python3
"""The WHOLE map of a Gen 4 zone from the user's ROM (HeartGold / SoulSilver / Platinum), not the 64 x 64 window around the player that the
pilot's dump shows (the game keeps only the chunks near the player loaded): every chunk of the zone's map matrix, with the field-move
objects and tiles marked, and the walkable regions with their doors. route.py GAME explore SAVE ... --full prints it for the zone the
run ended in; `python3 tools/route_zonemap.py GAME ZONE` prints it for any zone.

Legend: . walk  # blocked  ~ water  , grass  ^ v < > ledge (jumped that way)  F waterfall  W whirlpool  C rock climb wall  ' ' no chunk
D warp  T trigger  b BG event  N actor  B Strength boulder (sprite 84)  S Rock Smash rock (85)  c Cut tree (86)  i item ball.
A tile whose behaviour is none of those but is not plain floor (0x00 / 0x08) is shown as a letter and listed under the grid
(its behaviour id: MetatileBehavior_* in pokeheartgold's src/metatile_behavior.c). Heights are not read (BDHC): see the dump's heights."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import atlas  # noqa: E402
import atlas_gen4  # noqa: E402

# behaviour ids (pokeheartgold include/constants/metatile_behavior.h)
GRASS, WHIRL, FALL, ICE = {2, 3}, 0x11, 0x13, 0x20
SURF = {0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x19}   # sMetatileBehaviorFlags & 1 (SURFABLE)
JUMP = {0x38: ">", 0x39: "<", 0x3A: "^", 0x3B: "v"}
CLIMB = {0x4B, 0x4C}
PLAIN = {0x00, 0x08}
SPRITES = {84: "B", 85: "S", 86: "c"}
LETTERS = "aefghjklmopqrstuwxyz"   # not b c d i n v: the legend's own
STEP = {"^": (0, -1), "v": (0, 1), "<": (-1, 0), ">": (1, 0)}


def load(game, zone):
    """(grid rows of kind chars, {(x,z): behaviour}, the atlas zone) for the whole map matrix of the zone"""
    g = atlas_gen4.GEN4[game]
    rom = (atlas.ROOT / "orig" / ("baserom_%s_us.nds" % g["rom"])).read_bytes()
    data = atlas.load(game)
    zd = data["zones"][zone]
    mats, land = atlas.arc_path(rom, g["matrix"]), atlas.arc_path(rom, g["land"])
    m = atlas_gen4.parse_matrix4(mats[zd["matrix"]])
    w, h = m["w"], m["h"]
    kinds = [[" "] * (w * 32) for _ in range(h * 32)]
    beh = {}
    for i, cid in enumerate(m["chunks"]):
        attrs = atlas_gen4.chunk_attrs4(land[cid], g["attr"]) if cid != 0xFFFFFFFF and cid < len(land) else None
        if attrs is None:
            continue
        cx, cz = i % w * 32, i // w * 32
        for t, a in enumerate(attrs):
            b, coll = a & 0xFF, a >> 15
            k = (JUMP.get(b) or ("F" if b == FALL else "W" if b == WHIRL else "#" if coll else "~" if b in SURF else
                 "," if b in GRASS else "C" if b in CLIMB else "."))
            x, z = cx + t % 32, cz + t // 32
            kinds[z][x] = k
            beh[(x, z)] = b
    return kinds, beh, zd


def overlay(kinds, zd):
    rows = [list(r) for r in kinds]
    put = lambda x, z, c: rows[z].__setitem__(x, c) if 0 <= z < len(rows) and 0 <= x < len(rows[0]) else None   # noqa: E731
    for e in zd["bg"]:
        put(e["x"], e["z"], "b")
    for e in zd["triggers"]:
        for i in range(e["w"]):
            for j in range(e["h"]):
                put(e["x"] + i, e["z"] + j, "T")
    for e in zd["warps"]:
        put(e["x"], e["z"], "D")
    for e in zd["npcs"]:
        put(e["x"], e["z"], "i" if e.get("item") else SPRITES.get(e["model"], "N"))
    return ["".join(r) for r in rows]


def regions(kinds):
    """label each walkable tile with its region (4-neighbour walk, ledges excluded) and list the one-way ledge jumps between them"""
    h, w = len(kinds), len(kinds[0])
    walk = lambda x, z: 0 <= x < w and 0 <= z < h and kinds[z][x] in ".,"   # noqa: E731
    lab = {}
    n = 0
    for z in range(h):
        for x in range(w):
            if walk(x, z) and (x, z) not in lab:
                n += 1
                lab[(x, z)] = n
                todo = [(x, z)]
                while todo:
                    a, b = todo.pop()
                    for dx, dz in ((0, 1), (0, -1), (1, 0), (-1, 0)):
                        if walk(a + dx, b + dz) and (a + dx, b + dz) not in lab:
                            lab[(a + dx, b + dz)] = n
                            todo.append((a + dx, b + dz))
    jumps = set()
    for z in range(h):
        for x in range(w):
            if kinds[z][x] in STEP:
                dx, dz = STEP[kinds[z][x]]
                a, b = lab.get((x - dx, z - dz)), lab.get((x + dx, z + dz))
                if a and b and a != b:
                    jumps.add((a, b))
    return lab, jumps


def report(game, zone):
    kinds, beh, zd = load(game, zone)
    rows = overlay(kinds, zd)
    odd = {}
    for (x, z), b in beh.items():
        if b not in PLAIN and kinds[z][x] in ".":
            odd.setdefault(b, []).append((x, z))
    letters = {b: LETTERS[i] for i, b in enumerate(sorted(odd)) if i < len(LETTERS)}
    rows = [list(r) for r in rows]
    for b, pts in odd.items():
        for x, z in pts:
            if rows[z][x] == ".":
                rows[z][x] = letters.get(b, "?")
    w = len(rows[0]) if rows else 0
    out = [f"zone {zone} matrix {w // 32}x{len(rows) // 32} chunks ({w}x{len(rows)} tiles), whole map from the ROM"]
    out.append("     " + "".join(str(x // 10 % 10) if x % 10 == 0 else " " for x in range(w)))
    for z, r in enumerate(rows):
        out.append("%4d %s" % (z, "".join(r)))
    out.append("behaviours not plain: " + ", ".join(f"{letters.get(b, '?')}=0x{b:02x} x{len(p)} first {p[0][0]},{p[0][1]}" for b, p in sorted(odd.items())))
    lab, jumps = regions([list(r) for r in kinds])
    pos = {}
    for (x, z), n in lab.items():
        s = pos.setdefault(n, [x, z, x, z, 0])
        s[0], s[1], s[2], s[3], s[4] = min(s[0], x), min(s[1], z), max(s[2], x), max(s[3], z), s[4] + 1
    doors = {}
    for i, e in enumerate(zd["warps"]):
        near = [lab.get((e["x"] + dx, e["z"] + dz)) for dx, dz in ((0, 0), (0, 1), (0, -1), (1, 0), (-1, 0))]
        doors.setdefault(next((n for n in near if n), 0), []).append(f"D{i} {e['x']},{e['z']}->{e['to']}/{e['to_warp']}")
    out.append("walkable regions (4-neighbour, ledges and water excluded; size, x0,z0..x1,z1, doors D<n> x,z->zone/warp):")
    for n, (x0, z0, x1, z1, c) in sorted(pos.items(), key=lambda kv: -kv[1][4]):
        if c >= 3 or n in doors:
            out.append(f"  R{n}: {c} tiles {x0},{z0}..{x1},{z1}  " + "  ".join(doors.get(n, [])))
    if 0 in doors:
        out.append("  no region (door tile not beside floor): " + "  ".join(doors[0]))
    out.append("one-way ledge jumps R->R: " + ", ".join(f"R{a}->R{b}" for a, b in sorted(jumps)))
    objs = [e for e in zd["npcs"] if e["model"] in SPRITES]
    out.append("field-move objects: " + ", ".join(f"uid {e['uid']} {SPRITES[e['model']]} {e['x']},{e['z']} script {e['scr']}" for e in objs))
    return out


if __name__ == "__main__":
    print("\n".join(report(sys.argv[1], int(sys.argv[2]))))
