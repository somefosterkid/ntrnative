#!/usr/bin/env python3
"""tools/dp_package.py: reads the D/P decomp's handover tables for tools/dp_repin.py, tools/dp_vendor.py, tools/pokedp_gen.py
and tools/pokedp_cc.py. Columns are read BY HEADER NAME: a missing one is a clear error naming the file and the header it has,
never a silently shifted column.

Layout: PACKAGE_DIR (its name is the decomp commit) holds tree/ (or export/), the decomp's whole tree, with the tables in its
port/ directory. The vendored tree (third_party/pokediamond) and the working copy (build/pokediamond) keep the same port/
tables, cut to the game's rows, so the same class reads them: Package('third_party/pokediamond').

  port/files.tsv     one row per C file the ROM links: stem, class (pret: pret's own C; plat, dp, notwin, hg, bw, bw2: a piece cut
                     from another decomp's C or written against its headers), src (the path in the tree), asm_unit (the assembly
                     file it replaces: its overlay), flagset, names_header (the piece's link names, -included), shadows
  port/flagsets.tsv  id; I, i, ir (include dirs in order, from the tree's root), D (defines; {GAME} is DIAMOND or PEARL)
  port/store.tsv, nostub_asm.tsv, stubs.tsv, hostcheck.tsv, ifdefs.tsv   the other tables (the checks and the summary)

game_row() says which rows are the game's: the SDK, NitroSystem, the C library, the online libraries and their pieces are
libntr's, lib/nnsys's and the stubs' on the PC.
"""
import os, re

FILES_COLS = ['stem', 'class', 'src', 'asm_unit', 'flagset', 'names_header']
FLAG_COLS = ['id', 'I', 'i', 'ir', 'D']
TABLES = ['store.tsv', 'nostub_asm.tsv', 'stubs.tsv', 'hostcheck.tsv', 'ifdefs.tsv']
TREES = ('tree', 'export', '.')
# a piece of a library, by its stem (the piece's name starts with the path of the file it was cut from)
LIB_STEM = re.compile(r'subprojects|_lib_(?:msl|dwc|dwcutil|dwcutilui|nitrowifi|nnsys|nitro|libCPS|crypto)_|^ntrtwl|^libCPS'
                      r'|^tdata_(?:CPS|NNS|SOC|CTRDG)|dwcutil')
LIB_DIR = re.compile(r'(?:^|/)subprojects(?:/|$)|mwccarm|^arm[79]/lib(?:/|$)|^plat/bw2?/lib/(?!gfl)|^include/nitro(?:/|$)')
# the compiler's and the SDK's own defines: the port's line has libntr's
LIB_DEF = re.compile(r'^(?:SDK_|_NITRO|NNS_FINALROM|_MSL_|SP1P3)')
OVERLAY = re.compile(r'^arm9/overlays/(\d+)/')
ONLINE_OVERLAYS = {4, 13}   # the Wi-Fi library and its settings screen: the stubs' (port/game)


class PackageError(Exception):
    pass


def read_tsv(path, required=()):
    """[{column: value}] of a TSV with a header line (blank lines and # lines skipped)."""
    try:
        text = open(path, encoding='utf-8', errors='replace').read()
    except OSError as e:
        raise PackageError('%s: %s' % (path, e.strerror))
    lines = [ln for ln in text.split('\n') if ln.strip() and not ln.startswith('#')]
    if not lines:
        raise PackageError('%s: empty (no header line)' % path)
    head = [h.strip() for h in lines[0].split('\t')]
    miss = [c for c in required if c not in head]
    if miss:
        raise PackageError('%s: missing column %s (its header: %s)' % (path, ', '.join(miss), ' '.join(head)))
    rows = []
    for ln in lines[1:]:
        cells = ln.split('\t')
        rows.append({h: (cells[i].strip() if i < len(cells) else '') for i, h in enumerate(head)})
    return rows


def overlay_of(asm_unit):
    """The overlay number of a row's assembly file, or None (arm9 itself)."""
    m = OVERLAY.match(asm_unit)
    return int(m.group(1)) if m else None


def game_row(r):
    """Whether a files.tsv row is the game's own C (not a library's, libntr and lib/nnsys have those)."""
    return not (LIB_STEM.search(r['stem']) or r['src'].startswith(('arm9/lib/', 'arm7/')) or
                overlay_of(r['asm_unit']) in ONLINE_OVERLAYS)


def export_dir(pkg):
    for n in TREES:
        d = os.path.normpath(os.path.join(pkg, n))
        if os.path.isfile(os.path.join(d, 'port/files.tsv')):
            return d
    raise PackageError('%s: no tree/port/files.tsv' % pkg)


class Package:
    def __init__(self, path):
        self.path = os.path.abspath(path)
        self.export = export_dir(self.path)
        name = os.path.basename(self.path)
        self.name = os.path.basename(os.path.dirname(self.path)) if name in TREES else name
        self.tabdir = os.path.join(self.export, 'port')
        self.files = read_tsv(os.path.join(self.tabdir, 'files.tsv'), FILES_COLS)
        self.flags = {r['id']: r for r in read_tsv(os.path.join(self.tabdir, 'flagsets.tsv'), FLAG_COLS)}
        self.tables, self.missing = {}, []
        for t in TABLES:
            if os.path.exists(os.path.join(self.tabdir, t)):
                self.tables[t] = read_tsv(os.path.join(self.tabdir, t))
            else:
                self.missing.append(t)

    def flagset(self, fid):
        """(include dirs, defines) of a flag set without the SDK's, the compiler's and the libraries' own."""
        f = self.flags[fid]
        inc = []
        for d in (f['i'] + ' ' + f['I'] + ' ' + f['ir']).split():
            d = os.path.normpath(d)
            if not LIB_DIR.search(d) and d != 'include-mw' and d not in inc:
                inc.append(d)
        return inc, [d for d in f['D'].split() if not LIB_DEF.match(d)]

    def units(self):
        """[{file, stem, class, overlay, include [..], define [..], names}] for the game's C files, in file order."""
        out, sets = [], {}
        for r in self.files:
            if not game_row(r):
                continue
            if r['flagset'] not in sets:
                if r['flagset'] not in self.flags:
                    raise PackageError('files.tsv: %s: no flag set %s' % (r['src'], r['flagset']))
                sets[r['flagset']] = self.flagset(r['flagset'])
            inc, dfn = sets[r['flagset']]
            out.append({'file': r['src'], 'stem': r['stem'], 'class': r['class'], 'overlay': overlay_of(r['asm_unit']),
                        'include': inc, 'define': dfn, 'names': r['names_header']})
        return out

    def check(self, tree=None):
        """Problems as strings: game rows whose file or names header is not in the tree, a file twice (the tree defaults to
        the package's)."""
        tree = tree or self.export
        bad, seen = [], set()
        for u in self.units():
            if u['file'] in seen:
                bad.append('files.tsv: %s twice' % u['file'])
            seen.add(u['file'])
            if not os.path.isfile(os.path.join(tree, u['file'])):
                bad.append('files.tsv: %s is not in the tree' % u['file'])
            if u['names'] and not os.path.isfile(os.path.join(tree, u['names'])):
                bad.append('files.tsv: %s: names header %s is not in the tree' % (u['file'], u['names']))
        return bad
