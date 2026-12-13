#!/usr/bin/env python3
"""Tests for rom_leak_check.py on a made-up ROM (random bytes, no game data):

    python3 tools/rom_leak_check_tests.py        # prints "ok" per test, exits 1 on a failure
"""
import os
import random
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rom_leak_check as R  # noqa: E402

rnd = random.Random(7)
ROM = bytes(rnd.randrange(256) for _ in range(20000))
OTHER = bytes(rnd.randrange(256) for _ in range(5000))


def lz10(data):
    """Literal-only LZ77 (type 0x10) stream: enough to test the decompressor and the cache."""
    out = bytearray([0x10]) + len(data).to_bytes(3, "little")
    for i in range(0, len(data), 8):
        out.append(0)
        out += data[i:i + 8]
    return bytes(out)


def setup(tmp):
    ext = os.path.join(tmp, "ext")
    os.makedirs(os.path.join(ext, "files"))
    os.makedirs(os.path.join(ext, "arm9"))
    open(os.path.join(ext, "arm9", "arm9.bin"), "wb").write(ROM)
    hidden = bytes(rnd.randrange(256) for _ in range(3000))  # only inside an LZ77 file
    open(os.path.join(ext, "files", "a.bin"), "wb").write(lz10(hidden))
    rom = os.path.join(tmp, "rom.nds")
    open(rom, "wb").write(ROM)
    roms = [("t", rom, ext)]
    cache = os.path.join(tmp, "cache")
    R.build_cache(roms, cache)
    R.build_index(roms, cache)
    return hidden


def scan(data):
    return {k: n for _, k, _, n, *_ in R.scan_data("x", data)}


def test_all():
    with tempfile.TemporaryDirectory() as tmp:
        hidden = setup(tmp)
        assert R.lz_decompress(lz10(hidden)) == hidden
        # a raw copy of 100 ROM bytes, anywhere in a file
        assert scan(b"junk" * 50 + ROM[1234:1334] + b"tail").get("raw", 0) >= 100
        # 40 bytes is under the limit
        assert not scan(OTHER + ROM[500:540] + OTHER)
        # the LZ77-compressed file's content, found through the cache
        assert scan(hidden[100:300]).get("raw", 0) >= 200
        # a C array of u16 values written as text, and as hex u8
        vals = struct.unpack("<60H", ROM[2000:2120])
        c16 = "static const u16 t[] = {\n" + ",\n".join(str(v) for v in vals) + "};\n"
        assert scan(c16.encode()).get("u16", 0) >= 100
        c8 = "u8 t[] = {" + ", ".join(f"0x{b:02X}" for b in ROM[3000:3080]) + "};"
        assert scan(c8.encode()).get("u8", 0) >= 70
        c32 = "u32 t[] = {" + ", ".join(str(v) for v in struct.unpack("<20I", ROM[4000:4080])) + "};"
        assert scan(c32.encode()).get("u32", 0) >= 70
        # trivial: one byte repeated, a counter
        assert not scan(bytes([ROM[0]]) * 200)
        assert not scan(("int t[] = {" + ", ".join(str(i) for i in range(300)) + "};").encode())
    print("ok scan")


def test_allow_shifted_cut():
    import hashlib
    random.seed(5)
    core = bytes(random.randrange(256) for _ in range(56))   # stand-in for a listed run (not ROM data)
    other = bytes(random.randrange(256) for _ in range(60))
    h = hashlib.sha1(core).hexdigest()
    rows = [f"{h}\t56\tfake row\n"]
    lens, pub = R.public_lens(rows), {h: "fake row"}
    assert R.allowed_inside(other[:4] + core, lens, pub) == "fake row"      # 4 bytes wider in front
    assert R.allowed_inside(core + other[:8], lens, pub) == "fake row"      # 8 wider behind
    assert R.allowed_inside(core + other[:9], lens, pub) == ""              # past the slack
    assert R.allowed_inside(other, lens, pub) == ""                         # different run nearby
    assert R.allowed_inside(core[:-1] + b"x" + other[:4], lens, pub) == ""  # one byte differs
    assert R.allowed_inside(core[:50], lens, pub) == ""                     # narrower cut: not covered


def test_trivial_filters():
    """The noise filters drop counters and short flag runs, not a long table that takes the same few steps."""
    def u32(vals):
        return struct.pack("<%di" % len(vals), *vals)
    r = random.Random(3)
    flags = [r.randrange(2) for _ in range(80)]          # a 0/1 table: steps -1, 0, 1, no period
    assert not R.trivial(u32(flags), 4)
    assert R.trivial(u32(flags[:14]), 4)                  # 14 flags: under MIN_BITS, a chance match
    assert R.trivial(u32([i // 2 for i in range(40)]), 4)  # 0, 0, 1, 1, 2, 2 ...

    assert R.trivial(u32(sum(([i, i - 1] for i in range(1, 20)), [])), 4)  # 1, 0, 2, 1, 3, 2 ...
    assert R.trivial(u32([0, 1] * 25), 4)                 # a 0/1 alternation: steps -1, 1 repeat with period 2
    tbl = [r.randrange(1, 200) for _ in range(30)]       # a real table: many steps
    assert not R.trivial(u32(tbl), 4)
    print("ok trivial_filters")


def test_shadow():
    """A short run through the same data (another file holding the first 40 bytes) must not hide the 48-byte run of the
    ROM, and a partial run with a changed checker must not replace the stored full results (ov124 first-tile table)."""
    r2 = random.Random(11)
    big = bytes(r2.randrange(256) for _ in range(5000))
    other = bytes(r2.randrange(256) for _ in range(16)) + big[1008:1048] + bytes(r2.randrange(256) for _ in range(300))
    with tempfile.TemporaryDirectory() as tmp:
        roms = []
        for name, blob in (("a", other), ("b", big)):   # "a" first: its entry for the shared window comes first
            ext = os.path.join(tmp, name + "_ext")
            os.makedirs(os.path.join(ext, "files"))
            os.makedirs(os.path.join(ext, "arm9"))
            open(os.path.join(ext, "arm9", "arm9.bin"), "wb").write(blob)
            rom = os.path.join(tmp, name + ".nds")
            open(rom, "wb").write(blob)
            roms.append((name, rom, ext))
        cache = os.path.join(tmp, "cache")
        R.build_cache(roms, cache)
        R.build_index(roms, cache)
        data = big[1008:1056]
        got = R.scan_stream(data)
        assert got and got[0][1] == 48, got
        # the stored result of a full run survives a partial run of another checker version
        old = R.REPO
        R.REPO = os.path.join(tmp, "repo")
        os.makedirs(R.REPO)
        try:
            open(os.path.join(R.REPO, "x.bin"), "wb").write(data)
            open(os.path.join(R.REPO, "y.bin"), "wb").write(big[2000:2100])
            R.scan_cached(["x.bin"], roms, cache, 2)
            fn = os.path.join(cache, "scan_results.pkl")
            before = open(fn, "rb").read()
            saved = R.code_version
            R.code_version = lambda: "other checker"
            try:
                R.scan_cached(["y.bin"], roms, cache, 2, full=False)
            finally:
                R.code_version = saved
            assert open(fn, "rb").read() == before
        finally:
            R.REPO = old
    print("ok shadow")


def test_modules():
    """A ROM without a dsd extract: its overlays' decompressed images (tools/rom_modules.py) are searched too."""
    import rom_modules
    packed = bytes(rnd.randrange(256) for _ in range(2000))  # only in a "compressed" overlay
    old = rom_modules.arm9, rom_modules.overlays
    rom_modules.arm9, rom_modules.overlays = (lambda rom: rom[:100]), (lambda rom: iter([(7, packed)]))
    try:
        with tempfile.TemporaryDirectory() as tmp:
            rom = os.path.join(tmp, "rom.nds")
            open(rom, "wb").write(ROM)
            cache = os.path.join(tmp, "cache")
            R.build_cache([("t", rom, None)], cache)
            R.build_index([("t", rom, None)], cache)
            found = R.scan_data("x", b"junk" * 20 + packed[300:500])
            assert found and found[0][3] >= 200 and "t:ov007" in found[0][5], found
    finally:
        rom_modules.arm9, rom_modules.overlays = old
    print("ok modules")


def test_static():
    with tempfile.TemporaryDirectory() as tmp:
        old = R.REPO
        R.REPO = tmp
        try:
            open(os.path.join(tmp, "a.png"), "wb").write(b"\x89PNG\0\0")
            open(os.path.join(tmp, "b.c"), "w").write("u8 t[] = {" + ", ".join(str(i % 7) for i in range(500)) + "};")
            open(os.path.join(tmp, "c.c"), "w").write("int main(void) { return 0; }\n" * 30)
            open(os.path.join(tmp, "d.c"), "w").write("u8 t[] = {" + ", ".join(["0", "0x0"] * 300) + "};")  # blanked
            got = {r[0] for r in R.static_check(["a.png", "b.c", "c.c", "d.c"])}
            assert got == {"a.png", "b.c"}, got
        finally:
            R.REPO = old
    print("ok static")


def test_result_cache():
    """scan_cached: the cached run gives the findings of an uncached one, a changed file is rescanned, the rest reused."""
    with tempfile.TemporaryDirectory() as tmp:
        hidden = setup(tmp)
        roms = [("t", os.path.join(tmp, "rom.nds"), os.path.join(tmp, "ext"))]
        cache = os.path.join(tmp, "cache")
        old = R.REPO
        R.REPO = os.path.join(tmp, "repo")
        os.makedirs(R.REPO)
        try:
            def put(n, d):
                open(os.path.join(R.REPO, n), "wb").write(d)
            put("a.bin", ROM[1234:1434])
            put("b.bin", OTHER)
            put("c.bin", hidden[10:300])
            paths = ["a.bin", "b.bin", "c.bin", "gone.bin"]
            key = sorted
            full = R.scan_cached(paths, roms, cache, 2, use_cache=False)
            assert {r[0] for r in full} == {"a.bin", "c.bin"}, full
            assert os.path.exists(os.path.join(cache, "scan_results.pkl"))
            assert key(R.scan_cached(paths, roms, cache, 2)) == key(full)
            put("b.bin", ROM[500:700])  # now a leak
            got = R.scan_cached(paths, roms, cache, 2)
            assert {r[0] for r in got} == {"a.bin", "b.bin", "c.bin"}, got
            assert key(got) == key(R.scan_cached(paths, roms, cache, 2, use_cache=False))
            R.scan_cached(paths[:1], roms, cache, 2, full=False)  # a partial run keeps the others
            assert key(R.scan_cached(paths, roms, cache, 2)) == key(got)
        finally:
            R.REPO = old
    print("ok result cache")


def test_where():
    """--where: a run of the number stream maps back to the lines (and the table) its literals came from."""
    with tempfile.TemporaryDirectory() as tmp:
        setup(tmp)
        vals = struct.unpack("<60H", ROM[2000:2120])
        src = ("#define N 3" + chr(10) + "static const u16 sSmall[] = { 1, 2, 3 };" + chr(10) + "static const u16 sBig[] = {" + chr(10)
               + chr(10).join(f"    {v}," for v in vals) + chr(10) + "};" + chr(10) + "int f(void) { return 5; }" + chr(10))
        found = R.where_data(src.encode())
        kinds = {k: runs for k, runs in found}
        a, b, n, tables, where = kinds["u16"][0]
        assert (a, b, n, tables) == (4, 63, 120, ["sBig"]), kinds["u16"]
        assert where.startswith("t:") and "+0x" in where, where   # the test ROM is no NDS image: the source and offset only
        assert R.where_lines("f.c", found)[0].startswith("WHERE f.c [u16] 120B: L4-63 sBig 120B")
        # raw bytes: the line of the first and last byte
        raw = R.where_data(b"x" + chr(10).encode() * 3 + ROM[1234:1334] + chr(10).encode() + b"tail")
        assert raw and raw[0][0] == "raw" and raw[0][1][0][0] == 4, raw
        # the digits of a string literal are text, not numbers (gfl_use's archive paths "a/0/0/1")
        assert [v for _, v in R.numbers(b'x = 3; p = "a/0/1/2", "\\"7"; y = 4; q = "b"; z = 5;')] == [3, R.STR_BREAK, 4, 5]
        # an aligned table is a table, not code (worldtrade_deposit's countries)
        assert [n for _, _, n in R.initializers("static const u16 sA[] ATTRIBUTE_ALIGN(4) = { 1, 2 };")] == ["sA"]
    print("ok where")


def test_place():
    """place(): a ROM offset -> module, address and what the config says (a made-up NDS header: ARM9, one overlay, 3 files)."""
    rom = bytearray(0x1000)
    struct.pack_into("<4I", rom, 0x20, 0x200, 0x02000000, 0x02000000, 0x100)   # ARM9: ROM offset, entry, RAM load, size
    struct.pack_into("<4I", rom, 0x48, 0x400, 24, 0x500, 32)                   # FAT (3 files), overlay table (1 overlay)
    for i, (a, b) in enumerate(((0x600, 0x680), (0x700, 0x780), (0x800, 0x880))):
        struct.pack_into("<2I", rom, 0x400 + 8 * i, a, b)
    struct.pack_into("<2I", rom, 0x500, 5, 0x021D0D80)                         # overlay 5: RAM address
    struct.pack_into("<2I", rom, 0x518, 0, 0)                                  # its file 0, not compressed
    saved = R._idx, R._cfg_cache.get("g"), R._hdr_cache.pop("g", None)
    R._idx = (None, None, None, ["g:rom"], [bytes(rom)])
    R._cfg_cache["g"] = {"main": [(0x02000000, 0x02000020, "data sTable")], "ov005": [(0x021D0D80, 0x021D0DA0, "code")]}
    try:
        assert R.place("g:rom", 0x210) == "g main+0x10 @0x02000010 data sTable"
        assert R.place("g:rom", 0x240) == "g main+0x40 @0x02000040 unlisted"
        assert R.place("g:rom", 0x610) == "g ov005+0x10 @0x021d0d90 code"
        assert R.place("g:rom", 0x710) == "g file 1+0x10 data"
        assert R.place("g:ov005", 0x30) == "g ov005+0x30 @0x021d0db0 unlisted"
        assert R.place("g:arm9", 0x8) == "g main+0x8 @0x02000008 data sTable"
        assert R.place("g:cache:x.bin", 3) == "g:cache:x.bin+0x3"
    finally:
        R._idx = saved[0]
        R._hdr_cache.pop("g", None)
        R._cfg_cache.pop("g", None)
    print("ok place")


def test_file_args():
    """--files: a folder is its tracked files; a path that names nothing is reported, not silently scanned as empty."""
    try:
        R.tracked()
    except (subprocess.CalledProcessError, OSError):
        print("skip file_args: not a git work tree (a git archive export), --files reads git ls-files")
        return
    files, bad = R.file_args(["tools/rom_leak_check.py", "tools/", "src/no_such_file.c"])
    assert "tools/rom_leak_check.py" in files and "tools/rom_leak_check_tests.py" in files and files.count("tools/rom_leak_check.py") == 1
    assert bad == ["src/no_such_file.c"], bad
    old = sys.argv
    sys.argv = ["rom_leak_check", "--static", "--files", "src/no_such_file.c"]
    try:
        assert R.main() == 2
    finally:
        sys.argv = old
    print("ok file_args")


def test_dp_optional():
    """D/P ROMs are used when present (orig/ or $ROMLEAK_ROMDIR); without them one 'not checked' line, never a failure;
    a package that names a D/P row's ROM sha1 needs the ROM."""
    import contextlib
    import io
    with tempfile.TemporaryDirectory() as tmp:
        for f in ("baserom_d_us.nds", "baserom_p_us.nds"):
            open(os.path.join(tmp, f), "wb").write(b"x")
        os.environ["ROMLEAK_ROMDIR"] = tmp
        try:
            got = {r[0]: r[1] for r in R._default_roms()}
        finally:
            del os.environ["ROMLEAK_ROMDIR"]
        assert got["diamond"] == os.path.join(tmp, "baserom_d_us.nds") and got["pearl"].endswith("baserom_p_us.nds"), got
    err = io.StringIO()
    with contextlib.redirect_stderr(err):
        R.note_optional([("black", "b", None)])
        R.note_optional([("black", "b", None), ("diamond", "d", None), ("pearl", "p", None)])
        R.note_optional([])
    lines = err.getvalue().splitlines()
    assert len(lines) == 1 and "D/P not checked" in lines[0] and "diamond pearl" in lines[0], lines
    assert R.GAME_ROM["ADAE"] == "diamond" and R.GAME_ROM["APAE"] == "pearl"
    if not os.path.exists(os.path.join(R.REPO, "port/src/launcher_core.c")):
        print("skip dp built_games: no port/src/launcher_core.c")
    else:
        with tempfile.TemporaryDirectory() as tmp:   # a package with no D/P row: the table need not have them
            open(os.path.join(tmp, "x.bin"), "wb").write(b"nothing")
            assert R.built_games([tmp]) == []
    print("ok dp_optional")


def test_dp_planted():
    """A 64 KiB slice of each D/P ROM planted in a scratch folder is found by --package and --files; skipped without the ROMs."""
    import subprocess
    roms = {g: os.path.join(R.REPO, "orig", f"baserom_{g}_us.nds") for g in ("d", "p")}
    if not all(os.path.exists(p) for p in roms.values()):
        print("skip dp_planted: no D/P ROMs")
        return
    with tempfile.TemporaryDirectory() as tmp:
        for g, p in roms.items():
            with open(p, "rb") as f:
                f.seek(0x80000)
                open(os.path.join(tmp, f"plant_{g}.bin"), "wb").write(f.read(65536))
        tool = os.path.join(R.REPO, "tools", "rom_leak_check.py")
        for args in (["--package", tmp], ["--files", os.path.join(tmp, "plant_d.bin"), os.path.join(tmp, "plant_p.bin")]):
            r = subprocess.run([sys.executable, tool] + args, capture_output=True, text=True)
            assert r.returncode == 1, (args, r.stdout[-300:], r.stderr[-300:])
    print("ok dp_planted")


if __name__ == "__main__":
    test_dp_planted()
    test_dp_optional()
    test_file_args()
    test_allow_shifted_cut()
    test_all()
    test_trivial_filters()
    test_static()
    test_shadow()
    test_modules()
    test_result_cache()
    test_where()
    test_place()
