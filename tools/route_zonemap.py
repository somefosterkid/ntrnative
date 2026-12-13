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
# Diamond / Pearl (dp, pe): the tile behaviour ids of the decomp tree's constants (the fork ships Platinum's header for
# them), checked against both ROMs by route_zonemap_tests.py: no land file holds an id the table leaves unnamed, and the
# tiles under warps carry the door / warp / stairs ids. Ids absent here are unused or unknown ones.
DP_BEHAVIOR = {
    0x00: "NONE", 0x02: "TALL_GRASS", 0x03: "VERY_TALL_GRASS", 0x08: "CAVE_FLOOR", 0x0B: "OLD_CHATEAU_FLOOR",
    0x0C: "MOUNTAIN_FLOOR", 0x10: "WATER_RIVER", 0x13: "WATERFALL", 0x15: "WATER_SEA", 0x16: "PUDDLE",
    0x17: "SHALLOW_WATER", 0x1D: "PUDDLE_NO_SPLASHING", 0x20: "ICE", 0x21: "SAND", 0x2C: "REFLECTIVE",
    0x2D: "FORBIDS_EXPLORATION_KIT", 0x30: "BLOCK_EASTWARD", 0x31: "BLOCK_WESTWARD", 0x32: "BLOCK_NORTHWARD",
    0x33: "BLOCK_SOUTHWARD", 0x34: "BLOCK_NORTH_AND_EAST", 0x35: "BLOCK_NORTH_AND_WEST", 0x36: "BLOCK_SOUTH_AND_EAST",
    0x37: "BLOCK_SOUTH_AND_WEST", 0x38: "JUMP_EAST", 0x39: "JUMP_WEST", 0x3A: "JUMP_NORTH", 0x3B: "JUMP_SOUTH",
    0x3C: "UNKNOWN_x3C", 0x3D: "UNKNOWN_x3D", 0x3E: "UNKNOWN_x3E", 0x3F: "UNKNOWN_x3F", 0x40: "SLIDE_EASTWARD",
    0x41: "SLIDE_WESTWARD", 0x42: "SLIDE_NORTHWARD", 0x43: "SLIDE_SOUTHWARD", 0x49: "BLOCK_NORTH_AND_SOUTH",
    0x4A: "BLOCK_EAST_AND_WEST", 0x4B: "ROCK_CLIMB_N_S", 0x4C: "ROCK_CLIMB_E_W", 0x56: "PASTORIA_GYM_H_GROUND",
    0x57: "PASTORIA_GYM_M_GROUND", 0x58: "PASTORIA_GYM_L_GROUND", 0x59: "DYNAMIC_HEIGHT_COLLISION",
    0x5A: "JUMP_NORTH_TWICE", 0x5B: "JUMP_SOUTH_TWICE", 0x5C: "JUMP_WEST_TWICE", 0x5D: "JUMP_EAST_TWICE",
    0x5E: "WARP_STAIRS_EAST", 0x5F: "WARP_STAIRS_WEST", 0x60: "UNKNOWN_x60", 0x62: "WARP_ENTRANCE_EAST",
    0x63: "WARP_ENTRANCE_WEST", 0x64: "WARP_ENTRANCE_NORTH", 0x65: "WARP_ENTRANCE_SOUTH", 0x67: "WARP_PANEL",
    0x69: "DOOR", 0x6A: "ESCALATOR_FLIP_FACE", 0x6B: "ESCALATOR", 0x6C: "WARP_EAST", 0x6D: "WARP_WEST",
    0x6E: "WARP_NORTH", 0x6F: "WARP_SOUTH", 0x70: "BRIDGE_START", 0x71: "BRIDGE", 0x72: "BRIDGE_OVER_CAVE",
    0x73: "BRIDGE_OVER_WATER", 0x74: "BRIDGE_OVER_SAND", 0x75: "BRIDGE_OVER_SNOW", 0x76: "BIKE_BRIDGE_N_S",
    0x77: "BIKE_BRIDGE_N_S_OVER_ENCS", 0x78: "BIKE_BRIDGE_N_S_OVER_WATER", 0x79: "BIKE_BRIDGE_N_S_OVER_SAND",
    0x7A: "BIKE_BRIDGE_E_W", 0x7B: "BIKE_BRIDGE_E_W_OVER_ENCS", 0x7C: "BIKE_BRIDGE_E_W_OVER_WATER",
    0x7D: "BIKE_BRIDGE_E_W_OVER_SAND", 0x80: "TABLE", 0x83: "PC", 0x85: "TOWN_MAP", 0x86: "TV", 0x88: "UNKNOWN_x88",
    0x8E: "UNKNOWN_x8E", 0x8F: "UNKNOWN_x8F", 0xA0: "BERRY_PATCH", 0xA1: "SNOW_DEEP", 0xA2: "SNOW_DEEPER",
    0xA3: "SNOW_DEEPEST", 0xA4: "MUD", 0xA5: "MUD_DEEP", 0xA6: "MUD_WITH_GRASS", 0xA7: "MUD_DEEP_WITH_GRASS",
    0xA8: "SNOW_SHALLOW", 0xA9: "SNOW_WITH_SHADOWS", 0xD7: "BIKE_RAMP_EASTWARD", 0xD8: "BIKE_RAMP_WESTWARD",
    0xD9: "BIKE_SLOPE_TOP", 0xDA: "BIKE_SLOPE_BOTTOM", 0xDB: "BIKE_PARKING", 0xE0: "SMALL_BOOKSHELF_1",
    0xE1: "BOOKSHELF_1", 0xE2: "BOOKSHELF_2", 0xE4: "TRASH_CAN", 0xE5: "MART_SHELF_1", 0xEA: "SMALL_BOOKSHELF_2",
    0xEB: "MART_SHELF_2", 0xEC: "MART_SHELF_3", 0xFF: "MAX",
}
# the rules of those games: grass, waterfall, ice, surfable water (no whirlpool tile), ledges, rock climb walls
DP_RULES = {"grass": {2, 3}, "whirl": None, "fall": 0x13, "ice": 0x20, "surf": {0x10, 0x15}, "jump": JUMP, "climb": CLIMB}
RULES = {"dp": DP_RULES, "pe": DP_RULES}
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
    r = RULES.get(game, {"grass": GRASS, "whirl": WHIRL, "fall": FALL, "ice": ICE, "surf": SURF, "jump": JUMP, "climb": CLIMB})
    for i, cid in enumerate(m["chunks"]):
        attrs = atlas_gen4.chunk_attrs4(land[cid], g["attr"]) if cid != 0xFFFFFFFF and cid < len(land) else None
        if attrs is None:
            continue
        cx, cz = i % w * 32, i // w * 32
        for t, a in enumerate(attrs):
            b, coll = a & 0xFF, a >> 15
            k = (r["jump"].get(b) or ("F" if b == r["fall"] else "W" if b == r["whirl"] else "#" if coll else
                 "~" if b in r["surf"] else "," if b in r["grass"] else "C" if b in r["climb"] else "."))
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


# ---- Platinum <-> Diamond / Pearl zones ----
DP_ZONES = 559   # zones 0-558 are the same maps in Platinum, Diamond and Pearl (the ROMs' mapname.bin agree); Platinum adds 559 and up


def hint(pt_zone):
    """the D/P zone of a Platinum zone: the same number, or None for a map only Platinum has"""
    return pt_zone if 0 <= pt_zone < DP_ZONES else None


def diff_games(a="dp", b="pe"):
    """the zones that differ between two ROMs of one Gen 4 pair: {zone: [what differs, ...]}: the parsed header and
    event fields, and the bytes of the zone's archive members ("matrix", "land" of a chunk, "events", "script" (scripts
    and init script members): the ROMs are compared member by member)"""
    da, db = atlas.load(a), atlas.load(b)
    ga, gb = atlas_gen4.GEN4[a], atlas_gen4.GEN4[b]
    roms = [(atlas.ROOT / "orig" / ("baserom_%s_us.nds" % g["rom"])).read_bytes() for g in (ga, gb)]
    arcs = {k: [atlas.arc_path(r, g[k]) for r, g in zip(roms, (ga, gb))] for k in ("matrix", "land", "events", "scripts")}

    def same(k, i):
        x, y = arcs[k][0], arcs[k][1]
        return i < len(x) and i < len(y) and x[i] == y[i]
    out = {}
    for za, zb in zip(da["zones"], db["zones"]):
        d = [k for k in ("matrix", "script", "init", "text", "enc", "entities", "name", "type", "chunks", "bg", "npcs", "warps",
                         "triggers") if za[k] != zb[k]]
        if not same("matrix", za["matrix"]):
            d.append("matrix bytes")
        if not same("events", za["entities"]):
            d.append("events bytes")
        if not (same("scripts", za["script"]) and same("scripts", za["init"])):
            d.append("script bytes")
        mat = atlas_gen4.parse_matrix4(arcs["matrix"][0][za["matrix"]])
        if any(not same("land", mat["chunks"][c[1] * mat["w"] + c[0]]) for c in za["chunks"]):
            d.append("land bytes")
        if d:
            out[za["zone"]] = d
    return out


if __name__ == "__main__":
    if sys.argv[1] == "hint":   # route_zonemap.py hint PT_ZONE | diff [A B]
        print(hint(int(sys.argv[2])))
    elif sys.argv[1] == "diff":
        d = diff_games(*sys.argv[2:4])
        print(len(d), "zones differ;", " ".join("%d:%s" % (z, "+".join(k)) for z, k in list(d.items())[:60]))
    else:
        print("\n".join(report(sys.argv[1], int(sys.argv[2]))))
