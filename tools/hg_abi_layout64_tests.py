#!/usr/bin/env python3
"""Tests for tools/hg_abi_layout64.py (made-up headers; needs libclang's python module, else prints skip):

    python3 tools/hg_abi_layout64_tests.py        # prints "ok" per test, exits 1 on a failure
"""
import glob, sys, tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hg_abi_layout64 as L  # noqa: E402

FAILED = []


def check(name, got, want):
    if got == want:
        print("ok", name)
    else:
        FAILED.append(name)
        print(f"FAIL {name}: {got!r} != {want!r}")


def test_rows_by_header_name():
    with tempfile.TemporaryDirectory() as t:
        Path(t, "plat").mkdir()
        Path(t, "plat/TYPELAYER.tsv").write_text("name\tkinds\tplat_hdr\tdp_hdr\nA\tstruct\tp.h,q.h\td.h\nE\tenum\tp.h\td.h\n")
        Path(t, "plat/CLASHES.tsv").write_text("kind\tname\tplat\tdp\nstruct\tC\tp2.h\td2.h\nfile\tz\ta\tb\nstruct\tA\tx\ty\n")
        check("rows", L.rows(t), [("A", "p.h", "d.h"), ("C", "p2.h", "d2.h")])


def test_compare():
    check("size", L.compare((8, [(0, 4, False), (4, 4, False)]), (16, [(0, 8, False), (8, 8, True)])), ("DIFF", "size 8 vs 16"))
    check("ptr", L.compare((16, [(0, 8, True), (8, 8, False)]), (16, [(0, 8, False), (8, 8, True)]))[0], "DIFF")
    check("leaf", L.compare((8, [(0, 8, False)]), (8, [(0, 4, False), (4, 4, False)]))[0], "leaf")
    check("nodef", L.compare(None, (8, []))[0], "nodef")


def test_layout():
    try:
        import clang.cindex as ci
        lib = sorted(glob.glob("/usr/lib/x86_64-linux-gnu/libclang-*.so.1"))
        if lib:
            ci.Config.set_library_file(lib[-1])
        ci.Index.create()
    except Exception:  # noqa: BLE001
        print("skip test_layout (no libclang)")
        return
    with tempfile.TemporaryDirectory() as t:
        Path(t, "a.h").write_text("struct S { int a; void *p; long l; };\ntypedef struct { char c[3]; char *q[2]; } T;\n")
        a = L.layout("S", "a.h", [], "linux", t)
        b = L.layout("S", "a.h", [], "win64", t)
        check("S linux", (a[0], [o for o, _, p in a[1] if p]), (24, [8]))
        check("S win64", (b[0], [o for o, _, p in b[1] if p]), (24, [8]))   # (the long: 4 bytes, the struct's tail pads)
        c = L.layout("T", "a.h", [], "linux", t)
        check("T", (c[0], [o for o, _, p in c[1] if p]), (24, [8, 16]))
        check("missing", L.layout("Nope", "a.h", [], "linux", t), None)


test_rows_by_header_name()
def test_unit_records():
    try:
        import clang.cindex as ci
        for lib in sorted(glob.glob("/usr/lib/llvm-*/lib/libclang-*.so.1")) + [None]:
            try:
                if lib:
                    ci.Config.set_library_file(lib)
                ci.Index.create()
                break
            except Exception:  # noqa: BLE001
                ci.Config.loaded = False
        else:
            raise RuntimeError("none")
    except Exception:  # noqa: BLE001
        print("skip test_unit_records (no libclang)")
        return
    with tempfile.TemporaryDirectory() as t:
        Path(t, "w1.c").write_text("typedef unsigned int u32;\ntypedef struct { u32 a; u32 p; } S;\nstruct R { int x; };\n")
        Path(t, "w2.c").write_text("typedef unsigned int u32;\ntypedef struct { u32 a; void *p; } S;\nstruct R { int x; };\n")
        r1 = L.unit_records([], str(Path(t, "w1.c")), t)
        r2 = L.unit_records([], str(Path(t, "w2.c")), t)
        check("size same", (r1["R"][1:], r2["R"][1:]), (r1["R"][1:], r1["R"][1:]))
        check("u32 vs pointer: size", (r1["S"][1], r2["S"][1]), (8, 16))
        check("u32 vs pointer: slots", (r1["S"][2], r2["S"][2]), ((), (8,)))
        a = L.explain([], str(Path(t, "w1.c")), t, "S")
        b = L.explain([], str(Path(t, "w2.c")), t, "S")
        check("first_diff p", L.first_diff(a, b).split(":")[0], "+0x4")


def test_report_work():
    with tempfile.TemporaryDirectory() as t:
        agg = {"S": {(8, (), 1): [(("a.c", "D", "dp"), "d/x.h:1")], (16, (8,), 2): [(("b.c", "D", "plat"), "d/y.h:1")]},
               "T": {(4, (), 3): [(("a.c", "D", "dp"), "d/x.h:2")]}}
        out = str(Path(t, "o.tsv"))
        check("DIFF count", L.report_work(agg, out), 1)
        check("S rows", sum(1 for l in open(out) if l.startswith("S\tDIFF")), 2)


test_compare()
test_layout()
test_unit_records()
test_report_work()
sys.exit(1 if FAILED else 0)
