#!/usr/bin/env python3
"""Diamond/Pearl: functions whose result has another width or sign where it is read than where it is made.

The DS compiler trusts the callee: a caller that declares `s16 f()` uses r0 as it comes, so 0xFFFF from an `int f()` stays 65535
and the ROM's bytes prove nothing about the declaration. The PC's compiler extends the result itself, by the caller's type: the
same 0xFFFF is -1 there (the link's "variable size" was lost that way, and its data was read as commands). The same for a function
called through a pointer (a table of callbacks), where the pointer's type is the reader's.

  RET  a unit declares the function with a result of 8 or 16 bits that the definition does not give (wider, or the other sign)
       and reads it
  DEF  the definition gives 8 or 16 bits and the unit reads 32: the upper bits are whatever the register held
  PTR  a function is stored in, cast to or passed as a pointer type whose result differs in one of those ways

    python3 tools/pokedp_returns.py --work build/pokediamond [-j N] [--units SUBSTR ...]

One row: kind, function, read as / defined as, the defining unit, the reading unit."""
import argparse, collections, glob, multiprocessing, os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def width(t, K):
    """u8 s8 u16 s16, w for a 32-bit number, - for anything else"""
    t = t.get_canonical()
    try:
        t.kind
    except ValueError:   # (_Float16 in the compiler's own headers, which the bindings do not know)
        return '-'
    if t.kind == K.ENUM:
        t = t.get_declaration().enum_type.get_canonical()
    if t.kind == K.BOOL:
        return 'u8'
    size = {1: '8', 2: '16', 4: 'w'}.get(t.get_size()) if t.kind in (
        K.CHAR_U, K.UCHAR, K.CHAR_S, K.SCHAR, K.USHORT, K.SHORT, K.UINT, K.INT, K.ULONG, K.LONG, K.WCHAR, K.CHAR16) else None
    if size in (None, 'w'):
        return size or '-'
    return ('u' if t.kind in (K.CHAR_U, K.UCHAR, K.USHORT, K.CHAR16) else 's') + size


def verdict(read, made):
    """RET, DEF or None for a result read as `read` that is made as `made`"""
    if '-' in (read, made) or read == made:
        return None
    if read == 'w':
        return 'DEF'
    if made[0] == 'u' and made[1:] == '8' and read[1:] == '16':   # (every value fits)
        return None
    return 'RET'


def scan_unit(item):
    import clang.cindex as ci
    import hg_abi_crossing as X
    import pokedp_args as A
    unit, args, src, root = item
    try:
        tu = ci.Index.create().parse(src, args=['-fsyntax-only', '--target=' + X.TARGET, '-Wno-everything',
                                                '-working-directory=' + root] + args + X.BUILTIN)
    except Exception as e:  # noqa
        return unit, None, str(e)
    return (unit,) + facts(tu, ci, src, A) + (None,)


def facts(tu, ci, src, A):
    """({link name: its definition's width}, {link name: the width the unit reads}, {(link name, the pointer's width)})"""
    K, C = ci.TypeKind, ci.CursorKind
    link = lambda c: (c.mangled_name or c.spelling).lstrip('\x01')
    defs, decls, ptrs, used = {}, {}, set(), A.used_results(tu, ci, src)
    pointer = (C.UNEXPOSED_EXPR, C.CSTYLE_CAST_EXPR)
    for c in tu.cursor.get_children():
        if c.kind == C.FUNCTION_DECL:
            w = width(c.result_type, K)
            if c.is_definition():
                if c.storage_class != ci.StorageClass.STATIC:
                    defs[link(c)] = w
                elif not A.in_header(c):
                    defs[src + ':' + link(c)] = w
            elif c.spelling in used:
                decls[link(c)] = w
        if A.in_header(c) or c.kind not in (C.FUNCTION_DECL, C.VAR_DECL):
            continue
        called = set()   # (the function of a call is a pointer too, of the declaration's own type)
        for k in c.walk_preorder():
            if k.kind == C.CALL_EXPR:
                called.update(y.hash for y in list(k.get_children())[:1])
            if k.kind not in pointer or k.hash in called:
                continue
            t = k.type.get_canonical()
            p = t.get_pointee().get_canonical() if t.kind == K.POINTER else None
            if p is None or p.kind not in (K.FUNCTIONPROTO, K.FUNCTIONNOPROTO):
                continue
            x = k
            while x is not None and x.kind in pointer + (C.PAREN_EXPR, C.UNARY_OPERATOR):
                x = next((y for y in x.get_children() if y.kind.is_expression()), None)
            if x is not None and x.kind == C.DECL_REF_EXPR and x.referenced is not None and x.referenced.kind == C.FUNCTION_DECL:
                f = x.referenced
                n = link(f)
                ptrs.add((src + ':' + n if f.storage_class == ci.StorageClass.STATIC else n, width(p.get_result(), K)))
    return defs, (decls, ptrs)


def compare(res):
    """the rows of {unit: (defs, (decls, ptrs))}"""
    made = {}
    for u, (defs, _) in res.items():
        for n, w in defs.items():
            made.setdefault(n, (w, u))
    rows = []
    for u, (_, (decls, ptrs)) in res.items():
        for kind, pairs in (('', decls.items()), ('PTR', ptrs)):
            for n, w in pairs:
                v = verdict(w, made[n][0]) if n in made else None
                if v:
                    rows.append((kind or v, n.split(':')[-1], '%s / %s' % (w, made[n][0]), made[n][1], u))
    return sorted(set(rows))


def main():
    import pokedp_cc as C
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--work', default=C.DP)
    ap.add_argument('-j', type=int, default=int(os.environ.get('NTR_SLOT_JOBS', os.environ.get('BW_JOBS', 4))))
    ap.add_argument('--units', nargs='*')
    a = ap.parse_args()
    dp = os.path.abspath(a.work)
    t = C.table(dp, games='D')
    clean = lambda args: [x for x in args if not x.startswith(('-W', '-fsyntax'))]
    items = [(u['file'], clean(args), os.path.join(dp, u['src']), dp) for u, g, args in t
             if not a.units or any(s in u['file'] for s in a.units)]
    plat = next(clean(args) for u, g, args in t if u['class'] == 'notwin')
    items += [(os.path.relpath(f, ROOT), plat, f, dp) for f in sorted(glob.glob(os.path.join(ROOT, 'port/game/dp_store/*.c')))
              if not a.units or any(s in f for s in a.units)]
    res, bad = {}, 0
    with multiprocessing.get_context('fork').Pool(a.j, maxtasksperchild=40) as p:
        for r in p.imap_unordered(scan_unit, items, chunksize=8):
            if r[1] is None:
                bad += 1
            else:
                res[r[0]] = (r[1], r[2])
    rows = compare(res)
    for r in rows:
        print('\t'.join(r))
    k = collections.Counter(r[0] for r in rows)
    print('# %d units (%d failed), %d functions defined, %d stored as pointers; %s' % (
        len(items), bad, sum(len(r[0]) for r in res.values()), sum(len(r[1][1]) for r in res.values()),
        ', '.join('%s %d' % x for x in sorted(k.items())) or 'no rows'))


if __name__ == '__main__':
    main()
