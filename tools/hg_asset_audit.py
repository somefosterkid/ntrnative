#!/usr/bin/env python3
"""tools/hg_asset_audit.py: classify every PORT_AssetAdd row of port/asmdata/hg_rom_assets.c against the compiled bytes.

For each row (a game, a label's data range) it compares the bytes the build holds at the row's symbol (the exe's .data, read
with pyelftools, before the start-up fill) with the ROM bytes at the row's source (port/assets_<g>.tsv):

  a  blank      the compiled bytes are all zero: the fill is what gives the table its data
  b  same       every non-zero compiled byte equals the ROM byte (the fill only rewrites what is there, or fills the zeros
                that tools/hg_assets.py blanked around symbolic constants)
  c  CHANGES    some non-zero compiled byte differs from the ROM's: the fill overwrites real compiled data (suspect)
  n  no symbol  the symbol is not in the executable

and how the row was found: 'named' (the label's own address, or +offset) or 'search' (a byte search found a place).

    python3 tools/hg_asset_audit.py [--exe build/port/linux-hgss-cov/bwport] [--tsv OUT] [--game hg|ss]
"""
import argparse, collections, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TREE = 'third_party/pokeheartgold'
REG = TREE + '/port/asmdata/hg_rom_assets.c'
GAMES = {'IPKE': ('hg', 'orig/baserom_hg_us.nds'), 'IPGE': ('ss', 'orig/baserom_ss_us.nds')}
ROW = re.compile(r'PORT_AssetAdd\("(\w+)", "([^"]+)", \(void \*\)\((\w+) \+ (\d+)\), (\d+), "(\w+)"\)')


def read_rows(path):
    """[(game code, name, symbol, host offset, size)] of the registration file."""
    return [(m[1], m[2], m[3], int(m[4]), int(m[5])) for m in ROW.finditer(open(path, encoding='latin-1').read())]


def read_tsv(path):
    """{name: (module number or -1, start, end)}"""
    out = {}
    for line in open(path).read().splitlines()[1:]:
        f = line.split('\t')
        if len(f) >= 5:
            out[f[0]] = (-1 if f[1] == 'main' else int(f[1][2:]), int(f[2], 16), int(f[3], 16))
    return out


class Exe:
    """The compiled bytes of an ELF's symbols."""

    def __init__(self, path):
        from elftools.elf.elffile import ELFFile
        self.f = open(path, 'rb')
        elf = ELFFile(self.f)
        self.secs = [(s['sh_addr'], s['sh_size'], s['sh_offset'], s['sh_type'] != 'SHT_NOBITS')
                     for s in elf.iter_sections() if s['sh_addr'] and s['sh_flags'] & 2]
        self.syms = {}
        for s in elf.get_section_by_name('.symtab').iter_symbols():
            if s.name.startswith('hgasset_'):
                self.syms[s.name] = s['st_value']

    def read(self, sym, off, n):
        a = self.syms.get(sym)
        if a is None:
            return None
        a += off
        for base, size, fo, filed in self.secs:
            if base <= a and a + n <= base + size:
                if not filed:
                    return bytes(n)
                self.f.seek(fo + a - base)
                return self.f.read(n)
        return None


def rom_bytes(rom, mod, start, end):
    base, img = rom.mods.get(mod, (0, b''))
    return img[start - base:end - base] if start >= base and end - base <= len(img) else None


def how(name, mod, start):
    """'named': the row's address is the one in the label's name (plus the +offset of a split row)."""
    m = re.search(r':(?:ov(\d+)_)?(?:_)?([0-9A-Fa-f]{8})(?:\+(\d+))?$', name)
    if m and int(m[2], 16) + int(m[3] or 0) == start:
        return 'named'
    return 'search'


def audit(exe, roms, rows, tsv):
    out = []
    for code, name, sym, off, n in rows:
        g = GAMES[code][0]
        loc = tsv[g].get(name)
        comp = exe.read(sym, off, n)
        rb = rom_bytes(roms[g], *loc[:2], loc[1] + n) if loc else None
        if comp is None:
            cls = 'n'
        elif rb is None:
            cls = 'c'   # (a source outside its module)
        elif not any(comp):
            cls = 'a'
        elif all(c == 0 or c == r for c, r in zip(comp, rb)):
            cls = 'b'
        else:
            cls = 'c'
        bad = sum(1 for c, r in zip(comp or b'', rb or b'') if c and c != r)
        out.append((g, name, cls, how(name, *loc[:2]) if loc else '-', n, bad,
                    '%s %08x' % ('main' if loc[0] == -1 else 'ov%d' % loc[0], loc[1]) if loc else '-'))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--exe', default='build/port/linux-hgss-cov/bwport')
    ap.add_argument('--tsv', help='write the rows here')
    ap.add_argument('--game', choices=('hg', 'ss'))
    ap.add_argument('--reg', default=os.path.join(ROOT, REG))
    ap.add_argument('--tree', default=os.path.join(ROOT, TREE))
    a = ap.parse_args()
    import hg_assets
    roms = hg_assets.load_roms()
    tsv = {g: read_tsv(os.path.join(a.tree, 'port/assets_%s.tsv' % g)) for g in ('hg', 'ss')}
    res = audit(Exe(os.path.join(ROOT, a.exe)), roms, read_rows(a.reg), tsv)
    if a.game:
        res = [r for r in res if r[0] == a.game]
    if a.tsv:
        with open(a.tsv, 'w') as f:
            f.write('game\tname\tclass\tfound\tsize\tbadbytes\tsource\n')
            f.writelines('\t'.join(map(str, r)) + '\n' for r in res)
    cnt = collections.Counter((r[0], r[2], r[3]) for r in res)
    for k in sorted(cnt):
        print('%s class %s %-6s %5d' % (*k, cnt[k]))
    print('rows', len(res))
    return sum(1 for r in res if r[2] in ('c', 'n'))


if __name__ == '__main__':
    sys.exit(1 if main() else 0)
