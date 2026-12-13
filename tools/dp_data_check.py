#!/usr/bin/env python3
"""dp_data_check.py: no data of another game in dp.o (Diamond and Pearl's module, docs/dp.md).

Most of the D/P C is the later games' source cut into pieces, so a piece can bring Platinum's table along: the game then reads the
wrong numbers, or nobody reads it and a package carries bytes that the D/P ROMs cannot fill (tools/port_romfill.py,
tools/release_check.sh). This reads the linked dp.o and looks each 8 bytes of its data (between two pointers) up in Diamond's and Pearl's
modules. A run of 12 or more bytes that is in neither, but is in Platinum's, HeartGold's or Black's, fails: the whole table, or
the one row of it that the later game changed.

    python3 tools/dp_data_check.py build/port/linux-dp/dp.o --roms orig [--allow tools/dp_data_allow.txt] [--list FILE]

--list FILE: every item with bytes that are not in the D/P ROMs (the port's own constants too): name, section, offset, bytes, where
else they are. Data with no symbol (a function's own tables) has the name of the function that uses it, `func()+N`: its N-th.
The allow file: one item per line, `name  reason`; an allowed item that is gone or fine is named, not an error.
Without the two D/P ROMs (or numpy) it has nothing to compare with and says so (exit 77, a meson skip); the other ROMs are optional.
`meson test dp_data` runs it on the build's dp.o (some seconds).
"""
import argparse
import bisect
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
try:
    import numpy as np
except ImportError:
    print('dp_data_check: no numpy here: nothing compared')
    sys.exit(77)
import rom_modules     # noqa: E402

MIN = 8          # a shorter piece says nothing (small numbers are everywhere)
MIN_FOREIGN = 12  # the length from which a piece found in another game is that game's data
OTHERS = (('platinum', 'plat'), ('heartgold', 'hg'), ('black', 'b'))


def elf_items(d):
    """[(name, section, bytes, [(offset, size) of its pointer slots], offset)] of the data symbols of a relocatable or linked 64-bit ELF; the bytes of a
    section that no symbol has: see --list."""
    if d[:5] != b'\x7fELF\x02':
        raise ValueError('not a 64-bit ELF')
    shoff = struct.unpack_from('<Q', d, 0x28)[0]
    n, strx = struct.unpack_from('<HH', d, 0x3C)
    sh = [struct.unpack_from('<IIQQQQIIQQ', d, shoff + 64 * i) for i in range(n)]

    def text(tab, off):
        a = sh[tab][4] + off
        return d[a:d.index(b'\0', a)].decode(errors='replace')
    keep, slots, syms, funcs, uses = {}, {}, {}, {}, {}
    for i, s in enumerate(sh):
        if s[1] in (1, 14, 15) and s[2] & 2 and not s[2] & 4 and s[5]:     # bytes that are loaded, no code
            name = text(strx, s[0])
            # (.rodata.cst*: numbers the compiler pooled for the code, next to each other by chance; .bwhro: the port's own)
            if not re.match(r'\.(eh_frame|gcc_except|note|init_array|fini_array|comment|debug|rodata\.cst|bwhro)', name):
                keep[i] = name
    tab = next(s for s in sh if s[1] == 2)
    for o in range(tab[4], tab[4] + tab[5], 24):
        nm, info, _, x, v, sz = struct.unpack_from('<IBBHQQ', d, o)
        if info & 15 == 2:
            funcs.setdefault(x, []).append((v, text(tab[6], nm)))
    for f in funcs.values():
        f.sort()
    for s in sh:
        if s[1] == 4 and s[7] in funcs:      # the code's references to data without a symbol: who uses it
            for o in range(s[4], s[4] + s[5], 24):
                r, info, add = struct.unpack_from('<QQq', d, o)
                x = struct.unpack_from('<IBBHQQ', d, tab[4] + 24 * (info >> 32))
                if x[1] & 15 == 3 and x[3] in keep:
                    f = funcs[s[7]]
                    k = bisect.bisect_right(f, (r, '\x7f')) - 1
                    uses.setdefault(x[3], {}).setdefault(x[4] + add + (4 if info & 0xffffffff in (2, 4) else 0), f[k][1])
        if s[1] == 4 and s[7] in keep:
            at = slots.setdefault(s[7], [])
            for o in range(s[4], s[4] + s[5], 24):
                r, info, _ = struct.unpack_from('<QQq', d, o)
                at.append((r, 4 if info & 0xffffffff in (2, 4, 9, 10, 11) else 8))
        elif s[1] == 2:
            for o in range(s[4], s[4] + s[5], 24):
                nm, info, _, x, v, sz = struct.unpack_from('<IBBHQQ', d, o)
                if x in keep and info & 15 in (0, 1) and sz:
                    syms.setdefault(x, {}).setdefault(v, (sz, text(s[6], nm)))
    out = []
    for i, sec in sorted(keep.items()):
        data = d[sh[i][4]:sh[i][4] + sh[i][5]]
        rel = sorted(slots.get(i, []))
        pos = 0
        spans = []
        refs = sorted((o, f) for o, f in uses.get(i, {}).items())
        count = {}

        def loose(a, b):     # bytes no symbol has: cut where the code points into them
            cuts = [(o, f) for o, f in refs if a <= o < b]
            if not cuts or cuts[0][0] > a:
                cuts.insert(0, (a, ''))
            for (o, f), (e, _) in zip(cuts, cuts[1:] + [(b, '')]):
                count[f] = count.get(f, 0) + 1
                spans.append((o, e, '%s()+%d' % (f, count[f]) if f else '%s+%#x' % (sec, o)))
        for v, (sz, nm) in sorted(syms.get(i, {}).items()):
            v -= sh[i][3]
            if v > pos:
                loose(pos, v)
            if v + sz > pos:
                spans.append((max(v, pos), min(v + sz, len(data)), nm))
                pos = v + sz
        if pos < len(data):
            loose(pos, len(data))
        k = 0
        for a, b, nm in sorted(spans):
            while k < len(rel) and rel[k][0] + rel[k][1] <= a:
                k += 1
            mine = []
            j = k
            while j < len(rel) and rel[j][0] < b:
                mine.append((rel[j][0] - a, rel[j][1]))
                j += 1
            out.append((nm, sec, data[a:b], mine, a))
    return out


def pieces(data, slots, strings=False):
    """[(offset, bytes)]: the runs of data between pointer slots, outer zeros cut, split at 16 or more zeros (strings: at each end of string)."""
    runs, p = [], 0
    for o, n in slots + [(len(data), 0)]:
        if o > p:
            runs.append((p, data[p:o]))
        p = max(p, o + n)
    out = []
    for at, r in runs:
        cuts = [(0, 0)] + [m.span() for m in re.finditer(rb'\0+' if strings else rb'\0{16,}', r)] + [(len(r), 0)]
        for (_, a), (b, _) in zip(cuts, cuts[1:]):
            q = r[a:b].rstrip(b'\0')
            lead = len(q) - len(q.lstrip(b'\0'))
            if q:
                out.append((at + a + lead, q[lead:]))
    return out


def plain(p):
    """A run that says nothing: one or two byte values, or a ramp."""
    return len(set(p)) <= 2 or len({(b - a) & 255 for a, b in zip(p, p[1:])}) == 1


def grams(b):
    """The 8 bytes at each place of b, as numbers."""
    a = np.frombuffer(b, np.uint8)
    out = np.zeros(max(0, len(a) - MIN + 1), np.uint64)
    for k in range(MIN if len(out) else 0):
        out |= a[k:k + len(out)].astype(np.uint64) << np.uint64(8 * k)
    return out


class Game:
    """The code and data of a game as the DS loads it, for looking pieces up."""

    def __init__(self, path=None, data=b''):
        if path:
            rom = open(path, 'rb').read()
            data = (b'\xfe\x01' * 8).join([rom_modules.arm9(rom)] + [m for _, m in rom_modules.overlays(rom)])
        self.buf = data
        self.grams = np.unique(grams(data))

    def here(self, g):
        """For each of the numbers: the game has those 8 bytes somewhere."""
        k = np.minimum(np.searchsorted(self.grams, g), len(self.grams) - 1)
        return self.grams[k] == g


def runs(flags):
    """[(start, end)] of the bytes covered by the 8-byte windows whose flag is set."""
    out = []
    for k in np.flatnonzero(flags):
        if out and out[-1][1] >= k + MIN - 1:
            out[-1][1] = int(k) + MIN
        else:
            out.append([int(k), int(k) + MIN])
    return out


def check(items, own, others):
    """[(name, section, offset, bytes in no 8-byte run of the D/P ROMs, {other game: bytes of its runs})]"""
    out = []
    for nm, sec, data, slots, off in items:
        own_bytes, where = 0, {}
        for at, p in pieces(data, slots, '.str' in sec):
            if len(p) < MIN or plain(p):
                continue
            g = grams(p)
            absent = ~(own[0].here(g) | own[1].here(g))
            if not absent.any():
                continue
            cov = np.zeros(len(p), bool)
            for k in np.flatnonzero(~absent):
                cov[k:k + MIN] = True
            own_bytes += len(p) - int(cov.sum())
            for n, other in others:
                cov[:] = False
                for a, b in runs(absent & other.here(g)):
                    if b - a >= MIN_FOREIGN and not plain(p[a:b]) and other.buf.find(p[a:b]) >= 0:
                        cov[a:b] = True
                if cov.any():
                    where[n] = where.get(n, 0) + int(cov.sum())
        if own_bytes or where:
            out.append((nm, sec, off, own_bytes, where))
    return out


def read_allow(path):
    out = {}
    for line in open(path):
        line = line.split('#')[0].strip()
        if line:
            nm, _, why = line.partition(' ')
            out[nm] = why.strip()
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('object')
    ap.add_argument('--roms', default='orig')
    ap.add_argument('--allow')
    ap.add_argument('--list')
    a = ap.parse_args(argv)
    rom = lambda t: os.path.join(a.roms, 'baserom_%s_us.nds' % t)   # noqa: E731
    if not (os.path.exists(rom('d')) and os.path.exists(rom('p'))):
        print('dp_data_check: no D/P ROMs in %s: nothing compared' % a.roms)
        return 77
    items = elf_items(open(a.object, 'rb').read())
    own = [Game(rom('d')), Game(rom('p'))]
    others = [(n, Game(rom(t))) for n, t in OTHERS if os.path.exists(rom(t))]
    rows = check(items, own, others)
    allow = read_allow(a.allow) if a.allow else {}
    if a.list:
        with open(a.list, 'w') as f:
            for nm, sec, off, n, where in rows:
                f.write('%s\t%s\t%#x\t%d\t%s\n' % (nm, sec, off, n, ' '.join('%s:%d' % w for w in where.items()) or '-'))
    bad = [r for r in rows if r[4] and r[0] not in allow]
    for nm, sec, off, n, where in bad:
        print('%s (%s+%#x): bytes that are in no D/P ROM, but in %s' %
              (nm, sec, off, ', '.join('%s (%d)' % w for w in where.items())))
    for nm in sorted(set(allow) - {r[0] for r in rows if r[4]}):
        print('note: the allow row %s is not needed' % nm)
    print('dp_data_check: %d items, %d with bytes of their own, %d with another game\'s data%s' %
          (len(items), len(rows) - len(bad), len(bad), '' if others else ' (no other ROM here: not looked for)'))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
