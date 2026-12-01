#!/usr/bin/env python3
"""Tests for tools/hg_asset_audit.py (no ROM, no executable): the row reader, the compiled-versus-ROM classes and the
'named' / 'search' split.

    python3 tools/hg_asset_audit_tests.py        # prints "ok" per test, exits 1 on a failure
"""
import os
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hg_asset_audit as A  # noqa: E402
import hg_assets as H  # noqa: E402


def check(name, cond):
    print(("ok   " if cond else "FAIL ") + name)
    return cond


class FakeRom(H.Rom):
    def __init__(self, mods):
        self.mods = mods


class FakeExe:
    def __init__(self, mem):
        self.mem = mem

    def read(self, sym, off, n):
        b = self.mem.get(sym)
        return None if b is None else b[off:off + n]


def tests():
    ok = True
    with tempfile.TemporaryDirectory() as d:
        p = os.path.join(d, 'r.c')
        open(p, 'w').write('    PORT_AssetAdd("IPKE", "asm/a.s:ov1_02000004", (void *)(hgasset_x + 2), 4, "u8");\n')
        ok &= check("rows: game, name, symbol, offset, size", A.read_rows(p) == [('IPKE', 'asm/a.s:ov1_02000004', 'hgasset_x', 2, 4)])
        p = os.path.join(d, 't.tsv')
        open(p, 'w').write(H.HEAD + '\nasm/a.s:s\tmain\t02000004\t02000008\tu8\nasm/a.s:o\tov003\t02200000\t02200002\tu8\n')
        ok &= check("tsv: module numbers", A.read_tsv(p) == {'asm/a.s:s': (-1, 0x02000004, 0x02000008), 'asm/a.s:o': (3, 0x02200000, 0x02200002)})
    rom = FakeRom({-1: (0x02000000, bytes(range(16)))})
    names = ['asm/a.s:blank', 'asm/a.s:same', 'asm/a.s:diff', 'asm/a.s:missing', 'asm/a.s:_02000008']
    tsv = {g: {n: (-1, 0x02000004, 0x02000008) for n in names} for g in ('hg', 'ss')}
    tsv['hg']['asm/a.s:_02000008'] = (-1, 0x02000008, 0x0200000c)
    exe = FakeExe({'blank': bytes(4), 'same': b'\x04\0\x06\0', 'diff': b'\x04\x05\x06\x09', 's5': bytes(4)})
    rows = [('IPKE', names[0], 'blank', 0, 4), ('IPKE', names[1], 'same', 0, 4), ('IPKE', names[2], 'diff', 0, 4),
            ('IPKE', names[3], 'gone', 0, 4), ('IPKE', names[4], 's5', 0, 4)]
    res = A.audit(exe, {'hg': rom, 'ss': rom}, rows, tsv)
    ok &= check("classes: blank a, same b (zeros around constants), changed c, no symbol n",
                [r[2] for r in res] == ['a', 'b', 'c', 'n', 'a'] and res[2][5] == 1)
    ok &= check("how: the name's address is 'named', else 'search'", [r[3] for r in res] == ['search'] * 4 + ['named'])
    return ok


if __name__ == "__main__":
    sys.exit(0 if tests() else 1)
