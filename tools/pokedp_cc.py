#!/usr/bin/env python3
"""tools/pokedp_cc.py: compile Diamond/Pearl's C (the working copy build/pokediamond, tools/pokedp_gen.py, made first) as
64-bit host C with the port's line for a game file (libntr's and lib/nnsys's headers and defines, from build/port/linux's
compile_commands.json), per game (Diamond, Pearl), and classify the failures. The pattern is tools/pokehg_cc.py's (shared
code: tools/pokegen4.py), with the per-unit result cache of tools/hg_unitcache.py (syntax-only runs: a unit whose
command line and every file it reads are unchanged is not compiled again).

  python3 tools/pokedp_cc.py [--package DIR] [--games D|P|DP] [--out DIR] [--obj] [--class C] [--sample N] [FILES...]

The table of units is the working copy's own port/files.tsv and flagsets.tsv (the decomp's handover tables cut to the game's
rows, tools/dp_package.py; --package DIR reads another package's): per file the class, the include dirs, the defines and the
names header. The port adds its own dirs and port_dp.h before them. A file has one line for both games: Diamond's (the
version is a value on the PC, as HeartGold's and SoulSilver's); --games P or DP compiles with -DPEARL too.
wrappers() writes gen/u/<stem>.c per piece (the names header, then the source), so every unit with the same dirs and defines
(a group, groups()) has the same command line: port/meson.build's static libraries. --obj compiles to objects (no cache).
Per-file logs in DIR/log/<game>/, DIR/table.tsv (file class game rc cause), DIR/summary.txt (numbers per class, top causes).
Default DIR: build/pokedp_cc.
"""
import argparse, collections, functools, glob, multiprocessing, os, re, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pokegen4 as G4  # noqa: E402
import hg_unitcache as UC  # noqa: E402

ROOT = G4.ROOT
DP = os.path.join(ROOT, 'build/pokediamond')   # tools/pokedp_gen.py's WORK
GAMES = {'D': 'DIAMOND', 'P': 'PEARL'}
ONLINE = ['-idirafter', os.path.join(ROOT, 'lib/dwc/include'), '-idirafter', os.path.join(ROOT, 'lib/dwc/include/dwc'),
          '-idirafter', os.path.join(ROOT, 'lib/nitrowifi/include')]


def units(dp=DP, pkg=None):
    """The working copy's units (dp_package's), each with `src`: the file the compiler is given (a piece's wrapper)."""
    import dp_package
    out = (pkg or dp_package.Package(dp)).units()
    pro = {r[0] for r in protos_rows()} | set(extra_symrens())
    for u in out:
        u['src'] = 'gen/u/%s.c' % u['stem'] if u['names'] or u['file'] in pro else u['file']
    return out


def extra_symrens():
    """port/dp_symrens.tsv: {unit: 'A=B C=D'}, the renames a piece needs that its names header lacks."""
    p = os.path.join(ROOT, 'port/dp_symrens.tsv')
    return dict(ln.rstrip('\n').split('\t') for ln in open(p) if '\t' in ln and not ln.startswith('#')) if os.path.exists(p) else {}


def data_names():
    """port/dp_data_names.tsv: [(alias, target, unit or '')]: the link names (dp_<piece>_<x> for a piece's static, or a Platinum name
    no names header maps) of the D/P data; unit: the data piece in C that defines target, else it is an assembly label (pokedp_asm)."""
    p = os.path.join(ROOT, 'port/dp_data_names.tsv')
    rows = [ln.rstrip('\n').split('\t') + [''] for ln in open(p) if '\t' in ln and not ln.startswith('#')] if os.path.exists(p) else []
    return [tuple(r[:3]) for r in rows]


def protos_rows():
    """port/dp_protos.tsv (tools/pokedp_protos.py): [(unit, the prototype of a function it calls undeclared)]."""
    p = os.path.join(ROOT, 'port/dp_protos.tsv')
    return [tuple(ln.rstrip('\n').split('\t')) for ln in open(p) if '\t' in ln and not ln.startswith('#')] \
        if os.path.exists(p) else []


def group_args(u, game='D', dp=DP):
    """The include dirs and defines of a unit's group, without the port's line for a game file (base_args) before them.
    Returns (before, after): the port's dirs that come first, and the tree's own."""
    pret = u['class'] in ('pret', 'bw', 'bw2')   # (not Platinum's headers: the port's for Platinum come last)
    a = ['-I' + os.path.join(ROOT, 'port/include_dp')]
    if not pret:
        a += ['-I' + os.path.join(ROOT, 'port/include_plat')]
    a += ['-I' + os.path.join(ROOT, 'port/include_gen4')]
    b = ['-I' + os.path.join(dp, d) for d in u['include']]
    b += ['-I' + os.path.join(dp, 'gen')] + ([] if pret else ['-DBWPORT_DP_PLAT'])
    b += ['-D' + d.replace('{GAME}', GAMES[game]) for d in u['define']]
    if '-D' + GAMES[game] not in b:
        b += ['-D' + GAMES[game]]
    if u['class'] == 'pret':
        b += ['-DNONMATCHING']   # the C of the four functions pret has as asm (scrcmd.c, unk_0202F150.c, ov59_Intro.c)
    b += ['-fsigned-char', '-idirafter', os.path.join(ROOT, 'port/include')]
    if pret:
        b += ['-idirafter', os.path.join(ROOT, 'port/include_plat')]
    return a, b + ONLINE + ['-idirafter', os.path.join(dp, 'gen/sdk'), '-include', 'port_dp.h']


def excluded():
    """port/dp_exclude.txt's units (path in the tree, then the reason)."""
    p = os.path.join(ROOT, 'port/dp_exclude.txt')
    return {ln.split()[0] for ln in open(p) if ln.strip() and not ln.startswith('#')} if os.path.exists(p) else set()


HOST_MAIN = ['port/game/game_table.c', 'port/game/dp_online.c']
HOST_PLAT = ['port/game/route_gen4.c', 'port/game/save_gen4.c', 'port/game/speed_gen4.c', 'port/game/speed_gen4_spd3.c', 'port/game/wide_pt.c']   # (on the headers of the Platinum pieces)


def meson(gen, dp=DP, gnu_tag=None):
    """port/meson.build's static libraries, one line each (tabs between the fields, \\x1f between the items of a list):
    before G ARGS / after G ARGS (flag set G's dirs before and after the port's line), pret G (pret's own C's set), then main NAME G SOURCES and
    ovl NAME G SOURCES in link order. Writes the overlay markers and the DS overlay table into gen (port_overlays.py). gnu_tag: the
    markers' sections on the PC (.dpovldata, .dpovlbss: port/machine/gnu_ovl_section.h); None on Apple, where they are ld64's
    __DATA,__ovldata / __ovlbss as every game's (port/machine/macos_ovl_section.h)."""
    import port_overlays as PO
    skip = excluded()
    us = units(dp)
    gs = groups(us)
    gid = {u['file']: i for i, (_, l) in enumerate(gs) for u in l}
    pret = next(i for i, (_, l) in enumerate(gs) if l[0]['class'] == 'pret')
    # the port's own files read D/P's structs: the set that has plat/build_dp's headers before Platinum's
    ours = next(i for i, (k, _) in enumerate(gs) if set(k[1]) == set(gs[0][0][1]) | {'plat/build_dp'} and k[2] == gs[0][0][2])
    if PO.DP_ROMS['d'].exists():
        with open(PO.DP_ROMS['d'], 'rb') as f:   # (Pearl's overlay table is the same: --dp --check)
            tab = PO.rom_table(f)[0]
    else:   # no ROM in orig/: the layout is zeros, the player's ROM gives it at start (as HeartGold's)
        tab = [o[:4] for o in PO.dp_overlays('d', root=dp, no_rom=True)[0]]
    PO.macho_files([(t[0], t[1], t[2], t[3], []) for t in tab], gen, gnu_tag)
    out = ['pret\t%d' % pret]
    for i, (_, l) in enumerate(gs):
        before, after = group_args(l[0], 'D', dp)
        out += ['before\t%d\t%s' % (i, '\x1f'.join(before)), 'after\t%d\t%s' % (i, '\x1f'.join(after))]

    def libs(kind, name, l, first=()):
        by = collections.defaultdict(list)
        for u in l:
            if u['file'] not in skip:
                by[gid[u['file']]].append(os.path.join(dp, u['src']))
        for n, g in enumerate(sorted(by) or [0]):
            out.append('%s\t%s_s%d\t%d\t%s' % (kind, name, g, g, '\x1f'.join((list(first) if n == 0 else []) + by[g])))

    libs('main', 'dp_main', [u for u in us if u['overlay'] is None])
    out.append('main\tdp_host\t%d\t%s' % (pret, '\x1f'.join([os.path.join(ROOT, f) for f in HOST_MAIN] + [os.path.join(gen, 'ovltab.c')])))
    store = [f for f in sorted(glob.glob(os.path.join(ROOT, 'port/game/dp_store/*.c'))) if os.path.relpath(f, ROOT) not in skip]
    if store:
        out.append('main\tdp_store\t%d\t%s' % (ours, '\x1f'.join(store)))
    out.append('main\tdp_port\t%d\t%s' % (ours, '\x1f'.join(os.path.join(ROOT, f) for f in HOST_PLAT)))
    for t in tab:
        libs('ovl', 'dp_ov%03d' % t[0], [u for u in us if u['overlay'] == t[0]], [os.path.join(gen, 'ovlmark%03d.c' % t[0])])
    out.append('ovl\tdp_ovend\t0\t%s' % os.path.join(gen, 'ovlmark%03d.c' % len(tab)))
    return out


def unit_args(u, game, dp=DP, base=None):
    """One unit's clang line for a game ('D' or 'P')."""
    before, after = group_args(u, game, dp)
    return before + (base if base is not None else G4.base_args()) + after + G4.DIAG


def groups(us):
    """[(key, [unit])]: the units with one command line, biggest group first."""
    by = {}
    for u in us:
        by.setdefault((u['class'] in ('pret', 'bw', 'bw2'), tuple(u['include']), tuple(u['define'])), []).append(u)
    return sorted(by.items(), key=lambda kv: -len(kv[1]))


SYMREN = re.compile(r'/\* symren: (.*?) \*/')


def symrens(names):
    """The object-file renames a piece's names header lists in a comment (`symren: A=B C=D`: the DS build renames the symbols
    after the compile, where a #define would clash with a header's declaration) as [(C name, link name)] for pragmas (extnames):
    the compiler does the same."""
    with open(names, errors='replace') as f:
        return [tuple(x.split('=')) for l in SYMREN.findall(f.read()) for x in l.replace(',', ' ').split()]


def extnames(pairs):
    """`#pragma redefine_extname` for [(C name, link name)]. The pragma's name is the object's symbol as written (as an asm
    label's), so on Apple it carries Mach-O's leading underscore: without it the call went to a name no C defines (FX_Atan)."""
    one = lambda pre: ''.join('#pragma redefine_extname %s %s%s\n' % (c, pre, n) for c, n in pairs)
    return '#ifdef __APPLE__\n%s#else\n%s#endif\n' % (one('_'), one('')) if pairs else ''


# the types that pokediamond-zzport.patch gives the machine-drafted pieces' fields, in files that do not include their headers
DRAFTED = 'plat/split/plat_notwin__'
TYPES = ''.join('typedef struct %s %s;\n' % t for t in (
    ('BattleContext', 'BattleContext'), ('BattleSystem', 'BattleSystem'), ('BgConfig', 'BgConfig'),
    ('EggHatchParticleSystem', 'EggHatchParticleSystem'), ('Menu', 'Menu'), ('MysteryGift', 'MysteryGift'),
    ('TVBroadcast', 'TVBroadcast'), ('UnkStruct_ov83_0223D4CC_t', 'UnkStruct_ov83_0223D4CC')))


# (the D/P SDK's own spelling of an SDK function; a pragma, the drafted pieces declare it with another return type than libntr's)
PRAGMAS = [('G3X_ResetMtxStack_2', 'G3X_ResetMtxStack')]


def wrappers(dp=DP):
    """{path in the working copy: text} of the wrapper files: the prototypes of port/dp_protos.tsv, a piece's names header, the unit."""
    pro = collections.defaultdict(str)
    for f, p in protos_rows():
        pro[f] += p + '\n'
    ext = extra_symrens()
    ali = collections.defaultdict(str)   # (a data piece's own alias of its definition under the name another piece's extern asks for)
    for a, t, unit in data_names():
        if unit:   # (Apple: clang has no alias attribute on Darwin; the assembler's .set gives the name the same address)
            ali[unit] += ('#ifdef __APPLE__\n__asm__(".globl _%s\\n.set _%s, _%s\\n");\n#else\n'
                          'extern char %s __attribute__((alias("%s")));\n#endif\n' % (a, a, t, a, t))
    return {u['src']: extnames(PRAGMAS + (symrens(os.path.join(dp, u['names'])) if u['names'] else [])) +
            ''.join('#define %s %s\n' % tuple(x.split('=')) for x in ext.get(u['file'], '').split()) + pro[u['file']] + ('#include "../../%s"\n#include "port_dp_names.h"\n' % u['names'] if u['names'] else '') +
            (TYPES if u['file'].startswith(DRAFTED) else '') + '#include "../../%s"\n' % u['file'] + ali[u['file']] for u in units(dp) if u['src'] != u['file']}


def table(dp=DP, pkg=None, games='D', only=None, files=(), sample=0):
    """[(unit, game, args)]: the compile table. pkg: another dp_package.Package; sample: that many units per class."""
    base = G4.base_args()
    want = {os.path.abspath(f) for f in files}
    us = [u for u in units(dp, pkg) if not (only and u['class'] != only) and
          not (want and os.path.join(dp, u['file']) not in want)]
    if sample:
        by = collections.defaultdict(list)
        for u in us:
            by[u['class']].append(u)
        us = [u for v in by.values() for u in v[::max(1, len(v) // sample)]]
    return [(u, g, unit_args(u, g, dp, base)) for u in us for g in games]


def one(dp, out, obj, item):
    """(rel, class, game, rc, output, cached) of one table row."""
    u, g, args = item
    src = os.path.join(dp, u['src'])
    log = os.path.join(out, 'log', g, u['file'] + '.log')
    os.makedirs(os.path.dirname(log), exist_ok=True)
    key = hit = None
    if not obj:
        key = UC.unit_key('dpcc', 'dpcc1', args, src, dp, ROOT, defer=True)
        hit = UC.get('dpcc', key)
    if hit is not None:
        txt, rc, was = hit['out'].replace(UC.ROOTTAG, ROOT), hit['rc'], True
    else:
        cmd = ['clang'] + args + [src]
        if obj:
            o = os.path.join(out, 'obj', g, u['file'] + '.o')
            os.makedirs(os.path.dirname(o), exist_ok=True)
            cmd += ['-c', '-o', o]
        else:
            cmd += ['-fsyntax-only']
        dep = log + '.d' if (not obj and key is None and UC.cache_dir() is not None and not UC.skipped(src, ROOT)) else None
        r = subprocess.run(cmd + (['-MD', '-MF', dep] if dep else []), stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                           text=True, errors='replace', cwd=dp)
        txt, rc, was = r.stdout, r.returncode, False
        if dep:
            if rc in (0, 1) and 'fatal error' not in txt:
                key = UC.key_after(dep, 'dpcc', 'dpcc1', args, src, dp, ROOT)
            try:
                os.remove(dep)
            except OSError:
                pass
        if not obj and rc in (0, 1):
            UC.put('dpcc', key, {'rc': rc, 'out': UC.norm(txt, ROOT)})
    open(log, 'w').write(txt)
    return u['file'], u['class'], g, rc, txt, was


def cause(txt):
    """The failure's cause: the first error line's message, quotes and numbers folded (G4.norm)."""
    for ln in txt.splitlines():
        m = G4.DIAG_LINE.match(ln)
        if m and m.group(3) == 'error':
            return G4.norm(m.group(4))[:140]
    return 'other (no error line)' if txt.strip() else 'other (no output)'


def report(res, top=10):
    """(text, numbers): per class and game files ok / failed, the top causes by files, the cache hits."""
    by = collections.OrderedDict()
    for rel, cls, g, rc, txt, was in res:
        c = by.setdefault((cls, g), [0, 0])
        c[rc != 0] += 1
    s = ['units %d  ok %d  failed %d  (cache hits %d)' % (len(res), sum(r[3] == 0 for r in res),
                                                          sum(r[3] != 0 for r in res), sum(r[5] for r in res)), '',
         '%-8s %-5s %7s %7s %7s' % ('class', 'game', 'files', 'ok', 'failed')]
    for (cls, g), (ok, bad) in sorted(by.items()):
        s.append('%-8s %-5s %7d %7d %7d' % (cls, g, ok + bad, ok, bad))
    why = collections.Counter(cause(r[4]) for r in res if r[3] != 0)
    s += ['', 'top %d causes (files whose first error it is):' % top]
    s += ['%6d  %s' % (n, k) for k, n in why.most_common(top)]
    return '\n'.join(s) + '\n', {'by': {'%s/%s' % k: v for k, v in by.items()}, 'causes': why}


def compile_table(dp, rows, out, obj=False):
    os.makedirs(out, exist_ok=True)
    with multiprocessing.get_context('fork').Pool(int(os.environ.get('BW_JOBS', '8'))) as p:
        res = p.map(functools.partial(one, dp, out, obj), rows, chunksize=4)
    with open(os.path.join(out, 'table.tsv'), 'w') as f:
        f.write('file\tclass\tgame\trc\tcause\n')
        for rel, cls, g, rc, txt, was in res:
            f.write('%s\t%s\t%s\t%d\t%s\n' % (rel, cls, g, rc, cause(txt) if rc else ''))
    text, nums = report(res)
    open(os.path.join(out, 'summary.txt'), 'w').write(text)
    return res, text, nums


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default='build/pokedp_cc')
    ap.add_argument('--obj', action='store_true')
    ap.add_argument('--games', default='D', help='D, P or DP (default D: the one build has both)')
    ap.add_argument('--sample', type=int, default=0, metavar='N', help='about N units of each class')
    ap.add_argument('--pearl', action='store_true', help='same as --games P')
    ap.add_argument('--package', metavar='DIR', help="a handover package: its files.tsv is the table")
    ap.add_argument('--class', dest='only', help='only this class')
    ap.add_argument('--work', default=DP, help='the working copy (tools/pokedp_gen.py --work)')
    ap.add_argument('--print-args', action='store_true')
    ap.add_argument('--meson', metavar='GENDIR', help="port/meson.build's libraries (meson()); the overlay markers into GENDIR")
    ap.add_argument('--gnu-tag', help="with --meson: the PC's marker sections' tag (dp); none on Apple (port/meson.build)")
    ap.add_argument('files', nargs='*')
    o = ap.parse_args()
    if o.meson:
        print('\n'.join(meson(o.meson, gnu_tag=o.gnu_tag)))
        return
    import pokedp_gen
    work = pokedp_gen.tree(work=os.path.abspath(o.work)) if os.path.abspath(o.work) == DP else os.path.abspath(o.work)
    pkg = None
    if o.package:
        import dp_package
        pkg = dp_package.Package(o.package)
    rows = table(work, pkg, 'P' if o.pearl else o.games.upper(), o.only, o.files, o.sample)
    if o.print_args:
        for u, g, a in rows[:1]:
            print(' '.join(a))
        return
    print(compile_table(work, rows, os.path.abspath(o.out), o.obj)[1][:3000])


if __name__ == '__main__':
    main()
