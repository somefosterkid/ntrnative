#!/usr/bin/env python3
"""Tests for tools/hg_abi_scan.py's --dp mode (a made-up tree):

    python3 tools/hg_abi_scan_tests.py        # prints "ok" per test, exits 1 on a failure
"""
import os, sys, tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hg_abi_scan as S  # noqa: E402

FAILED = []


def check(name, got, want):
    if got == want:
        print("ok", name)
    else:
        FAILED.append(name)
        print(f"FAIL {name}: {got!r} != {want!r}")


def tree(t):
    for f, s in [("arm9/src/a.c", "int DpName(int x)\n{\n    return x;\n}\n"),
                 ("plat/include/b.h", "extern int PlatName(u16 x);\nextern u8 Same(u8 x);\n"),
                 ("plat/split/p__piece.c", "int Local(u16 x);\nint Other(void)\n{\n    return Local(1);\n}\n"),
                 ("arm9/src/c.c", "int Same(int x)\n{\n    return x;\n}\nint Piece2(int x)\n{\n    return x;\n}\n"),
                 ("plat/names/p__piece.h", '/* generated */\n#define Local Piece2\n#define PlatName DpName\n#include "x.h"\n'),
                 ("plat/names/q.h", "#define PlatName DpName\n#define Other Gone // note\n")]:
        Path(t, f).parent.mkdir(parents=True, exist_ok=True)
        Path(t, f).write_text(s)


def test_names_map_before_matching():
    with tempfile.TemporaryDirectory() as t:
        tree(t)
        per, union = S.dp_names(t)
        check("per piece", per["p__piece"], {"Local": "Piece2", "PlatName": "DpName"})
        check("union", {k: sorted(v) for k, v in union.items()}, {"Local": ["Piece2"], "PlatName": ["DpName"], "Other": ["Gone"]})
        rows = {r[0]: r for r in S.scan(t, (), dp=True)}
        check("cross-world rows", sorted(rows), ["DpName", "Piece2", "Same"])
        check("worlds", sorted(S.classes(list(rows.values())).items()),
              [("plat decl / dp def, param", 3)])
        check("without --dp no match", [r[0] for r in S.scan(t, ())], [])


test_names_map_before_matching()
sys.exit(1 if FAILED else 0)
