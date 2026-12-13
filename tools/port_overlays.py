#!/usr/bin/env python3
"""The PC build's overlay map (port/src/ovl.c reads it): a linker script that gathers each overlay's writable data
into ranges the runtime can reset, with the DS's overlay table.

On the DS an overlay is loaded into memory it shares with others, and each load (FS_LoadOverlay) brings its .data
back to the values the ROM has and zeroes its .bss. The PC build links every overlay into the one exe, so nothing
resets them by itself. The script puts the .data and the .bss (with -fcommon's COMMON symbols) of each overlay's
objects (the C files config/b_us/arm9/overlays/ovNNN/delinks.txt lists) into two output sections in overlay order,
.ovldata and .ovlbss, and writes a table, .ovltab, of each overlay's offsets into them and its DS layout (address,
image size, bss size) that port/src/ovl.c reads: it copies .ovldata at startup, and FS_LoadOverlay copies an
overlay's range back and zeroes its .bss range.

It is an INSERT script: the linker's default script stays, `-Wl,-T,<script>` adds to it (GNU ld, ELF and mingw's
PE). An object is matched by the end of its name, meson's mangled source path (`libgame.a(_root_..._src_ov021_
field.c.o)`), so the patterns don't depend on the checkout or the build dir. Const data stays where it was: on ELF
PIE a const table of pointers is .data.rel.ro (read-only once relocated), on PE it is .rdata.

    python3 tools/port_overlays.py --target linux -o build/port/linux/ovl.ld
    python3 tools/port_overlays.py --target win64 -o build/port/win64/ovl.ld
    python3 tools/port_overlays.py --list                 # overlay, DS address, image and bss size, files
    python3 tools/port_overlays.py --check                # the DS layout against extract/'s overlay table (the ROM's)
    python3 tools/port_overlays.py --check-map MAP        # a link map (-Wl,-Map=MAP): every overlay object's .data
                                                          # and .bss in .ovldata/.ovlbss, and no other object's
    python3 tools/port_overlays.py --plat [ROM] --list    # Platinum's: pret's main.lsf.in and the ROM's overlay table
    python3 tools/port_overlays.py --plat --sources       # the C Platinum links (main's, then the overlays')
    python3 tools/port_overlays.py --hgss [ROM] --list    # HeartGold's (pret's pokeheartgold main.lsf.in), the same way

port/meson.build passes the script to the link and -DBWPORT_OVL_SCRIPT to the C (without them ovl.c resets nothing).
"""
import argparse
import re
import struct
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ROM_TABLE = ROOT / "extract/b_us/arm9_overlays/overlays.yaml"
SECTION = re.compile(r"^\s+(\.\w+)\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)")
MAGIC = 0x564F5742  # "BWOV"
VERSION = 1

# The writable input sections of a C object, by object format. ELF: .data, and with -fPIC/-fPIE .data.rel and
# .data.rel.local (pointers); .data.rel.ro is const and stays. PE: .data, .data$<name> (COMDAT, -fdata-sections).
# -fdata-sections on ELF (.data.<name>) isn't covered: --check-map would list such an object's data as missed.
DATA = {"linux": ".data .data.rel .data.rel.local", "win64": ".data .data$*"}
BSS = {"linux": ".bss .bss.* COMMON", "win64": ".bss .bss$* COMMON"}
# The read-only section the table goes after
RODATA = {"linux": ".rodata", "win64": ".rdata"}
# An output section's address: PE wants each at a multiple of the section alignment (the default script's BLOCK)
HEAD = {"linux": " : ALIGN(64)", "win64": " BLOCK(__section_alignment__) :"}
# The table's section. Its LONGs alone make it writable (on ELF .rodata's segment with it) and on PE give it no
# content flags; port/src/ovl.c's const anchor, an input section .ovltab after them, makes it read-only data
TABHEAD = {"linux": " : ALIGN(16)", "win64": " BLOCK(__section_alignment__) :"}


def overlays(version="b_us", root=ROOT):
    """[(id, ds_ram, ds_image_size, ds_bss_size, [C file])] in id order, from the overlays' delinks.txt (another
    version's: config/<version>, which tools/version_config.py writes; another tree's: root, as pokebw2's checkout for
    Black 2 and White 2, docs/b2w2.md)."""
    out = []
    for d in sorted((Path(root) / "config" / version / "arm9/overlays").iterdir()):
        m = re.fullmatch(r"ov(\d+)", d.name)
        if not m or not (d / "delinks.txt").exists():
            continue
        head, files, cur = {}, [], None
        for line in (d / "delinks.txt").read_text().splitlines():
            if not line.strip():
                continue
            if not line[0].isspace():
                cur = line.strip().rstrip(":")
                files.append(cur)
                continue
            s = SECTION.match(line)
            if s and cur is None:
                head[s[1]] = (int(s[2], 16), int(s[3], 16))
        start = min(a for a, b in head.values())
        bss = head.get(".bss", (max(b for a, b in head.values()),) * 2)
        out.append((int(m[1]), start, bss[0] - start, bss[1] - bss[0], files))
    out.sort()
    ids = [o[0] for o in out]
    if ids != list(range(len(ids))):
        sys.exit("port_overlays.py: the overlay ids are not 0..n-1: " + str(ids))
    return out


# Platinum (docs/platinum.md): pret's pokeplatinum has no per-overlay config, only its linker spec platinum.us/main.lsf.in
# (makelcf's input: each overlay's objects and the module it follows); the DS layout is the player's ROM's overlay table.
# The port compiles the working copy (tools/pokeplat_gen.py), which has the spec too.
PLAT_ROOT = ROOT / "build/pokeplatinum"
PLAT_ROM = ROOT / "orig/baserom_plat_us.nds"
# pret's own libraries the spec links (lib/*/meson.build): their C. The SDK's, NitroSystem's, MSL's and the online ones are
# the port's (libntr, lib/nnsys, the stubs); libcrypto's RC4 assembly is online's
PLAT_LIBS = {"libspl.a": "lib/spl/src/*.c", "libgds.a": "lib/gds/src/*.c",
             "libcrypto_static.a": "lib/crypto/src/rc4_init.c", "libcrypto_ov97.a": "lib/crypto/src/[bsu]*.c"}


# HeartGold/SoulSilver (docs/hgss.md): our decompilation on pret's pokeheartgold, the same kind of spec at the top of
# the tree (tools/pokehg_gen.py's working copy); of pret's libraries only libspl is C the port compiles (lib/dsprot: stubs)
HG_ROOT = ROOT / "build/pokeheartgold"
HG_ROM = ROOT / "orig/baserom_hg_us.nds"
HG_LIBS = {"libspl.a": "lib/spl/src/*.c"}


def lsf(text, root, libs=PLAT_LIBS):
    """[[kind, name, after, [C file]]] of a makelcf spec's sections (Static, Autoload, Overlay) in order. An Object that
    isn't C has no row (trainer_ai_script.o: the AI script, assembled from src/battle/trainer_ai/script.s)."""
    out = []
    for line in text.splitlines():
        w = line.split()
        if len(w) < 2:
            continue
        if w[0] in ("Static", "Autoload", "Overlay"):
            out.append([w[0], w[1], None, []])
        elif w[0] == "After":
            out[-1][2] = w[1]
        elif w[0] == "Object" and w[1].endswith(".c"):
            out[-1][3].append(w[1])
        elif w[0] == "Library" and w[1] in libs:
            out[-1][3] += sorted(p.relative_to(root).as_posix() for p in Path(root).glob(libs[w[1]]))
    return out


def rom_table(f):
    """The ROM's ARM9 overlay table, [(id, DS address, image size, bss size)], and main's end (the module params' static
    bss end), from a ROM file opened for reading: numbers only."""
    def at(off, n):
        f.seek(off)
        return f.read(n)
    arm9, _, _, arm9_size = struct.unpack("<4I", at(0x20, 16))
    ovt, ovt_size = struct.unpack("<2I", at(0x50, 8))
    image = at(arm9, arm9_size)
    params = image.find(struct.pack("<II", 0xDEC00621, 0x2106C0DE)) - 0x1C
    if params < 0:
        sys.exit("port_overlays.py: no module params in the ROM's ARM9")
    main_end = struct.unpack_from("<I", image, params + 0x10)[0]
    t = at(ovt, ovt_size)
    return [struct.unpack_from("<4I", t, e) for e in range(0, ovt_size, 32)], main_end


# Diamond/Pearl (docs/dp.md): the fork's arm9/arm9.lsf names its objects without paths ("Object bag.o"), so each one is
# looked up by name among the C the tree has: pret's arm9/src, an overlay's own C, or a plat/split piece (a piece of a
# Platinum or HeartGold file the fork split to match). An assembly object has no row. The SDK, NitroSystem and MSL
# (arm9/lib) are libntr's, not compiled. One spec serves both ROMs: each is checked against it.
DP_ROOT = ROOT / "build/pokediamond"
DP_ROMS = {"d": ROOT / "orig/baserom_d_us.nds", "p": ROOT / "orig/baserom_p_us.nds"}
DP_CLASSES = ("arm9/lib", "arm9/src", "arm9/overlays", "plat/split", "plat/src")


def dp_index(root):
    """{object stem: [relative C/asm path]} of the arm9 tree and the plat pieces (arm7 has the same names: left out)."""
    idx = {}
    for top in ("arm9", "plat"):
        for p in sorted((Path(root) / top).rglob("*")):
            if p.suffix in (".c", ".s", ".cpp") and p.is_file():
                rel = p.relative_to(root).as_posix()
                idx.setdefault(p.stem, []).append(rel)
                if rel.startswith("plat/src/"):   # an object named by its path: plat_underground_player_status.o
                    idx.setdefault("plat_" + rel[9:-len(p.suffix)].replace("/", "_"), []).append(rel)
    return idx


def dp_class(path):
    """Where a resolved path lives: one of DP_CLASSES (or 'asm' for a .s)."""
    if not path.endswith((".c", ".cpp")):
        return "asm"
    for c in DP_CLASSES:
        if path.startswith(c + "/"):
            return c
    return "other"


def dp_lsf(text, root, idx=None, stats=None):
    """lsf()'s rows for arm9.lsf: [[kind, name, after, [C file]]]. stats (a Counter) gets the class of each object
    ('arm9/src', 'arm9/overlays', 'plat/split', 'arm9/lib', 'asm') and 'missing: NAME'/'ambiguous: NAME' for an object
    with no source or several C files (the first is taken: a .c wins over a .s of the same name)."""
    idx = idx if idx is not None else dp_index(root)
    out = []
    for line in text.splitlines():
        w = line.split()
        if len(w) < 2:
            continue
        if w[0] in ("Static", "Autoload", "Overlay"):
            out.append([w[0], w[1], None, []])
        elif w[0] == "After":
            out[-1][2] = w[1]
        elif w[0] == "Object" and w[1].endswith(".o"):
            if out[-1][0] == "Autoload":   # (SDK: libntr's)
                continue
            c = idx.get(w[1][:-2], [])
            cs = [p for p in c if p.endswith((".c", ".cpp"))]
            if not c:
                if stats is not None:
                    stats["missing: " + w[1]] += 1
                continue
            if len(cs) > 1 and stats is not None:
                stats["ambiguous: " + w[1]] += 1
            p = (cs or c)[0]
            k = dp_class(p)
            if stats is not None:
                stats[k] += 1
            if k in ("arm9/src", "arm9/overlays", "plat/split", "plat/src") and p not in out[-1][3]:
                out[-1][3].append(p)
    return out


def dp_overlays(version, rom_path=None, root=DP_ROOT, stats=None, no_rom=False):
    """plat_overlays() for D/P: rows of one game (version 'd' or 'p', its ROM) from the shared arm9.lsf. no_rom: the DS layout is zeros
    (a build with no ROM in orig/, as HeartGold's: port/src/ovl.c reads the layout from the player's ROM at start)."""
    secs = dp_lsf((Path(root) / "arm9/arm9.lsf").read_text(), root, stats=stats)
    return plat_overlays(None if no_rom else (rom_path or DP_ROMS[version]), root, secs=secs, main_name="arm9")


def plat_overlays(rom_path=PLAT_ROM, root=PLAT_ROOT, spec="platinum.us/main.lsf.in", libs=PLAT_LIBS, secs=None,
                  main_name="main"):
    """overlays()' rows for Platinum (HGSS: its spec and libraries), and main's C files: the files by pret's spec, the
    layout by the ROM's overlay table, each checked against the other: as many overlays, ids 0..n-1, each where its spec's
    After puts it (the end of the overlay it follows, image and bss; main's static bss end). With no ROM (rom_path None:
    HGSS before its ROM is in orig/) the DS layout is zeros: the build links, and a run needs the ROM anyway."""
    secs = secs or lsf((Path(root) / spec).read_text(), root, libs)
    ovs = [s for s in secs if s[0] == "Overlay"]
    if rom_path is None:
        return [(i, 0, 0, 0, s[3]) for i, s in enumerate(ovs)], [f for s in secs if s[0] == "Static" for f in s[3]]
    with open(rom_path, "rb") as f:
        table, main_end = rom_table(f)
    if len(table) != len(ovs) or [t[0] for t in table] != list(range(len(table))):
        sys.exit(f"port_overlays.py: main.lsf.in has {len(ovs)} overlays, the ROM's table {len(table)} (ids "
                 f"{[t[0] for t in table][:8]}...)")
    ends = {s[1]: t[1] + t[2] + t[3] for s, t in zip(ovs, table)}
    ends[main_name] = main_end
    bad = [f"ov{t[0]:03d} {s[1]} at {t[1]:#x}, after {s[2]} ({ends[s[2]]:#x})"
           for s, t in zip(ovs, table) if s[2] in ends and t[1] != ends[s[2]]]   # (After ITCM: dummy4, empty)
    if bad:
        sys.exit("port_overlays.py: main.lsf.in and the ROM's overlay table disagree:\n  " + "\n  ".join(bad))
    main = [f for s in secs if s[0] == "Static" for f in s[3]]
    return [(t[0], t[1], t[2], t[3], s[3]) for s, t in zip(ovs, table)], main


def mangled(c_file):
    """The C file's object name as meson writes it: the source path with '/' made '_', then '.o' (or '.obj')."""
    return c_file.replace("/", "_") + ".o"


def pattern(c_file):
    """The ld file-name pattern of the C file's object, absolute or relative path (a '/' or '_' before it)."""
    return "*[/_]" + mangled(c_file) + "*"


# Black 2's and White 2's objects (port/meson.build, port/machine/gnu_*_section.h) put their writable data in sections of their own:
# the overlay files' in .<tag>ovldata and .<tag>ovlbss (inside .ovldata and .ovlbss, after Black's range: the DS table covers only
# Black's, theirs is built at start-up from the game's own markers), the rest in .<tag>machdata and .<tag>machbss (the machine's
# range). (NOBITS for the bss ones, from the pragma.)
GAME_TAGS = ["b2", "w2", "pl", "hg", "dp"]   # (pl: Platinum, hg: HeartGold, dp: Diamond)
OVL_GAME_SECTIONS = {"data": [(f".{t}ovldata",) for t in GAME_TAGS], "bss": [(f".{t}ovlbss",) for t in GAME_TAGS]}
MACH_GAME_SECTIONS = {"data": [f".{t}machdata" for t in GAME_TAGS], "bss": [f".{t}machbss" for t in GAME_TAGS]}


def script(target, ovs):
    data, bss = DATA[target], BSS[target]
    n = len(ovs)
    w = [f"/* Generated by tools/port_overlays.py --target {target}: each overlay's .data and .bss, for port/src/ovl.c."
         " Don't edit. */", ""]
    w += ["SECTIONS", "{", f"  .ovldata{HEAD[target]}", "  {", "    __bwovl_data = .;"]
    for oid, *_, files in ovs:
        w.append(f"    __bwovl_d{oid:03d} = .;")
        w += [f"    {pattern(f)}({data})" for f in files]
        w.append("    . = ALIGN(16);")
    w += [f"    __bwovl_d{n:03d} = .;"]
    w += [f"    *({data_t[0]})" for data_t in OVL_GAME_SECTIONS["data"]] + ["    . = ALIGN(16);"]   # (Black 2 and White 2: their own tables, port/src/ovl.c)
    w += ["    __bwovl_data_end = .;", "  }", "}", "INSERT AFTER .data;", ""]
    w += ["SECTIONS", "{", f"  .ovlbss{HEAD[target]}", "  {", "    __bwovl_bss = .;"]
    for oid, *_, files in ovs:
        w.append(f"    __bwovl_b{oid:03d} = .;")
        w += [f"    {pattern(f)}({bss})" for f in files]
        w.append("    . = ALIGN(16);")
    w += [f"    __bwovl_b{n:03d} = .;"]
    w += [f"    *({bss_t[0]})" for bss_t in OVL_GAME_SECTIONS["bss"]] + ["    . = ALIGN(16);"]
    w += ["    __bwovl_bss_end = .;", "  }", "}", "INSERT AFTER .bss;", ""]
    w += machine_script(target)
    w += romdata_script(target)
    # The table: offsets (differences of two symbols of one section: no relocation, so PIE and ASLR are fine)
    w += ["SECTIONS", "{", f"  .ovltab{TABHEAD[target]}", "  {", "    __bwovl_tab = .;",
          f"    LONG({MAGIC:#x}) LONG({VERSION}) LONG({n}) LONG(__bwovl_d{n:03d} - __bwovl_data)"
          f" LONG(__bwovl_b{n:03d} - __bwovl_bss) LONG(0) LONG(0) LONG(0)"]
    for oid, ram, size, bss_size, files in ovs:
        a, b = f"{oid:03d}", f"{oid + 1:03d}"
        w.append(f"    LONG({oid}) LONG({ram:#010x}) LONG({size:#x}) LONG({bss_size:#x})"
                 f" LONG(__bwovl_d{a} - __bwovl_data) LONG(__bwovl_d{b} - __bwovl_d{a})"
                 f" LONG(__bwovl_b{a} - __bwovl_bss) LONG(__bwovl_b{b} - __bwovl_b{a})")
    w += ["    KEEP(*(.ovltab))", "  }", "}", f"INSERT AFTER {RODATA[target]};", ""]
    return "\n".join(w)


# The machine (port/src/machine.c, docs/launcher.md section 1): the objects whose writable data the in-process restart
# puts back, matched by the archive they come from (the meson build's static libraries, by path as the link gets them):
# the game's C (libgame.a, libentry.a: port/src's host files are in libporthost.a, outside), lib/nnsys (libnnsys.a), libntr's
# SDK libraries but not libsim (the host), but for sim_vars.c (the DS's memory and registers). Apple's linker has no
# scripts: there the C is compiled into sections of its own (port/machine/macos_machine_section.h).
MACH_ARCHIVES = ["*libgame.a:*", "*libentry.a:*", "*libgame_w.a:*", "*libentry_w.a:*",   # (_w: White, port/meson.build)
                 "*libnnsys.a:*"]   # our NitroSystem (port/meson.build's nnsys option; nnsys_port is the host's)
MACH_SIM = "*libsim.a:*sim_vars.c.o"
MACH_LIBS = ["*subprojects/libntr/libraries/*.a:*"]


def machine_script(target):
    """.machdata and .machbss, after the overlays' (so an overlay object stays the overlay's), with the symbols
    machine.c reads. GNU ld (ELF, PE) and lld take it as it is."""
    out = []
    for sec, names, sym in ((".machdata", DATA[target].split(), "data"), (".machbss", BSS[target].split(), "bss")):
        w = ["SECTIONS", "{", f"  {sec}{HEAD[target]}", "  {", f"    __bwmach_{sym}0 = .;"]
        for pat in MACH_ARCHIVES + [MACH_SIM]:
            w.append(f"    {pat}({' '.join(names)})")
        w += [f"    *({n})" for n in MACH_GAME_SECTIONS[sym]]
        for pat in MACH_LIBS:
            w.append(f"    {pat}({' '.join('EXCLUDE_FILE(*libsim.a:*) ' + n for n in names)})")
        w += ["    . = ALIGN(16);", f"    __bwmach_{sym}1 = .;", "  }", "}",
              f"INSERT AFTER {'.ovldata' if sym == 'data' else '.ovlbss'};", ""]
        out += w
    return out


# The game's read-only data by group (tools/port_romfill.py fills it from the player's ROM after the link, and its
# GAMES table names the groups): each group's .rodata (ELF; PE: .rdata) in an output section of its own, so the linker
# merges strings and constants only within a group and no host code shares their bytes. .bwrom_s: what every game of
# the binary runs (the game files Black's archive holds for both, the SDK's libraries but libsim, port/acore's ARM7
# tables); .bwrom_<group>: that game's C (port/src's and port/game's files in its archives are the host's, left out).
# Only plain .rodata of the SDK's libraries (no merged strings: libntr's host side may share them before a game runs).
RODATA_IN = {"linux": [".rodata", ".rodata.*"], "win64": [".rdata", ".rdata$*"]}
HOST_FILES = "*[/_]port_src_* *[/_]port_game_*"


def romdata_script(target):
    import port_romfill
    ro = RODATA_IN[target]
    plain = ro[0]

    def game(archive):
        if archive.endswith(".o"):   # Black 2 / White 2: one object (b2.o), no archive members, no host files in it
            return f"    *{archive}(" + " ".join(ro) + ")"
        return f"    *{archive}:*(" + " ".join(f"EXCLUDE_FILE({HOST_FILES}) {n}" for n in ro) + ")"

    w = ["SECTIONS", "{", f"  .bwrom_s{HEAD[target]}", "  {"]
    w += [f"    *{port_romfill.SHARED_FROM}:{pattern(f)}({' '.join(ro)})" for f in port_romfill.SHARED_FILES]
    for a in port_romfill.SDK_ARCHIVES:
        if a == "libacore.a":
            w.append(f"    *{a}:*({' '.join(ro)})")
        else:
            w.append(f"    *{a}:*(EXCLUDE_FILE(*libsim.a:*) {plain})")
    w.append("  }")
    for grp, (code, archives) in port_romfill.GAMES.items():
        w += [f"  .bwrom_{grp}{HEAD[target]}", "  {"] + [game(a) for a in archives] + ["  }"]
    w += ["}", f"INSERT AFTER {RODATA[target]};", ""]
    return w

def macho_layout(ovs, sources, root=ROOT):
    """ld64 has no linker scripts: the Mach-O build (port/meson.build, is_mac) compiles the overlay files into one
    archive, force-loaded, whose members sit in overlay order, each overlay's preceded by a marker object
    (ovlmarkNNN.c, see macho_files) whose data and bss atoms start the overlay's range in __DATA,__ovldata and
    __DATA,__ovlbss (the files are compiled with port/machine/macos_ovl_section.h). ld64 lays atoms out in the order
    of the objects loaded, so the ranges are contiguous. Lines: 'mark N' or a source path (absolute, as given)."""
    have = {}
    for s in sources:
        rel = Path(s).resolve() if Path(s).is_absolute() else Path(s)
        if rel.is_absolute():
            rel = rel.relative_to(Path(root).resolve() if rel.is_relative_to(Path(root).resolve()) else ROOT)
        # tools/port_sources.py's stand-ins keep their game file's place
        have[rel.as_posix().removeprefix("port/extern/").removeprefix("port/extern_b2w2/")] = s
    out = []
    for oid, *_, files in ovs:
        out.append(f"mark {oid}")
        out += [have[f] for f in files if f in have]
    out.append(f"mark {len(ovs)}")
    return out


def plat_id_symbols(root, outdir):
    """port_ovids.h: PORT_OVID_<name> for each of Platinum's overlays, the overlay's id as a constant. pret's
    FS_OVERLAY_ID(name) is `(u32)&SDK_OVERLAY_name_ID` (the DS linker script gives that symbol the id as its address);
    libntr's SDK_PORT makes it (0), which sent every Overlay_LoadByID to overlay 0 (no overlay was reset or started: a
    Poketch app's NitroStaticInit never ran). The port's FS_OVERLAY_ID (port/include_plat/port_plat.h) pastes the name
    onto PORT_OVID_ instead: a constant, which a static table's initializer needs (clang refuses (u32)&sym there)."""
    names = [s[1] for s in lsf((Path(root) / "platinum.us/main.lsf.in").read_text(), root) if s[0] == "Overlay"]
    w = ["/* Generated by tools/port_overlays.py. Don't edit. */"]
    w += [f"#define PORT_OVID_{n} {i}" for i, n in enumerate(names)]
    out = Path(outdir) / "port_ovids.h"
    text = "\n".join(w) + "\n"
    if not out.exists() or out.read_text() != text:
        out.write_text(text)


def macho_files(ovs, outdir, gnu_tag=None):
    """ovlmarkNNN.c (NNN = 0..n: the last is the end) and ovltab.c: the DS layout and the marker addresses, which
    port/src/ovl.c turns into its table at startup (BWPORT_OVL_MACHO)."""
    outdir = Path(outdir)
    outdir.mkdir(parents=True, exist_ok=True)
    n = len(ovs)
    head = "/* Generated by tools/port_overlays.py. Don't edit. */\n"

    def put(name, text):
        f = outdir / name
        if not f.exists() or f.read_text() != text:
            f.write_text(text)

    # PE: only the MS pragmas, as the overlay files get them (port/machine/gnu_ovl_section.h). With `#pragma clang section`
    # too, clang 21 (COFF) put the bss marker in the data section (clang 18 took bss_seg): every overlay's bss range then
    # covered its data, and each load zeroed it (check_markers). (A section attribute instead: clang 21 calls it a conflict
    # with the bss_seg the overlay archive's -include sets.)
    if gnu_tag:
        pragma = (f'#ifdef _WIN32\n#pragma data_seg(".{gnu_tag}ovldata")\n#pragma bss_seg(".{gnu_tag}ovlbss")\n#else\n'
                  f'#pragma clang section bss=".{gnu_tag}ovlbss" data=".{gnu_tag}ovldata"\n#endif\n')
    else:
        pragma = '#pragma clang section bss="__DATA,__ovlbss" data="__DATA,__ovldata"\n'
    for i in range(n + 1):
        put(f"ovlmark{i:03d}.c", head + pragma +
            f"__attribute__((aligned(16), used)) unsigned char bwovl_d{i:03d}[16] = {{1}};\n"
            f"__attribute__((aligned(16), used)) unsigned char bwovl_b{i:03d}[16];\n")
    # The count and the DS layout are the host's, read before the ROM fill (port/src/ovl.c's PortOvl_SetGame builds a game's
    # table at start-up): in a section of their own (.bwhro, Apple __DATA,__bwhro: tools/port_romfill.py fills data and rodata only, by the sections it
    # knows), not in .rodata, where their bytes match the ROM's (a count of 0 left Black 2 with no overlay resets)
    w = [head, "#ifdef __APPLE__", '#define BWHRO __attribute__((section("__DATA,__bwhro")))', "#else", '#define BWHRO __attribute__((section(".bwhro")))', "#endif",
         "extern unsigned char"]
    w.append(",\n".join(f"    bwovl_d{i:03d}[], bwovl_b{i:03d}[]" for i in range(n + 1)) + ";")
    w.append(f"BWHRO const unsigned bwovl_count = {n};")
    w.append("// id, DS address, DS image size, DS bss size")
    w.append(f"BWHRO const unsigned bwovl_ds[{n}][4] = {{")
    w += [f"    {{{oid}, {ram:#010x}, {size:#x}, {b:#x}}}," for oid, ram, size, b, _ in ovs]
    w += ["};", f"unsigned char *const bwovl_dptr[{n + 1}] = {{"]
    w += [f"    bwovl_d{i:03d}," for i in range(n + 1)]
    w += ["};", f"unsigned char *const bwovl_bptr[{n + 1}] = {{"]
    w += [f"    bwovl_b{i:03d}," for i in range(n + 1)]
    w += ["};", ""]
    put("ovltab.c", "\n".join(w))


def dp_check(root):
    """Both ROMs against arm9.lsf (each must exist); the number of ROMs that disagree."""
    bad = 0
    for g, rom in DP_ROMS.items():
        if not rom.exists():
            print(f"{rom.name}: missing")
            bad += 1
            continue
        try:
            ovs, _ = dp_overlays(g, root=root)
            print(f"{g}: {len(ovs)} overlays agree with {rom.name}")
        except SystemExit as e:
            print(f"{g}: {e}")
            bad += 1
    return bad


def check(ovs):
    """The DS layout from the config against the ROM's own overlay table (extract/, git-ignored)."""
    if not ROM_TABLE.exists():
        sys.exit(f"{ROM_TABLE.relative_to(ROOT)} is missing (extract the base ROM)")
    rom = {}
    cur = None
    for line in ROM_TABLE.read_text().splitlines():
        m = re.match(r"\s*-\s*id:\s*(\d+)", line)
        if m:
            cur = rom.setdefault(int(m[1]), {})
            continue
        m = re.match(r"\s+(\w+):\s*(\S+)", line)
        if m and cur is not None:
            cur[m[1]] = m[2]
    bad = 0
    for oid, ram, size, bss_size, files in ovs:
        r = rom.get(oid)
        got = (ram, size, bss_size)
        want = r and (int(r["base_address"]), int(r["code_size"]), int(r["bss_size"]))
        if got != want:
            bad += 1
            print(f"ov{oid:03d}: config {got}, ROM {want}")
    print(f"{len(ovs)} overlays, {bad} differ from the ROM's table")
    return bad


def check_map(ovs, path):
    """Where a link map put each object's writable input sections: an overlay object's in .ovldata/.ovlbss, nobody
    else's. Returns the number misplaced."""
    owner = {mangled(f): oid for oid, *_, files in ovs for f in files}
    is_writable = re.compile(r"^(\.data(\.rel(\.local)?)?|\.data\$.*|\.bss(\..*|\$.*)?|COMMON)$")
    out_sec, pending = None, None
    placed = Counter()  # (overlay or None, output section, input kind) -> bytes
    bad = []
    text = Path(path).read_text(errors="replace")
    for line in text[text.find("Linker script and memory map"):].splitlines():
        m = re.match(r"^(\.\S+)\s", line)
        if m:
            out_sec = m[1]
            continue
        m = re.match(r"^ (\.\S+|COMMON)\s*$", line)  # a long input section name: its numbers on the next line
        if m:
            pending = m[1]
            continue
        m = re.match(r"^ (?:(\.\S+|COMMON)\s+)?\s*0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+)$", line)
        name, pending = (m[1] or pending, None) if m else (None, None)
        if not m or not name or not is_writable.match(name) or int(m[3], 16) == 0:
            continue
        obj = m[4].rstrip(")").split("(")[-1].rsplit("/", 1)[-1]
        oid = next((o for key, o in owner.items() if obj == key or obj.endswith("_" + key)
                    or obj == key + "bj" or obj.endswith("_" + key + "bj")), None)
        size = int(m[3], 16)
        placed[(oid is not None, out_sec)] += size
        if (oid is not None) != (out_sec in (".ovldata", ".ovlbss")):
            bad.append((obj, oid, name, out_sec, size))
    for (ovl, sec), size in sorted(placed.items(), key=str):
        print(f"{'overlay' if ovl else 'other  '} objects' {sec:9} {size:10d} bytes")
    for b in bad[:30]:
        print("misplaced:", *b)
    print(f"{len(bad)} misplaced")
    return len(bad)


MARKER = re.compile(r"^(?:\w+_)?bwovl_([db])(\d{3})$")   # (PE: port_relink.py tags it, hg_bwovl_d060)


def check_markers(nm_sysv, tag):
    """A relinked game module's overlay markers (macho_files' ovlmarkNNN.c), from `nm -f sysv` of it (GNU or LLVM, ELF or
    COFF): each data marker in .<tag>ovldata and each bss marker in .<tag>ovlbss, numbered 0..n, in overlay order.
    port/src/ovl.c's ranges are the gaps between them: a marker in the wrong section or order makes a load reset or zero
    the wrong bytes (a call through a zeroed table). Returns the problems, empty when there are none."""
    found = {"d": {}, "b": {}}
    for line in nm_sysv.splitlines():
        f = [x.strip() for x in line.split("|")]
        m = MARKER.match(f[0]) if len(f) >= 7 else None
        if m:
            found[m[1]][int(m[2])] = (int(f[1] or "0", 16), f[6])
    bad = []
    for k, want in (("d", f".{tag}ovldata"), ("b", f".{tag}ovlbss")):
        got = found[k]
        if not got:
            bad.append(f"no bwovl_{k}NNN markers")
            continue
        ids = sorted(got)
        if ids != list(range(len(ids))):
            bad.append(f"the bwovl_{k} markers are not numbered 0..{len(ids) - 1}")
        wrong = [i for i in ids if got[i][1] != want]
        if wrong:
            bad.append(f"{len(wrong)} of {len(ids)} bwovl_{k}NNN markers are not in {want}"
                       f" (bwovl_{k}{wrong[0]:03d} is in {got[wrong[0]][1]})")
        elif any(got[b][0] <= got[a][0] for a, b in zip(ids, ids[1:])):
            bad.append(f"the bwovl_{k} markers are not in overlay order in {want}")
    if len(found["d"]) != len(found["b"]):
        bad.append(f"{len(found['d'])} data markers but {len(found['b'])} bss markers")
    return bad


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--target", choices=sorted(DATA), default="linux")   # (android: the linux script, for lld)   # (android: the linux script, for lld)
    ap.add_argument("-o", "--output", help="the script (default: stdout)")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--check-map", metavar="MAP")
    ap.add_argument("--macho-layout", nargs="+", metavar="SRC", help="ld64: print the overlay archive's member order (@FILE: the"
                    " sources one a line, as port/meson.build passes them)")
    ap.add_argument("--macho-files", metavar="DIR", help="ld64: write ovlmarkNNN.c and ovltab.c into DIR")
    ap.add_argument("--gnu-tag", help="with --macho-files: GNU ld/lld/PE: the markers go in .<TAG>ovldata / .<TAG>ovlbss (b2, w2)")
    ap.add_argument("--version", default="b_us", help="with --macho-layout/--macho-files: the game (w_us: White's layout)")
    ap.add_argument("--root", help="with --version: the tree whose config/ and sources these are (pokebw2's); with --plat:"
                    " pret's (default build/pokeplatinum)")
    ap.add_argument("--plat", nargs="?", const=PLAT_ROM, metavar="ROM", help="Platinum's overlays (main.lsf.in, the ROM's table)")
    ap.add_argument("--hgss", nargs="?", const=HG_ROM, metavar="ROM", help="HeartGold's overlays (its main.lsf.in, the ROM's"
                    " table; no ROM file: a DS layout of zeros)")
    ap.add_argument("--dp", nargs="?", const="d", metavar="GAME", help="Diamond's (d, default) or Pearl's (p) overlays: the"
                    " fork's arm9.lsf, the game's ROM table (--check: both ROMs against the one spec)")
    ap.add_argument("--sources", action="store_true", help="with --plat/--hgss/--dp: main's C files, then the overlays', absolute")
    a = ap.parse_args()
    if a.dp:
        a.root = a.root or DP_ROOT
        if a.check and a.dp == "all":
            sys.exit(1 if dp_check(a.root) else 0)
        stats = Counter()
        ovs, main_files = dp_overlays(a.dp, root=a.root, stats=stats)
        if a.list:
            print("objects: " + ", ".join(f"{k} {v}" for k, v in sorted(stats.items()) if ":" not in k))
            print("unresolved: " + ", ".join(sorted(k for k in stats if ":" in k)))
    if a.dp:
        pass
    elif a.plat or a.hgss:
        a.root = a.root or (PLAT_ROOT if a.plat else HG_ROOT)
        if a.plat:   # (no ROM: zeros, which port/src/ovl.c fills from the player's ROM at start)
            ovs, main_files = plat_overlays(a.plat if Path(a.plat).exists() else None, a.root)
        else:
            rom = a.hgss if Path(a.hgss).exists() else None
            ovs, main_files = plat_overlays(rom, a.root, "main.lsf.in", HG_LIBS)
    else:
        a.root = a.root or ROOT
        ovs = overlays(a.version, a.root)
    if (a.plat or a.hgss or a.dp) and a.sources:
        print("\n".join(str(Path(a.root) / f) for f in main_files + [f for *_, files in ovs for f in files]))
        return
    if (a.plat or a.hgss or a.dp) and a.check:
        print(f"{len(ovs)} overlays: the spec and the ROM's table agree")
        return
    if a.macho_layout:
        srcs = [l for s in a.macho_layout for l in (Path(s[1:]).read_text().splitlines() if s.startswith("@") else [s]) if l]
        print("\n".join(macho_layout(ovs, srcs, a.root)))
        return
    if a.macho_files:
        macho_files(ovs, a.macho_files, a.gnu_tag)
        if a.plat:
            plat_id_symbols(a.root, a.macho_files)
        return
    if a.check:
        sys.exit(1 if check(ovs) else 0)
    if a.check_map:
        sys.exit(1 if check_map(ovs, a.check_map) else 0)
    if a.list:
        for oid, ram, size, bss_size, files in ovs:
            print(f"ov{oid:03d} {ram:#010x} {size:#8x} {bss_size:#7x} {len(files):3d} files")
        return
    text = script(a.target, ovs)
    if a.output:
        out = Path(a.output)
        if not out.exists() or out.read_text() != text:  # unchanged: keep the timestamp (no relink)
            out.parent.mkdir(parents=True, exist_ok=True)
            out.write_text(text)
    else:
        sys.stdout.write(text)


if __name__ == "__main__":
    main()
