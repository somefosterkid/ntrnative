#!/usr/bin/env python3
"""tools/pokedp_assets.py: Diamond/Pearl's blanked tables filled from the player's ROM at start.

tools/dp_assets.py left every table of third_party/pokediamond that is ROM data as zeros, with a row per game
(port/assets_d.tsv, assets_p.tsv: name, module, address range). This registers each of them with port/src/asset_load.c
(PORT_AssetAdd), which copies the row's bytes in before the game boots, as tools/hg_assets.py does for HeartGold's:

- C tables: in the working copy (tools/pokedp_gen.py calls c_apply after the patches) the table loses `const` (the compiler
  may fold the zeros otherwise), a function's table moves above it, and a constructor at the file's end registers it.
- assembly labels: tools/pokedp_asm.py calls asm_mark on each file it assembles: a symbol dpasset_<row number> at each row's
  first byte, and reg_c() is the C file with the constructor for them. A row can be one run of numbers of a label that has
  pointers too (its name then ends in +<DS offset>): the host's pointers are wider, so each run has its own symbol.

A table whose size on the host is not the row's is a compile error; a row that has no table any more stops the build.

    python3 tools/pokedp_assets.py [--work DIR]     # which rows are registered, and why the others are not
    python3 tools/pokedp_assets.py --check DUMP     # the tables of a run with BWPORT_ASSET_DUMP=DUMP against the ROM
"""
import argparse, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hg_assets as H  # noqa: E402
import port_assets  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WORK = os.path.join(ROOT, 'build/pokediamond')
GAMES = (('ADAE', 'd'), ('APAE', 'p'))
DECL = H.DECL
ZERO = re.compile(r'0|0x0|0x00000000')


def rows(root=WORK):
    """[(row number, file, object, DS offset in it, length, name, layout)]: both games' rows have the same names and lengths."""
    out = {}
    for _, g in GAMES:
        lines = open(os.path.join(root, 'port/assets_%s.tsv' % g)).read().splitlines()[1:]
        got = []
        for k, l in enumerate(x for x in lines if x.strip()):
            name, _, st, en, kind = l.split('\t')
            path, obj = name.rsplit(':', 1)
            m = re.fullmatch(r'(.*)\+(\d+)', obj)
            got.append((k, path, m[1] if m else obj, int(m[2]) if m else 0, int(en, 16) - int(st, 16), name, kind))
        out[g] = got
    if out['d'] != out['p']:
        sys.exit("pokedp_assets.py: assets_d.tsv and assets_p.tsv don't name the same tables")
    return out['d']


def by_file(root=WORK):
    out = {}
    for r in rows(root):
        out.setdefault(r[1], []).append(r)
    return out


def sym(r):
    return 'dpasset_%d' % r[0]


# ---------------------------------------------------------------- assembly


def asm_mark(text, rs):
    """(text with a symbol at the first byte of each row in rs, the rows found). A number of a row that reads 0 is spelled
    0x00: tools/pokehg_asm.py's natural() takes a label of pointers and plain zeros for a table with NULLs."""
    edits, found = [], []
    objs = {}
    for o in H.asm_objects(text, anon=True):
        objs.setdefault(o['name'], []).append(o)
    for r in rs:
        for o in objs.get(r[2], []):
            off, at = 0, {}
            for k, (size, _, _) in enumerate(o['items']):
                at[off] = k
                off += size
            at[off] = len(o['items'])
            k, e = at.get(r[3]), at.get(r[3] + r[4])
            if k is None or e is None or any(s == 4 and v is None for s, v, _ in o['items'][k:e]):
                continue
            mark = '\t.global %s\n\t.set %s, .\n' % (sym(r), sym(r))
            span = o['items'][k][2]
            if k == 0:
                edits.append((o['span'][0], o['span'][0], mark))
            elif span is None:   # (a .space: the line after the item before it)
                p = text.index('\n', o['items'][k - 1][2][1]) + 1
                edits.append((p, p, mark))
            else:
                ls = text.rfind('\n', 0, span[0]) + 1
                lead = re.fullmatch(r'\s*(\.\w+)\s+', text[ls:span[0]])
                if lead:
                    edits.append((ls, ls, mark))
                else:   # (inside a line: cut it in two)
                    c = text.rindex(',', ls, span[0])
                    edits.append((c, span[0], '\n%s\t%s ' % (mark, re.match(r'\s*(\.\w+)', text[ls:c])[1])))
            for size, v, sp in o['items'][k:e]:
                if size == 4 and sp and ZERO.fullmatch(text[sp[0]:sp[1]]):
                    edits.append((sp[0], sp[1], '0x00'))
            found.append(r)
            break
    for a, b, new in sorted(edits, reverse=True):
        text = text[:a] + new + text[b:]
    return text, found


class Last(int):
    """In a row's offsets of words 8 bytes wide: a number (a record's last, C's padding after it), filled; a plain int is a NULL."""


def wide_layout(r, nulls):
    """(layout, host size) of row r when the words at these offsets are NULL pointers, 8 bytes on the host and not filled
    (tools/pokedp_asm.py null_columns); a row starts 8-aligned, at its label or after a pointer."""
    nulls = sorted(o for o in nulls if o < r[4])
    if not nulls:
        return 'u8', r[4]
    if r[4] % 4 or any(o % 4 for o in nulls):
        sys.exit('pokedp_assets.py: %s: pointers and no whole words' % r[5])
    f, at, host = [], 0, 0
    for o in nulls + [r[4]]:
        if o > at:
            f.append('u32*%d' % ((o - at) // 4))
            host += o - at
        if o < r[4]:
            f.append('w32' if isinstance(o, Last) else 'ptr')
            host = (host + 7) // 8 * 8 + 8
        at = o + 4
    return ','.join(f), (host + 7) // 8 * 8


def reg_c(rs, wide={}):
    """The C file whose constructor registers the assembly's rows. wide: {sym(row): offsets of its NULL pointers}.
    The constructor runs before the image's ROM fill (tools/port_romfill.py), so the sizes are in .bwhro, which the fill leaves as
    linked: in kRows a small size was a zero until the fill (win64). Pointers are never filled; the strings are read after it."""
    out = ['// tools/pokedp_assets.py: the assembly tables that are blanks; port/src/asset_load.c fills them at start', DECL]
    out += ['extern char %s[];' % sym(r) for r in rs]
    out += ['static const struct { char *p; const char *name, *layout; } kRows[] = {']
    sizes = []
    for r in rs:
        layout, size = wide_layout(r, wide.get(sym(r), ()))
        out.append('    {%s, "%s", "%s"},' % (sym(r), r[5], layout))
        sizes.append(size)
    out += ['    {0, 0, 0},', '};', '#ifdef __APPLE__', '__attribute__((section("__DATA,__bwhro")))', '#else',
            '__attribute__((section(".bwhro")))', '#endif', 'static const unsigned kSize[] = {']
    out += ['    ' + ', '.join(map(str, sizes[i:i + 16])) + ',' for i in range(0, len(sizes), 16)]
    out += ['    0,', '};', '__attribute__((constructor)) static void dpasset_register_asm(void) {',
            '    for (int i = 0; kRows[i].p != 0; i++) {']
    out += ['        PORT_AssetAdd("%s", kRows[i].name, kRows[i].p, kSize[i], kRows[i].layout);' % code for code, _ in GAMES]
    return '\n'.join(out + ['    }', '}', ''])


# ---------------------------------------------------------------- C


def spec_start(text, decl):
    """Where the declaration at decl starts, its type's braces included: `const struct { ... } name[]` is one declaration,
    and tools/hg_assets.py's starts after the closing brace."""
    code = H.code_mask(text)
    p = decl
    while p < len(code) and code[p].isspace():
        p += 1
    if code[p] != '}':
        p = len(code[:decl].rstrip()) - 1
    if p < 0 or code[p] != '}' or re.match(r'\s*(static|const|extern|struct|[A-Za-z_]\w*\s+[A-Za-z_])', code[p + 1:]):
        return decl
    depth = 0
    while p >= 0:
        depth += (code[p] == '}') - (code[p] == '{')
        if depth == 0:
            break
        p -= 1
    return max(code.rfind(c, 0, p) for c in ';}\n') + 1


def c_mark(path, text, rs):
    """text with the rows' tables writable and registered; (text, names of the file-scope tables, rows not found)."""
    allo, cnt, named = H.c_objects(text), {}, {}
    for o in sorted(allo, key=lambda o: o['brace']):
        cnt[o['name']] = cnt.get(o['name'], 0) + 1
        named[o['name'] + ('' if cnt[o['name']] == 1 else '#%d' % cnt[o['name']])] = o
    miss = [r for r in rs if r[2] not in named]
    have = [r for r in rs if r[2] in named]
    objs = [named[r[2]] for r in have]
    for o in sorted((o for o in objs if o['func'] is None), key=lambda o: -o['decl']):
        at = spec_start(text, o['decl'])
        body = min(text.find('{', at), o['brace']) if at < o['decl'] else o['brace']   # (a field's const stays)
        pre = re.sub(r'\bconst\b\s*', '', text[at:body])
        text = text[:at] + pre + text[body:]

    # (the offsets moved: the objects again, in the same order)
    again = sorted(H.c_objects(text), key=lambda o: o['brace'])
    order = [id(o) for o in sorted(allo, key=lambda o: o['brace'])]
    objs = [again[order.index(id(o))] for o in objs]
    text, syms = H.c_rewrite(text, [o for o in objs if o['func'] is not None])
    local = iter(syms)
    syms = [next(local) if o['func'] is not None else o['name'] for o in objs]
    top = set(syms)   # (zeros in .bss: loading the overlay would clear the filled table)
    for o in sorted((o for o in H.c_objects(text) if o['func'] is None and o['name'] in top), key=lambda o: -o['brace']):
        eq = text.rindex('=', 0, o['brace'])
        text = text[:eq].rstrip() + H.DATA_ATTR + ' ' + text[eq:]
    reg = ['', '// tools/pokedp_assets.py: the tables above are blanks, port/src/asset_load.c fills them at start', DECL,
           '#pragma clang diagnostic error "-Wincompatible-pointer-types-discards-qualifiers"   // (a table still const)',
           '__attribute__((constructor)) static void dpasset_register_%s(void) {' % re.sub(r'\W', '_', path)]
    for r, s in zip(have, syms):
        # (a table with pointers: the row's layout names them, the host's are wider and stay as compiled)
        reg.append('    _Static_assert(sizeof(%s) == %d, "%s: not the row\'s layout");' % (
            s, port_assets.host_size(r[6], 0, r[4]), s))
        reg += ['    PORT_AssetAdd("%s", "%s", &%s, sizeof(%s), "%s");' % (code, r[5], s, s, r[6]) for code, _ in GAMES]
    return text + '\n'.join(reg) + '\n}\n', [s for s, o in zip(syms, objs) if o['func'] is None and not o['static']], miss


def unconst_decls(text, name):
    """hg_assets.unconst_decls, for a declaration with an assembly name too."""
    return re.sub(r'(?m)^[^\n=;{}()]*\b%s\s*(?:\[[^\]\n]*\]\s*)*(?:__asm__\("[^"\n]*"\)\s*)?;' % re.escape(name),
                  lambda m: re.sub(r'\bconst\b\s*', '', m[0]), text)


def c_apply(work):
    """The C files of the rows rewritten in the working copy; `const` goes from the tables' declarations elsewhere too."""
    glob, bad = set(), []
    for path, rs in by_file(work).items():
        p = os.path.join(work, path)
        if not path.endswith(('.c', '.h')):
            continue
        if not os.path.exists(p):
            bad += [r[5] for r in rs]
            continue
        text, names, miss = c_mark(path, open(p, encoding='latin-1').read(), rs)
        open(p, 'w', encoding='latin-1').write(text)
        glob.update(names)
        bad += [r[5] for r in miss]
    if bad:
        raise SystemExit('pokedp_assets: rows whose C table is not there: ' + ' '.join(bad[:20]))
    word = re.compile(r'\b(%s)\b' % '|'.join(sorted(map(re.escape, glob)))) if glob else None
    for top in ('arm9', 'include', 'plat'):
        for dp, _, fn in os.walk(os.path.join(work, top)):
            for f in fn:
                if word and f.endswith(('.c', '.h')):
                    p = os.path.join(dp, f)
                    old = text = open(p, encoding='latin-1').read()
                    for n in set(word.findall(text)):
                        text = unconst_decls(text, n)
                    if text != old:
                        open(p, 'w', encoding='latin-1').write(text)


def numbers(data, kind, ptr):
    """The bytes of a table's numbers, its pointers (ptr bytes wide, aligned) left out."""
    if 'ptr' not in kind:
        return data
    f = []
    for x in kind.split(','):
        t, _, n = x.partition('*')
        f += [t] * int(n or 1)
    out, at = b'', 0
    while at < len(data):
        for t in f:
            w = ptr if t == 'ptr' else port_assets.PLAIN[t]
            at = (at + w - 1) // w * w
            out += b'' if t == 'ptr' else data[at:at + w]
            at += w
        w = max(ptr if t == 'ptr' else port_assets.PLAIN[t] for t in f)
        at = (at + w - 1) // w * w
    return out


def check(dump, root):
    """The exe's tables as filled (BWPORT_ASSET_DUMP=FILE, a run of one of the games) against the ROM: every row of the game
    is there and holds its bytes."""
    import dp_assets
    got = {}
    for line in open(dump):
        w = line.split(' ')
        got[(w[0], w[1])] = bytes.fromhex(w[-1].strip())
    roms, bad = dp_assets.load_roms(), 0
    for code, g in GAMES:
        if not any(c == code for c, _ in got):
            continue
        n = same = 0
        rom = roms[code] if code in roms else roms[g]
        for l in open(os.path.join(root, 'port/assets_%s.tsv' % g)).read().splitlines()[1:]:
            name, mod, st, en, kind = l.split('\t')
            base, data = rom.mods[-1 if mod == 'main' else int(mod[2:])]
            want = data[int(st, 16) - base:int(en, 16) - base]
            n += 1
            if numbers(got.get((code, name), b''), kind, 8) == numbers(want, kind, 4) != b'':
                same += 1
            elif bad + n - same <= 10:
                print('%s: %s: %s' % (code, name, 'not filled' if (code, name) not in got else 'other bytes than the ROM'))
        bad += n - same
        print('%s: %d of %d rows hold the ROM\'s bytes' % (code, same, n))
    sys.exit(1 if bad or not got else 0)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--work', default=WORK)
    ap.add_argument('--check', metavar='DUMP', help='compare what a run filled (BWPORT_ASSET_DUMP=DUMP) with the ROM')
    a = ap.parse_args()
    if a.check:
        check(a.check, a.work)
    import pokedp_asm as P
    data, sdk = P.files(a.work)
    n = {}
    left = []
    for path, rs in by_file(a.work).items():
        if path.endswith('.s'):
            why = 'assembly' if path in data else "the SDK's (libntr has it)" if path in sdk else 'in no data object'
            if path in data:
                miss = [r for r in rs if r not in asm_mark(open(os.path.join(a.work, path)).read(), rs)[1]]
                n['assembly, NOT FOUND'] = n.get('assembly, NOT FOUND', 0) + len(miss)
                left += [(r[5], 'NOT FOUND') for r in miss]
                rs = [r for r in rs if r not in miss]
        else:
            why = 'C'
        n[why] = n.get(why, 0) + len(rs)
        if why not in ('C', 'assembly'):
            left += [(r[5], why) for r in rs]
    for k, v in sorted(n.items()):
        print('%6d  %s' % (v, k))
    for x in left:
        print('%s\t%s' % x)


if __name__ == '__main__':
    main()
