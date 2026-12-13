#!/usr/bin/env python3
"""Tests for tools/dp_assets.py (no real ROM): asm blanking with a pointer between numbers and a label-less blob, C
initialiser blanking (widths, names kept, designators/strings/floats left), the row lines, and locate() against two
fake ROMs (Diamond-only and Pearl-only blobs, another game's table).

    python3 tools/dp_assets_tests.py        # prints "ok" per test, exits 1 on a failure
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import dp_assets as D  # noqa: E402
import hg_assets as H  # noqa: E402


def check(name, cond):
    print(("ok   " if cond else "FAIL ") + name)
    return cond


class FakeRom:
    def __init__(self, img, base=0x02000000):
        self.mods = {-1: (base, img)}

    match = D.H.Rom.match
    find = D.H.Rom.find


ASM = """\t.section .rodata
\t.byte 0x11, 0x22, 0x33, 0x44, 0x55
\t.balign 4
\t.global lbl
lbl: ; 0x02000010
\t.word 0x01020304, ptr_sym
\t.short 0x0506
_0200001C: .word 0x99999999
"""


def main():
    if 'anon' not in H.asm_objects.__code__.co_varnames[:H.asm_objects.__code__.co_argcount]:
        print('skip: tools/hg_assets.py has no asm_objects(anon=) yet (the D/P branch\'s change to it is not applied)')
        return
    ok = True
    objs = H.asm_objects(ASM, anon=True)
    ok &= check('anonymous blob + labelled object', [o['name'] for o in objs] == ['@2', 'lbl'])
    img = bytearray(0x40)
    img[0x00:0x05] = bytes([0x11, 0x22, 0x33, 0x44, 0x55])
    img[0x10:0x14] = (0x01020304).to_bytes(4, 'little')
    img[0x18:0x1A] = (0x0506).to_bytes(2, 'little')
    img[0x1C:0x20] = bytes([0x99] * 4)
    rom = FakeRom(bytes(img))
    roms = {'d': rom, 'p': FakeRom(bytes(img)), 'CPUE': None}
    rows, probs = {'d': [], 'p': [], 'x': []}, []
    out = D.pass_asm('arm9/asm/x.s', ASM, [(0, len(ASM))], roms, rows, probs)
    ok &= check('asm: no problems', probs == [])
    ok &= check('asm: numbers blanked, pointer and the literal pool kept',
                '0x01020304' not in out and '0x11' not in out and 'ptr_sym' in out and '0x99999999' in out)
    ok &= check('asm: rows by address', D.row_lines(rows['d']) == [
        'arm9/asm/x.s:@2\tmain\t02000000\t02000005\tu8',
        'arm9/asm/x.s:lbl+0\tmain\t02000010\t02000014\tu8',
        'arm9/asm/x.s:lbl+8	main	02000018	0200001a	u8'])
    # (lbl+0: the .word then a pointer (4 bytes, no row) then the .short at +8 of the label: 0x18)
    C = "static const u16 tbl[] = { 0x0010, 2, NAME, -1 };\nstatic const char *s[] = { \"a\" };\nint f[] = { [0] = 0x5a3c91e7 };\n"
    img2 = bytearray(0x20)
    img2[8:16] = (0x10).to_bytes(2, 'little') + (2).to_bytes(2, 'little') + bytes(2) + (0xFFFF).to_bytes(2, 'little')
    roms2 = {'d': FakeRom(bytes(img2)), 'p': FakeRom(bytes(img2)), 'CPUE': None}
    rows2, probs2 = {'d': [], 'p': [], 'x': []}, []
    out2 = D.pass_c('arm9/src/y.c', C, [(0, len(C))], roms2, rows2, probs2)
    ok &= check('C: numbers 0, a name kept', 'tbl[] = { 0, 0, NAME, 0 }' in out2)
    ok &= check('C: row of the u16 table', D.row_lines(rows2['d']) == ['arm9/src/y.c:tbl\tmain\t02000008\t02000010\tu16'])
    ok &= check('C: strings left, reported; a designated table not in the ROM too', len(probs2) == 2 and '[0] = 0x5a3c91e7' in out2)
    C3 = "const s16 off[][4] = { [A] = { -1, 1 }, [B] = { 2, 3, 4, 5 } };\n"
    img3 = bytearray(0x20)
    for i, v in enumerate((-1, 1, 0, 0, 2, 3, 4, 5)):
        img3[8 + 2 * i:10 + 2 * i] = (v & 0xFFFF).to_bytes(2, 'little')
    roms3 = {'d': FakeRom(bytes(img3)), 'p': FakeRom(bytes(img3)), 'CPUE': None}
    rows3, probs3 = {'d': [], 'p': [], 'x': []}, []
    out3 = D.pass_c('arm9/src/z.c', C3, [(0, len(C3))], roms3, rows3, probs3)
    ok &= check('C: designated rows short of the dimension are padded when located',
                not probs3 and out3 == "const s16 off[][4] = { [A] = { 0, 0 }, [B] = { 0, 0, 0, 0 } };\n" and
                D.row_lines(rows3['d']) == ['arm9/src/z.c:off\tmain\t02000008\t02000018\tu16'])
    ok &= check('C: field designators are values in order', D.c_tokens('{ .a = 3, .b = { .c = 0x10 } }') is not None and
                [v for _, _, v in D.c_tokens('{ .a = 3, .b = { .c = 0x10 } }')] == [3, 16])
    ok &= check('C: hex digits are not floats', D.c_tokens('{ 0x1F, 0x2F }') is not None and D.c_tokens('{ 1.5f }') is None)
    # Diamond-only blob: no Pearl row; Pearl-only blob: a Pearl row
    d_img = bytearray(0x40)
    d_img[0:8] = bytes(range(1, 9))
    p_img = bytearray(0x40)
    p_img[0x20:0x28] = bytes(range(11, 19))
    rr = {'d': FakeRom(bytes(d_img)), 'p': FakeRom(bytes(p_img)), 'CPUE': None}
    ok &= check('locate: Diamond only', D.locate(rr, 'arm9/asm/a.s', bytes(range(1, 9)), b'\1' * 8) == {'d': (-1, 0x02000000)})
    ok &= check('locate: Pearl only', D.locate(rr, 'arm9/asm/a.s', bytes(range(11, 19)), b'\1' * 8) == {'p': (-1, 0x02000020)})
    ok &= check('row_lines: module names', D.row_lines([('n', (-2, 0x2380000), 4, 'u8'), ('m', (5, 0x1000), 2, 'u16', 'CPUE')]) ==
                ['n\tarm7\t02380000\t02380004\tu8', 'm\tov005\t00001000\t00001002\tu16\tCPUE'])
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
