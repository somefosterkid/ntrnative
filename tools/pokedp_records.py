#!/usr/bin/env python3
"""Diamond/Pearl: assembly tables that are numbers in the text and records with pointers in the C.

A record such as {shape, count, flag} whose pointer the game writes at run time is all numbers in the disassembly: 8 bytes
on the DS, 16 in the C of a 64-bit host, so every record after the first is read from the wrong place. port/dp_records.tsv
names these labels and where their pointers are; tools/pokedp_asm.py gives each of those words 8 bytes (apply() here) and
tools/pokedp_assets.py registers the row with that layout.

    label <tab> DS offsets of its pointers (comma list), or FIRST+STRIDE for a table of records [<tab> what they point to]

The third column is for a table whose words are the ROM's function addresses (the disassembly has them as bytes): the
functions' names, one per pointer (`name*N`: N of them). The fill never writes a pointer, so each stays the host's function.

    python3 tools/pokedp_records.py --work build/pokediamond [-j N]
        # the labels where a C type has a pointer and the assembled table does not: label, type, size, the offsets, those
        # whose number is not 0 (another kind of table, or a pointer the assembly has as a number), unit
        # CUT label, type, size, the label's DS size, the label after it, how many pointers there are numbers, the first: the C's table runs on behind the next label (the
        # disassembly names the inside of a table that code reads by its address), so the rows behind that label keep the DS
        # layout unless port/dp_records.tsv names that label too
"""
import argparse, multiprocessing, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TABLE = os.path.join(ROOT, 'port/dp_records.tsv')
LABEL = re.compile(r'([A-Za-z_]\w*):\s*$')
BYTES = {'.long': 4, '.quad': 4, '.short': 2, '.hword': 2, '.2byte': 2, '.byte': 1}   # on the DS
SECT = ('.data', '.rodata', '.bss', '.text', '.section')


def load(path=TABLE):
    out = {}
    for l in open(path).read().splitlines():
        if l.strip() and l[0] != '#':
            name, spec = l.split('\t')[:2]
            out[name] = spec
    return out


def targets(path=TABLE):
    """{label: the names its pointers hold}, for the rows with a third column"""
    out = {}
    for l in open(path).read().splitlines():
        p = l.split('\t')
        if l.strip() and l[0] != '#' and len(p) > 2:
            out[p[0]] = [n for x in p[2].split(',') for n, _, k in [x.strip().partition('*')] for _ in range(int(k or 1))]
    return out


def offsets(spec, size):
    if '+' in spec:
        a, b = (int(x) for x in spec.split('+'))
        return list(range(a, size, b))
    return [int(x) for x in spec.split(',')]


def apply(text, table, wide=None, done=None, names={}):
    """host()'s text with the named labels' pointer words as `.quad 0`, or the names of targets() (names). wide gets {symbol of a ROM row: the words' offsets
    in it}, as tools/pokedp_asm.py null_columns() fills it."""
    lines, out, k = text.split('\n'), [], 0
    while k < len(lines):
        out.append(lines[k])
        m = LABEL.match(lines[k])
        k += 1
        if not m or m[1] not in table:
            continue
        items, marks = [], []
        while k < len(lines):
            s = lines[k].split(None, 1)
            mark = re.match(r'\s*\.set (dpasset_\d+), \.', lines[k])
            if mark:
                marks.append((sum(n for n, _, _ in items), mark[1]))
            elif s and s[0] in BYTES:
                items += [(BYTES[s[0]], s[0], x.strip()) for x in s[1].split(',')]
            elif s and s[0] not in ('.global', '.globl'):
                break
            elif s and not s[1].startswith('dpasset_'):   # (the next label's)
                break
            k += 1
        size = sum(n for n, _, _ in items)
        ptr, off, at = set(offsets(table[m[1]], size)), 0, dict((o, s) for o, s in marks)
        starts, func = set(), dict(zip(sorted(ptr), names.get(m[1], ())))
        if func and len(names[m[1]]) != len(ptr):
            raise ValueError('%s: %d names for %d pointers in port/dp_records.tsv' % (m[1], len(names[m[1]]), len(ptr)))
        for n, d, x in items:
            if off in at:
                out.append('\t.global %s\n\t.set %s, .' % (at[off], at[off]))
            starts.add(off)
            if off in ptr:
                num = '-2' if x.lower() == '0xfffffffe' else x   # (a list's mark, in a pointer's place)
                out.append('\t.quad ' + func.get(off, num if n == 4 else '0'))
                row = max((r for r in marks if r[0] <= off), default=None)
                if row and wide is not None:
                    wide.setdefault(row[1], []).append(off - row[0])
            elif not any(p < off < p + 4 for p in ptr):
                # (a 0 here is a number: "0+0", or natural() takes a label of pointers and zeros for a table with NULLs)
                out.append('\t%s %s' % (d, '0+0' if n == 4 and re.fullmatch('0|0x0+', x) else x))
            off += n
        if not ptr <= starts:
            raise ValueError('%s: no item at a pointer of port/dp_records.tsv' % m[1])
        out.append('\t.p2align 3')   # (C's record ends 8-aligned)
        if done is not None:
            done.add(m[1])
    return '\n'.join(out)


# ---------------------------------------------------------------- the scan


def ds_layout(t, ci):
    """(size, alignment, offsets of the pointers) of a C type as the DS lays it out; size 0: no complete type."""
    K = ci.TypeKind
    t = t.get_canonical()
    if t.kind in (K.POINTER, K.BLOCKPOINTER):
        return 4, 4, [0]
    if t.kind == K.CONSTANTARRAY:
        s, a, p = ds_layout(t.element_type, ci)
        return s * t.element_count, a, [k * s + o for k in range(t.element_count) for o in p] if p else []
    if t.kind == K.RECORD:
        union = t.get_declaration().kind == ci.CursorKind.UNION_DECL
        off, al, ptr, bits = 0, 1, [], 0
        for f in t.get_fields():
            if f.is_bitfield():
                s = f.type.get_size()
                w = f.get_bitfield_width()
                if not bits or bits + w > 8 * s:
                    off, bits = (off + s - 1) // s * s + s, 0
                bits += w
                al = max(al, s)
                continue
            bits = 0
            s, a, p = ds_layout(f.type, ci)
            at = 0 if union else (off + a - 1) // a * a
            ptr += [at + o for o in p]
            off, al = max(off, at + s), max(al, a)
        return (off + al - 1) // al * al, al, ptr
    n = max(t.get_size(), 0)
    return n, max(1, min(n, 4) if t.get_align() < 1 else t.get_align()), []


def scan_unit(item):
    import clang.cindex as ci
    import hg_abi_crossing as X
    unit, args, src, root = item
    try:
        tu = ci.Index.create().parse(src, args=['-fsyntax-only', '--target=' + X.TARGET, '-Wno-everything',
                                                '-working-directory=' + root] + args + X.BUILTIN,
                                      options=ci.TranslationUnit.PARSE_SKIP_FUNCTION_BODIES)
    except Exception as e:  # noqa
        return unit, None, str(e)
    out = []
    for c in tu.cursor.get_children():
        if c.kind != ci.CursorKind.VAR_DECL or c.storage_class == ci.StorageClass.STATIC:
            continue
        t, many = c.type.get_canonical(), False
        if t.kind == ci.TypeKind.INCOMPLETEARRAY:
            t, many = t.element_type, True
        s, _, p = ds_layout(t, ci)
        if p and s:
            out.append(((c.mangled_name or c.spelling).lstrip('\x01'), c.type.spelling, s, tuple(p), many))
    return unit, out, None


def tables(work, after=None):
    """{label: {DS offset: an item's text, '' when it is a pointer on the host}} of the assembled data; after gets {label: the next one}."""
    import pokedp_asm as D
    import pokehg_asm as A
    out = {}
    rec = load()
    for f in D.files(work)[0]:
        src = os.path.join(work, f)
        text = D.null_columns(apply(A.host(D.prep(open(src, errors='replace').read()), D.dirs(work, src), set()), rec))
        cur, off, bss, last = None, 0, False, None
        for line in A.natural(text).split('\n'):
            m, w = LABEL.match(line), line.split(None, 1)
            if w and w[0] in SECT:
                cur, bss, last = None, '.bss' in line, None
            elif m:
                cur, off = None if bss else out.setdefault(m[1], {}), 0
                if after is not None and last and not bss:
                    after[last] = m[1]
                last = m[1]
            elif cur is not None and w and w[0] in BYTES:
                for x in w[1].split(','):
                    off = (off + min(BYTES[w[0]], 4) - 1) // BYTES[w[0]] * BYTES[w[0]]
                    cur[off] = '' if w[0] == '.quad' else x.strip()
                    off += BYTES[w[0]]
    return out


def compare(res, asm):
    rows = set()
    for unit, decls in res.items():
        for name, typ, size, ptr, many in decls:
            t = asm.get(name)
            if not t:
                continue
            end = max(t) + 1
            want = [k * size + o for k in range((end + size - 1) // size if many else 1) for o in ptr]
            bad = [o for o in want if o < end and t.get(o) != '']
            if bad:   # (a blank that is not 0 in the ROM reads `0`, a real zero 0x00: a pointer is one)
                set_ = [o for o in bad if any(t.get(o + k, '0x00') not in ('0x00', '0x0', '0x00000000') for k in range(4))]
                rows.add((name, typ, size, ','.join(map(str, bad)), ','.join(map(str, set_)) or '-', unit))
    return sorted(rows)


def cuts(res, asm, after):
    """the tables whose rows run on behind the next label and are not in the host's layout there: a pointer of the C is a number"""
    def more(name, end):
        """the items behind the label, at their DS offsets from it, as far as `end` (0: the next label's data alone)"""
        out, at = dict(asm[name]), length(asm[name])
        first = True
        while name in after and (first or at < end):
            name, first = after[name], False
            if not asm.get(name):
                break
            out.update((at + o, x) for o, x in asm[name].items())
            at += length(asm[name])
        return out, at

    length = lambda t: max(t) // 4 * 4 + 4
    rows = set()
    for unit, decls in res.items():
        for name, typ, size, ptr, many in decls:
            if not asm.get(name) or name not in after:
                continue
            end = length(asm[name])
            if (-end % size if many else size - end) < 4:
                continue
            t, stop = more(name, 0 if many else size)
            # (an open array: all of the next label's data when the two make whole records, else the cut record alone)
            n = (stop // size if stop % size == 0 else end // size + 1) if many else 1
            bad = [k * size + o for k in range(n) for o in ptr if end <= k * size + o < stop and t.get(k * size + o) != '']
            if bad:
                rows.add(('CUT', name, typ, size, end, after[name], len(bad), bad[0], unit))
    return sorted(rows)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--work', default='build/pokediamond')
    ap.add_argument('--games', default='D')
    ap.add_argument('-j', type=int, default=int(os.environ.get('NTR_SLOT_JOBS', os.environ.get('BW_JOBS', 8))))
    a = ap.parse_args()
    import pokedp_cc as C
    dp = os.path.abspath(a.work)
    after = {}
    asm = tables(dp, after)
    word = re.compile(r'\w+')

    def uses(u):   # (the C or its names header says the label: the other units need no parse)
        text = open(os.path.join(dp, u['file']), errors='replace').read()
        if u['names']:
            text += open(os.path.join(dp, u['names']), errors='replace').read()
        return any(w in asm for w in set(word.findall(text)))
    items = [(u['file'], [x for x in args if not x.startswith(('-W', '-fsyntax'))], os.path.join(dp, u['src']), dp)
             for u, g, args in C.table(dp, games=a.games) if uses(u)]
    res, bad = {}, 0
    with multiprocessing.get_context('fork').Pool(a.j) as p:
        for u, r, e in p.imap_unordered(scan_unit, items, chunksize=8):
            if r is None:
                bad += 1
            else:
                res[u] = r
    rows = compare(res, asm)
    cut = cuts(res, asm, after)
    for r in rows + cut:
        print('\t'.join(map(str, r)))
    print('# %d units, %d failed; %d labels, %d cut tables' % (len(res), bad, len({r[0] for r in rows}), len({r[1] for r in cut})), file=sys.stderr)


if __name__ == '__main__':
    main()
