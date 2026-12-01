#!/usr/bin/env python3
"""Tests for tools/hg_asmdata_check.py (the asm side's label sizes and pointer words, the copies' comments and `&` counts, the
mismatch kinds), no tree and no compiler needed: python3 tools/hg_asmdata_check_tests.py (prints "ok" per test, exits 1 on a failure)"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import hg_asmdata_check as C  # noqa: E402

ASM = """
\t.rodata
\t.balign 4, 0
\t.global tbl
tbl: ; 0x0
\t.word fn_a
\t.word fn_a, 0
\t.word 7
\t.byte 1, 2, 3
\t.balign 4, 0

str1:
\t.asciz "ab\\n"
\t.balign 4, 0
last:
\t.word SDK_OVERLAY_OVY_9_ID
\t.short 1, 2
\t.data
dat:
\t.word fn_b
"""


def test_asm_labels():
    rows = {r["name"]: r for r in C.parse_asm(ASM)}
    t = rows["tbl"]
    assert (t["sec"], t["off"], t["data"], t["size"], t["ptrs"], t["words"]) == ("rodata", 0, 19, 20, 2, "PPZII"), t
    assert rows["str1"]["off"] == 20 and rows["str1"]["data"] == 4 and rows["str1"]["size"] == 4
    assert rows["last"]["ptrs"] == 0 and rows["last"]["words"] == "II"   # an overlay ID is a number
    assert (rows["dat"]["sec"], rows["dat"]["off"], rows["dat"]["ptrs"]) == ("data", 0, 1)


def test_is_ptr():
    assert C.is_ptr("ov96_0221A640") and C.is_ptr("sub_02000000 + 4")
    assert not C.is_ptr("0x10") and not C.is_ptr("-1") and not C.is_ptr("(1 << 3)")
    assert not C.is_ptr("SDK_OVERLAY_OVY_59_ID")


def test_emitted():
    src = ("/* generated */\nextern void *x;\n\n/* x: asm f.s rodata+0x28 (4 bytes) */\nvoid *x = (void *)&y;\n\n"
           "/* z: asm g.s data+0x0 (16 bytes) [typed through a pointer] */\nS z = { (F)&a, (F)&b, 3, PORT_OVYID(SDK_OVERLAY_OVY_59_ID, 59) };\n")
    e = C.parse_emitted(src)
    assert [(x["name"], x["file"], x["sec"], x["off"], x["bytes"], x["ptrs"]) for x in e] == [
        ("x", "f", "rodata", 0x28, 4, 1), ("z", "g", "data", 0, 16, 2)], e


def test_compare():
    tab = {r["name"]: dict(r, file="f") for r in C.parse_asm(ASM)}
    ok = {"name": "tbl", "file": "f", "sec": "rodata", "off": 0, "bytes": 20, "ptrs": 2}
    assert C.compare(tab, [ok]) == []
    short = dict(ok, bytes=4, ptrs=1)
    assert [r[4] for r in C.compare(tab, [short])] == ["SHORT", "PTR_AS_INT"]
    assert [r[4] for r in C.compare(tab, [dict(ok, ptrs=3)])] == ["INT_AS_PTR"]
    assert [r[4] for r in C.compare(tab, [dict(ok, name="nope")])] == ["NO_LABEL"]


if __name__ == "__main__":
    for name, fn in sorted(globals().items()):
        if name.startswith("test_"):
            fn()
            print("ok", name)
