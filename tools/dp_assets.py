#!/usr/bin/env python3
"""tools/dp_assets.py: the ROM bytes of the vendored Diamond/Pearl decompilation (third_party/pokediamond) as blanks plus
rows, so the repo holds none of them (the HeartGold/SoulSilver method, tools/hg_assets.py, which this reuses).

tools/rom_leak_check.py finds runs of a file's numbers that are ROM bytes. Each data object a run falls in (an asm label's
data, a C initialiser) keeps its layout with every number 0 and gets a row per game: its DS module, address range and
element width (no ROM bytes), found by the object's original bytes in the Diamond ROM and then in the Pearl one. Rows go to
third_party/pokediamond/port/assets_d.tsv and assets_p.tsv (the format of tools/port_assets.py rows). Numbers that are not
ROM data stay: an asm `.word symbol` (a pointer), a C name (an enum), and objects holding floats, strings or designators
are reported, not touched. tools/pokedp_assets.py registers the tables and
port/src/asset_load.c fills them from the player's ROM, as the HG/SS ones.

    python3 tools/dp_assets.py [--dry-run]   # needs the Diamond and Pearl ROMs (orig/baserom_d_us.nds, _p_us.nds, or in
                                             # $ROMLEAK_ROMDIR) and the leak index (rom_leak_check.py --cache / $ROMLEAK_CACHE)
    python3 tools/dp_assets.py --check       # no leak index: every blank refilled from the ROMs equals the tree before it
                                             # (--base REV, default the commit that vendored the tree's data)
"""
import argparse, os, re, struct, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hg_assets as H  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TREE = 'third_party/pokediamond'
ROWS = 'port/assets_%s.tsv'
GAMES = (('ADAE', 'd', 'baserom_d_us.nds'), ('APAE', 'p', 'baserom_p_us.nds'))
HEAD = 'name\tmodule\tstart\tend\tkind'
WIDTH = {'u8': 1, 's8': 1, 'char': 1, 'u16': 2, 's16': 2, 'short': 2, 'u32': 4, 's32': 4, 'int': 4, 'long': 4,
         'fx32': 4, 'fx16': 2, 'BOOL': 4}
KIND = {1: 'u8', 2: 'u16', 4: 'u32'}
INT = re.compile(r'[-+]?\s*(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*')
SKIP_DIRS = ('port/',)


class Rom(H.Rom):
    """hg_assets.Rom plus the ARM7 binary as module -2."""

    def __init__(self, path):
        super().__init__(path)
        rom = open(path, 'rb').read()
        off, _, ram, size = struct.unpack_from('<IIII', rom, 0x30)
        self.mods[-2] = (ram, rom[off:off + size])


def rom_path(f):
    d = os.environ.get('ROMLEAK_ROMDIR')
    for p in ([os.path.join(d, f)] if d else []) + [os.path.join(ROOT, 'orig', f)]:
        if os.path.exists(p):
            return p
    sys.exit('dp_assets: %s is needed (orig/ or $ROMLEAK_ROMDIR)' % f)


def load_roms():
    return {g: Rom(rom_path(f)) for _, g, f in GAMES}


def mod_name(m):
    return 'main' if m == -1 else 'arm7' if m == -2 else 'ov%03d' % m


def path_hint(path):
    """The module a file's data is in, by its path (asm of an overlay, of arm7), or None."""
    m = re.match(r'arm9/overlays/(\d+)/', path)
    return int(m[1]) if m else -2 if path.startswith('arm7/') else -1 if path.startswith('arm9/asm/') else None


def locate(roms, path, data, mask, addr=None):
    """{game: (module, address)} of an object's bytes (mask 0: any byte), or a reason string."""
    hint = path_hint(path)
    d, loc = roms['d'], None
    if not d.find(data, mask, hint):   # (a Pearl-only blob under .ifdef PEARL, or another game's)
        hits = roms['p'].find(data, mask, hint)
        return {'p': hits[0]} if hits else other_game(roms, data, mask) or 'not in the Diamond or Pearl ROM (nor another game)'
    if addr is not None:
        for mod in ([hint] if hint is not None else []) + [-1]:
            if d.match(mod, addr, data, mask):
                loc = (mod, addr)
                break
    if loc is None:
        hits = d.find(data, mask, hint)
        if not hits:
            return other_game(roms, data, mask) or 'not in the Diamond ROM (nor in another game)'
        loc = hits[0]
    out = {'d': loc}
    if roms['p'].match(*loc, data, mask):
        out['p'] = loc
    else:
        hits = roms['p'].find(data, mask, loc[0])
        if hits:
            out['p'] = hits[0]   # (none: a Diamond-only blob under .ifdef DIAMOND)
    return out


# the other games' ROMs, when a table is not D/P's at all (a Platinum or HGSS copy the tree carries): (code, orig file)
OTHERS = (('CPUE', 'baserom_plat_us.nds'), ('IPKE', 'baserom_hg_us.nds'), ('IPGE', 'baserom_ss_us.nds'),
          ('IRBO', 'baserom_b_us.nds'), ('IRAO', 'baserom_w_us.nds'), ('IREO', 'baserom_b2_us.nds'), ('IRDO', 'baserom_w2_us.nds'))


def other_game(roms, data, mask):
    """{'x': (game code, (module, address))} of the first other game's ROM that holds the bytes, or None."""
    for code, f in OTHERS:
        if code not in roms:
            try:
                roms[code] = Rom(rom_path(f))
            except SystemExit:
                roms[code] = None
        if roms[code] is not None:
            hits = roms[code].find(data, mask)
            if hits:
                return {'x': (code, hits[0])}
    return None


def add_rows(rows, name, where, ds, n, lay):
    if 'x' in where:
        code, (mod, start) = where['x']
        rows['x'].append((name, (mod, start + ds), n, lay, code))
        return
    for g in ('d', 'p'):
        if g in where:
            rows[g].append((name, (where[g][0], where[g][1] + ds), n, lay))


def label_addr(text, label):
    m = re.search(r'(?m)^%s:[ \t]*;[ \t]*0x([0-9A-Fa-f]{8})' % re.escape(label), text)
    return int(m[1], 16) if m else None


# ---------------------------------------------------------------- C: numeric initialisers

def c_tokens(body, rel=False):
    """[(start, end, value or None)] of the elements of an initialiser's text (the braces and commas split it); None:
    not a plain integer (a name, an expression). Elements are numbers only when the object has no string, float or
    designator; else None (the whole object is left). rel: array designators ([NAME] = {...}) are allowed too, the
    rows taken in the order written (the caller pads short rows, see c_pads)."""
    mask = H.code_mask(body)
    nohex = re.sub(r'0[xX][0-9a-fA-F]+', '0', mask)
    nocomment = re.sub(r'//[^\n]*|/\*.*?\*/', '', body, flags=re.S)
    if '"' in nocomment or "'" in nocomment or (not rel and re.search(r'\[[^\]]*\]\s*=', mask)) or \
            re.search(r'\d\.\d|\d[fF]\b', nohex):
        return None
    out = []
    for m in re.finditer(r'[^,{}]+', mask):
        s = re.sub(r'^(\s*(?:\.\w+|\[[^\]]*\])\s*=)+', lambda d: ' ' * len(d[0]), m[0])   # (designators: the values stay in order)
        a = m.start() + len(s) - len(s.lstrip())
        b = m.end() - (len(s) - len(s.rstrip()))
        if a >= b:
            continue
        t = s.strip()
        v = None
        if INT.fullmatch(t):
            v = int(re.sub(r'[uUlL]+$', '', t).replace(' ', ''), 0)
        out.append((a, b, v))
    return out


def c_pads(body, toks, dim):
    """{token index: n}: the zeros the compiler adds before that token (a row of dim elements written with fewer: the
    object's bytes are those of the whole array). Only rows that hold numbers directly (depth 2) are padded."""
    if not dim:
        return {}
    mask, stack, groups = H.code_mask(body), [], []
    for i, ch in enumerate(mask):
        if ch == '{':
            stack.append(i)
        elif ch == '}' and stack:
            a = stack.pop()
            if len(stack) == 1:
                groups.append((a, i))
    pads = {}
    for a, b in groups:
        inner = [k for k, (x, y, _) in enumerate(toks) if a < x and y < b]
        sub = [(m.start(), m.end()) for m in re.finditer(r'\{[^{}]*\}', mask[a + 1:b])]
        if inner and not sub and len(inner) < dim:
            pads[inner[-1] + 1] = dim - len(inner)
    return pads


def c_object_data(text, o):
    """(tokens, widths to try, pads) of a C object, or a reason string."""
    body = text[o['brace']:o['end']]
    toks, pads = c_tokens(body), {}
    if toks is None:
        toks = c_tokens(body, rel=True)
        if toks is None:
            return 'strings or floats'
        dm = re.findall(r'\[\s*(\d+)\s*\]', o.get('dims', ''))
        pads = c_pads(body, toks, int(dm[-1]) if dm else 0)
    if not any(v for _, _, v in toks):
        return None
    words = re.findall(r'\w+', re.sub(r'\bconst\b|\bstatic\b|ATTRIBUTE_ALIGN\(\d+\)|\[[^\]]*\]', '', o['prefix']))
    w = WIDTH.get(words[-1]) if words else None
    return toks, [w] if w else [1, 2, 4], pads


def c_blank_object(text, o, toks):
    """text with the object's integer elements 0."""
    out, last, base = [], 0, o['brace']
    body = text[base:o['end']]
    for a, b, v in toks:
        if v is None:
            continue
        out += [body[last:a], '0']
        last = b
    return text[:base] + ''.join(out) + body[last:] + text[o['end']:]


def pass_c(path, text, spans, roms, rows, problems):
    hit = lambda a, b: any(x <= b and a <= y for x, y in spans)
    allo = H.c_objects(text)
    for o in allo:   # (an __attribute__((aligned(4))) in front is plain too)
        if o['odd'] and text[o['end']:].lstrip().startswith(';') and \
                not re.search(r'[,=()]', re.sub(r'__attribute__\(\((?:[^()]|\([^()]*\))*\)\)', '', o['prefix'])):
            o['odd'] = False
    objs = [o for o in allo if hit(o['brace'], o['end']) and not o['odd']]
    for o in [o for o in allo if hit(o['brace'], o['end']) and o['odd']]:
        problems.append('%s: %s: not a plain declaration' % (path, o['name']))
    ordn, cnt = {}, {}
    for o in sorted(allo, key=lambda o: o['brace']):   # (a name used twice in a file: #2 for the second)
        cnt[o['name']] = cnt.get(o['name'], 0) + 1
        ordn[o['brace']] = cnt[o['name']]
    for o in sorted(objs, key=lambda o: -o['brace']):   # (from the end: the offsets before stay)
        r = c_object_data(text, o)
        oname = o['name'] + ('' if ordn[o['brace']] == 1 else '#%d' % ordn[o['brace']])
        if r is None or (ONLY is not None and oname not in ONLY):
            continue
        if isinstance(r, str):
            problems.append('%s: %s: %s' % (path, o['name'], r))
            continue
        toks, widths, pads = r
        for w in widths:
            data, mask = bytearray(), bytearray()
            for k, (_, _, v) in enumerate(toks):
                data += bytes(w * pads.get(k, 0))
                mask += b'\1' * (w * pads.get(k, 0))
                data += bytes(w) if v is None else (v & (1 << 8 * w) - 1).to_bytes(w, 'little')
                mask += (b'\0' if v is None else b'\1') * w
            data += bytes(w * pads.get(len(toks), 0))
            mask += b'\1' * (w * pads.get(len(toks), 0))
            where = locate(roms, path, bytes(data), bytes(mask))
            if isinstance(where, dict):
                break
        else:
            problems.append('%s: %s: %s' % (path, o['name'], where))
            continue
        name = '%s:%s' % (path, oname)
        add_rows(rows, name, where, 0, len(data), KIND[w])
        text = c_blank_object(text, o, toks)
    return text


NUMLIST = re.compile(r'[\s,0-9a-fA-FxX+-]*')


def pass_numlist(path, text, spans, roms, rows, problems):
    """A .inc that is only a list of numbers (a C table's body, #included into its initialiser): the whole file is one
    object; the element width is the first of u32, u16, u8 under which the ROM holds it."""
    toks = c_tokens('{' + text + '}')
    if toks is None or not any(v for _, _, v in toks) or any(v is None for _, _, v in toks):
        return text
    for w in (4, 2, 1):
        data = b''.join((v & (1 << 8 * w) - 1).to_bytes(w, 'little') for _, _, v in toks)
        where = locate(roms, path, data, bytes([1]) * len(data))
        if isinstance(where, dict):
            add_rows(rows, path + ':table', where, 0, len(data), KIND[w])
            out, last = [], 0
            for a, b, _ in toks:
                out += [text[last:a - 1], '0']
                last = b - 1
            return ''.join(out) + text[last:]
    problems.append('%s: %s' % (path, where))
    return text


# ---------------------------------------------------------------- asm: labels and their data

ONLY = None   # --check: the object names to redo


def pass_asm(path, text, spans, roms, rows, problems):
    hit = lambda a, b: any(x <= b and a <= y for x, y in spans)
    blanks = []
    for o in H.asm_objects(text, anon=True):
        if not hit(*o['span']) or all(v in (None, 0) for _, v, _ in o['items']) or (ONLY is not None and o['name'] not in ONLY):
            continue
        if not o['ok']:
            problems.append('%s: %s: not plain data' % (path, o['name']))
            continue
        data, mask, segs = H.asm_layout(o['items'])
        where = locate(roms, path, data, mask, label_addr(text, o['name']))
        if not isinstance(where, dict):
            problems.append('%s: %s: %s' % (path, o['name'], where))
            continue
        for ds, _, n in segs:
            if not any(data[ds:ds + n]):
                continue
            name = '%s:%s' % (path, o['name']) + ('' if (ds, n) == (0, len(data)) else '+%d' % ds)
            add_rows(rows, name, where, ds, n, 'u8')
        blanks += [sp for _, v, sp in o['items'] if v not in (None, 0) and sp]
    return H.blank_spans(text, blanks) if blanks else text


def apply(files, roms, passes=4):
    """Blank the ROM bytes of files ({path: bytes}, changed in place): ({game: [row]}, [problems])."""
    import rom_leak_check as L
    L.build_index([r for r in L.DEFAULT_ROMS if os.path.exists(r[1]) and (r[2] is None or os.path.isdir(r[2]))],
                  os.environ.get('ROMLEAK_CACHE', os.path.join(L._main_checkout(), 'orig', 'leak_cache')))
    rows, problems = {'d': [], 'p': [], 'x': []}, []
    todo = sorted(p for p in files if p.endswith(('.s', '.inc', '.c', '.h')) and not p.startswith(SKIP_DIRS))
    for _ in range(passes):
        left = []
        for path in todo:
            spans = H.leak_spans(files[path])
            if not spans:
                continue
            text = files[path].decode('latin-1')
            probs = []
            nl = path.endswith('.inc') and NUMLIST.fullmatch(re.sub(r'//[^\n]*|/\*.*?\*/', '', text, flags=re.S))
            new = (pass_numlist if nl else pass_asm if path.endswith(('.s', '.inc')) else pass_c)(
                path, text, spans, roms, rows, probs)
            problems = [p for p in problems if not p.startswith(path + ':')] + probs
            if new != text:
                files[path] = new.encode('latin-1')
                left.append(path)   # (a run can span objects: scan again)
        todo = left
        if not todo:
            break
    return rows, problems


def row_lines(rows):
    return ['%s\t%s\t%08x\t%08x\t%s' % (r[0], mod_name(r[1][0]), r[1][1], r[1][1] + r[2], r[3]) +
            ('\t' + r[4] if len(r) > 4 else '') for r in rows]


def write_rows(files, rows):
    for g, rs in rows.items():
        p = ROWS % ('other' if g == 'x' else g)
        head = HEAD + ('\tgame' if g == 'x' else '')
        old = [l for l in files.get(p, b'').decode().splitlines()[1:] if l.strip()]
        new = row_lines(rs)
        names = {l.split('\t')[0] for l in new}
        files[p] = ('\n'.join([head] + [l for l in old if l.split('\t')[0] not in names] + sorted(new)) + '\n').encode()


# ---------------------------------------------------------------- the proof: the rows refill the tree

def check(base, roms, rows):
    """The proof, no leak index: re-run the blanking on the tree before it (git REV `base`) for exactly the objects that
    have rows, with the ROMs finding where their bytes are: the text must equal the tree's, and the rows the tsv's.
    Every other file must be unchanged. [problem]"""
    def git(*a):
        return subprocess.run(['git', '-C', ROOT] + list(a), capture_output=True, check=True).stdout
    tree = os.path.join(ROOT, TREE)
    have = {}
    for g in rows:
        for l in rows[g]:
            have.setdefault(l.split('\t')[0].split(':')[0], set()).add(l)
    out, onlyname = [], {}
    for g in rows:
        for l in rows[g]:
            f, rest = l.split('\t')[0].split(':', 1)
            onlyname.setdefault(f, set()).add(re.sub(r'\+\d+$', '', rest))
    changed = set(git('diff', '--name-only', base, '--', TREE).decode().split())
    for f in sorted(changed):
        p = f[len(TREE) + 1:]
        if p not in have and not p.startswith('port/assets_'):
            out.append('%s: changed but has no row' % p)
    got = {'d': [], 'p': [], 'x': []}
    for f in sorted(have):
        try:
            old = git('show', '%s:%s/%s' % (base, TREE, f)).decode('latin-1')
        except subprocess.CalledProcessError:
            out.append('%s: not in %s' % (f, base))
            continue
        probs = []
        global ONLY
        ONLY = onlyname[f]
        new = (pass_asm if f.endswith(('.s', '.inc')) else pass_c)(f, old, [(0, len(old))], roms, got, probs)
        ONLY = None
        out += ['%s: %s' % (f, x) if not x.startswith(f) else x for x in probs]
        if new.encode('latin-1') != open(os.path.join(tree, f), 'rb').read():
            out.append('%s: the blanked text differs from the tree' % f)
    for g in got:
        want = sorted(l for l in rows[g])
        if sorted(row_lines(got[g])) != want:
            out.append('rows %s: %d recomputed against %d in the tsv' % (g, len(got[g]), len(want)))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('--dry-run', action='store_true', help='report, change nothing')
    ap.add_argument('--check', action='store_true')
    ap.add_argument('--base', default=None)
    o = ap.parse_args()
    tree = os.path.join(ROOT, TREE)
    if o.check:
        rows = {g: [l for l in open(os.path.join(tree, ROWS % n)).read().splitlines()[1:] if l.strip()]
                for g, n in (('d', 'd'), ('p', 'p'), ('x', 'other'))}
        rows['x'] = [l.rsplit('\t', 1)[0] + '\t' + l.rsplit('\t', 1)[1] for l in rows['x']]
        bad = check(o.base or 'HEAD', load_roms(), rows)
        for b in bad:
            print('dp_assets: ' + b)
        print('dp_assets --check: %d rows, %d problems' % (sum(map(len, rows.values())), len(bad)))
        sys.exit(1 if bad else 0)
    files = {}
    for dp, _, fs in os.walk(tree):
        for f in fs:
            p = os.path.relpath(os.path.join(dp, f), tree).replace(os.sep, '/')
            files[p] = open(os.path.join(dp, f), 'rb').read()
    before = dict(files)
    rows, problems = apply(files, load_roms())
    write_rows(files, rows)
    changed = [p for p in files if files[p] != before.get(p)]
    for p in problems:
        print('dp_assets: left: ' + p)
    print('dp_assets: %d rows (Diamond), %d (Pearl), %d (another game), %d files changed, %d left' % (
        len(rows['d']), len(rows['p']), len(rows['x']), len(changed), len(problems)))
    if not o.dry_run:
        for p in changed:
            os.makedirs(os.path.dirname(os.path.join(tree, p)), exist_ok=True)
            open(os.path.join(tree, p), 'wb').write(files[p])


if __name__ == '__main__':
    main()
