#!/usr/bin/env python3
"""Tests for tools/pokedp_asm.py (made-up trees; no assembler):

    python3 tools/pokedp_asm_tests.py        # prints "ok" per test, exits 1 on a failure
"""
import os, sys, tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import pokedp_asm as D  # noqa: E402

FAILED = []


def check(name, got, want):
    if got == want:
        print("ok", name)
    else:
        FAILED.append(name)
        print(f"FAIL {name}: {got!r} != {want!r}")


LSF = """Static arm9
{
    Object tbl.o
    Object fn.o
    Object both.o
    Object OS_tbl.o
    Object tbl.o
    Object plat_x__piece.o
}
Autoload ITCM
{
    Object itcm_tbl.o
}
Overlay OVERLAY_01
{
    After arm9
    Object ov01_tbl.o
}
"""


def test_files_data_only_c_wins_sdk_apart():
    with tempfile.TemporaryDirectory() as t:
        for f, s in [("arm9/asm/tbl.s", "\t.rodata\nX:\n\t.word 1\n"), ("arm9/asm/fn.s", "\tthumb_func_start F\nF:\n"),
                     ("arm9/asm/both.s", "X:\n\t.word 1\n"), ("arm9/src/both.c", ""),
                     ("arm9/asm/OS_tbl.s", "\t.rodata\nY:\n\t.word 2\n"), ("arm9/asm/itcm_tbl.s", "Z:\n"),
                     ("plat/split/plat_x__piece.c", ""), ("arm9/overlays/01/asm/ov01_tbl.s", "W:\n\t.word 3\n"),
                     ("arm9/arm9.lsf", LSF)]:
            Path(t, f).parent.mkdir(parents=True, exist_ok=True)
            Path(t, f).write_text(s)
        check("files", D.files(t), (["arm9/asm/tbl.s", "arm9/overlays/01/asm/ov01_tbl.s"], ["arm9/asm/OS_tbl.s"]))


def test_null_columns():
    """The records without a pointer in a table of {number, pointer} records: 8 bytes for their 0."""
    rows, found = ["\t.long 5\n\t.quad %s" % f for f in "abc"], []
    text = D.null_columns("T:\n" + "\n".join(rows[:2] + ["\t.long 5\n\t.long 0x00000000", rows[2]]) +
                          "\n\t.balign 4\n\t.global U\nU:\n\t.long 0", found)
    check("null_columns", (text.count(".quad 0"), found), (1, [("T", 8, 3, 1)]))
    wide = {}
    text = D.null_columns("T:\n\t.global dpasset_7\n\t.set dpasset_7, .\n" + "\n".join(["\t.long 5\n\t.long 0x00"] + rows), wide=wide)
    check("null_columns in a filled row", (text.count(".quad 0"), wide), (1, {"dpasset_7": [4]}))
    wide, ended = {}, []
    row = "\t.long 0\n\t.quad f%d\n\t.long 0"
    text = D.null_columns("T:\n" + "\n".join("\t.global dpasset_%d\n\t.set dpasset_%d, .\n" % (i, i) + row % i for i in range(3)),
                          wide=wide, ended=ended)
    check("a record's end padded", (text.count(".quad 0"), text.count(".long 0+0"), ended, wide),
          (3, 3, [("T", 12, 3)], {"dpasset_0": [8], "dpasset_1": [8], "dpasset_2": [8]}))
    row = (7, "f.s", "T", 0, 28, "f.s:T", "u8")
    check("its layout", D.ASSETS.wide_layout(row, [12]), ("u32*3,ptr,u32*3", 40))
    check("a record's last number", D.ASSETS.wide_layout(row, [D.ASSETS.Last(0)])[0][:4], "w32,")
    check("a row of numbers", D.ASSETS.wide_layout(row, [28]), ("u8", 28))
    check("null_columns -2", D.null_columns("T:\n" + "\n".join(rows) + "\n\t.long 5\n\t.long 0xFFFFFFFE").split()[-2:], [".quad", "-2"])
    for s in ("T:\n\t.quad a\n\t.long 1\n\t.quad b\n\t.long 0", "T:\n\t.quad a\n\t.quad b\n\t.quad c\n\t.long 0",
              "T:\n" + "\t.long 1\n\t.quad a\n" * 3 + "\t.long 1\n\t.long 7"):
        check("null_columns leaves", D.null_columns(s), s)


def test_data_align():
    """A table of 16 bytes or more that C names is 16-aligned; a label no C names stays right behind the one before it."""
    text = "\t.data\nA:\n\t.long 1\nB:\n\t.long 1, 2\nC:\n\t.long 1, 2\nD:\n\t.quad a\n\t.quad b\n\t.section .bss\nE:\n\t.space 64"
    got = D.data_align(text, {"A", "B", "D", "E"}).split("\n")
    check("data_align", [got[k + 1][0] for k, l in enumerate(got) if l == "\t.p2align 4"], ["B", "D"])
    # C declares int A[4][2] at A and reads its second column at B: B stays 4 bytes after A; C is a table of its own
    text = "\t.data\nZ:\n\t.byte 1\nA:\n\t.long 1\nB:\n\t.long 1, 2, 3, 4, 5, 6, 7\nC:\n\t.long 1, 2, 3, 4"
    got = D.data_align(text, {"A": 32, "B": 28, "C": 0}).split("\n")
    check("data_align: a table with two names", [got[k + 1][0] for k, l in enumerate(got) if l == "\t.p2align 4"], ["A", "C"])
    # every declaration of C says aligned(4): C stays behind the number before it
    got = D.data_align(text, {"A": 32, "B": 28, "C": -1}).split("\n")
    check("data_align: aligned(4)", [got[k + 1][0] for k, l in enumerate(got) if l == "\t.p2align 4"], ["A"])
    got = {}
    D.extents("extern const struct {\n    u8 x;\n    u8 y;\n    u16 w;\n} sPos[17];\n", {"sPos": "L"}, got)
    check("extents: a struct without a name", got, {"L": 68})
    check("loose", D.LOOSE.findall("extern __attribute__((aligned(4))) const u16 T[4][2];\nextern const u8 V[16];\n"), ["T"])
    check("plain", D.PLAIN.findall("extern __attribute__((aligned(4))) const u16 T[4][2];\nextern const u8 V[16];\nextern int f(int);\n"), ["V"])


def test_extents():
    """The bytes C declares at a label, by the label's own name; a size that is no number is not counted."""
    got = {}
    D.extents("extern const int T[20][2];\nextern const u16 V[N][3];\nextern const u8 W[4];\nextern Foo X[3];\n", {"T": "ov1_A"}, got)
    check("extents", got, {"ov1_A": 160, "W": 4})
    got = {}
    D.extents("typedef struct P {\n    u8 a; // x\n    u16 b[2];\n} P;\ntypedef struct {\n    u8 *p;\n} Q;\nextern const P X[6][2];\n"
              "extern const Q Y[6];\n", {}, got)
    check("extents: structs", got, {"X": 72})


def test_joined():
    """A record {function, count, index} cut in pieces by labels no C names keeps its shape; a piece that begins with the
    pointer, or that a table points at, starts where the pointer has to."""
    t = "\t.data\nA:\n\t.quad f\nB:\n\t.long 6\nC:\n\t.long 1\n\t.quad g\n\t.long 4\nD:\n\t.long 2\n"
    check("joined", D.joined(t, {"A"}), t.replace("C:", "\t.set C, ."))
    check("joined: named", D.joined(t, {"A", "C"}), t)
    check("joined: pointed at", D.joined(t + "E:\n\t.quad C\n", {"A", "E"}), t + "E:\n\t.quad C\n")


def test_prep_drops_the_c_config_include():
    check("prep", D.prep('\t.include "config.h"\n\t.include "x.inc"\nA:'), '\t.include "x.inc"\nA:')


def test_alias_labels_add_the_c_names_at_the_label():
    check("alias", D.alias_labels("\t.p2align 4\nov1_A:\n\t.word 1\nov1_B:\n", {"ov1_A": ["x", "y"]}),
          "\t.p2align 4\nov1_A:\n\t.global x\nx:\n\t.global y\ny:\n\t.word 1\nov1_B:\n")


def test_machine_sections():
    t = '\t.section .data.rel.ro,"aw"\n\t.data\n\t.p2align 3\n\t.section .bss\nx:\n\t.bss ; 1\n\t.section .rodata\n'
    check("machine, ELF", D.machine(t), '\t.section .data.rel.ro,"aw"\n\t.section .dpmachdata,"aw",@progbits\n\t.p2align 3\n'
          '\t.section .dpmachbss,"aw",@nobits\nx:\n\t.section .dpmachbss,"aw",@nobits\n\t.section .rodata\n')
    D.A.COFF = True
    check("machine, COFF", D.machine("\t.bss\n\t.data\n"), '\t.section .dpmachbss,"bw"\n\t.section .dpmachdata,"dw"\n')
    D.A.COFF, D.A.MACHO = False, True
    check("machine, Mach-O", D.machine(D.A.macho("\t.bss\n\t.data\n")),
          "\t.section __DATA,__machbss,zerofill\n\t.section __DATA,__machdata")
    D.A.MACHO = False


test_files_data_only_c_wins_sdk_apart()
test_machine_sections()
test_prep_drops_the_c_config_include()
test_alias_labels_add_the_c_names_at_the_label()
test_null_columns()
test_data_align()
test_extents()
test_joined()
sys.exit(1 if FAILED else 0)
