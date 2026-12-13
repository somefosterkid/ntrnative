#!/usr/bin/env python3
"""64-bit layout of the structs that D/P and Platinum define twice (the fork's plat/TYPELAYER.tsv and plat/CLASHES.tsv):
on the DS both worlds' record has the same bytes, but a `u32` that holds a pointer in one world and `void *` in the other
differs at LP64 and LLP64, and the PC build has ONE definition of a struct both worlds use. For each struct/typedef row the
header of each world is parsed (libclang) for x86-64 Linux (LP64) and Windows (LLP64) with that world's flags, and the type's
size and the offsets of its pointer slots are compared. A row is DIFF when the sizes or the pointer slots differ in either
target; `leaf` (information: refine rows differ by design) when the flattened (offset, size) lists differ.

    python3 tools/hg_abi_layout64.py ROOT --dp-flags FILE --plat-flags FILE [--rows NAME ...]
        FILE: one compiler argument per word (-I dirs in the compile order, -D defines), the world's own
    Prints `NAME  verdict  detail` per row and `# N rows, D differ` at the end; exit 1 when a row differs."""
import argparse, os, shlex, sys

TARGETS = {"linux": "x86_64-pc-linux-gnu", "win64": "x86_64-pc-windows-gnu"}


def rows(root):
    """[(name, plat header, dp header)] of TYPELAYER.tsv and CLASHES.tsv: struct and typedef rows, once each (columns by
    header name: TYPELAYER name/plat_hdr/dp_hdr, CLASHES kind/name/plat/dp; a header list takes its first file)."""
    out, seen = [], set()
    def table(path):
        if not os.path.exists(path):
            return []
        lines = [l.rstrip("\n").split("\t") for l in open(path)]
        return [dict(zip(lines[0], l)) for l in lines[1:] if l]
    for r in table(os.path.join(root, "plat/TYPELAYER.tsv")):
        for k in ("name", "plat_hdr", "dp_hdr"):
            if k not in r:
                sys.exit(f"hg_abi_layout64.py: TYPELAYER.tsv has no column {k}")
        if r["kinds"] != "enum" and r["name"] not in seen:
            seen.add(r["name"])
            out.append((r["name"], r["plat_hdr"].split(",")[0], r["dp_hdr"].split(",")[0]))
    for r in table(os.path.join(root, "plat/CLASHES.tsv")):
        for k in ("kind", "name", "plat", "dp"):
            if k not in r:
                sys.exit(f"hg_abi_layout64.py: CLASHES.tsv has no column {k}")
        if r["kind"] in ("struct", "typedef") and r["name"] not in seen:
            seen.add(r["name"])
            out.append((r["name"], r["plat"], r["dp"]))
    return out


def flatten(t, base=0, out=None):
    """[(offset, size, is_pointer)] of the leaves of a record type (arrays and scalars are one leaf each)."""
    import clang.cindex as ci
    out = [] if out is None else out
    t = t.get_canonical()
    decl = t.get_declaration()
    if t.kind == ci.TypeKind.RECORD and decl.kind in (ci.CursorKind.STRUCT_DECL, ci.CursorKind.UNION_DECL):
        for f in t.get_fields():
            flatten(f.type, base + t.get_offset(f.spelling) // 8 if f.spelling else base, out)
        return out
    a = t
    while a.kind == ci.TypeKind.CONSTANTARRAY:
        a = a.get_array_element_type().get_canonical()
    ptr = a.kind in (ci.TypeKind.POINTER, ci.TypeKind.BLOCKPOINTER)
    if ptr and a is not t:   # an array of pointers: each slot
        n = t.get_size() // max(a.get_size(), 1)
        out += [(base + i * a.get_size(), a.get_size(), True) for i in range(n)]
    else:
        out.append((base, t.get_size(), ptr))
    return out


def layout(name, header, flags, target, root):
    """(size, [leaf]) of NAME as the header's TU sees it, or None."""
    import clang.cindex as ci
    idx = ci.Index.create()
    tu = idx.parse(os.path.join(root, header), args=["-fsyntax-only", "--target=" + TARGETS[target], "-std=gnu99",
                   "-fms-extensions", "-Wno-everything", "-working-directory=" + root] + flags,
                   options=ci.TranslationUnit.PARSE_SKIP_FUNCTION_BODIES)
    for c in tu.cursor.walk_preorder():
        if c.spelling == name and c.kind in (ci.CursorKind.STRUCT_DECL, ci.CursorKind.TYPEDEF_DECL, ci.CursorKind.UNION_DECL):
            t = c.underlying_typedef_type if c.kind == ci.CursorKind.TYPEDEF_DECL else c.type
            if t.get_size() > 0:
                return t.get_size(), flatten(t)
    return None


def compare(a, b):
    """(verdict, detail) of two layouts (size, leaves): 'ok', 'leaf' or 'DIFF'."""
    if a is None or b is None:
        return "nodef", "no definition in " + ("D/P" if a is None else "Platinum") + "'s TU"
    if a[0] != b[0]:
        return "DIFF", f"size {a[0]} vs {b[0]}"
    pa, pb = sorted(o for o, _, p in a[1] if p), sorted(o for o, _, p in b[1] if p)
    if pa != pb:
        d = next(x for x in sorted(set(pa) ^ set(pb)))
        return "DIFF", f"pointer slots differ, first at +{d:#x}"
    if sorted((o, s) for o, s, _ in a[1]) != sorted((o, s) for o, s, _ in b[1]):
        return "leaf", "same size and pointers, other fields"
    return "ok", ""


def shape(t, cache):
    """(size, pointer offsets, hash of the leaves) of a complete record type, flattened; cache: {canonical spelling: result}."""
    import zlib
    k = t.get_canonical().spelling
    if k not in cache:
        lv = flatten(t)
        ptrs = tuple(sorted(o for o, _, p in lv if p))
        cache[k] = (t.get_size(), ptrs, zlib.crc32(repr(sorted((o, s) for o, s, _ in lv)).encode()))
    return cache[k]


def flatten2(t, base=0, out=None):
    """flatten() with get_field_offsetof (anonymous members too)."""
    import clang.cindex as ci
    out = [] if out is None else out
    t = t.get_canonical()
    if t.kind == ci.TypeKind.RECORD and t.get_declaration().kind in (ci.CursorKind.STRUCT_DECL, ci.CursorKind.UNION_DECL):
        for f in t.get_declaration().get_children():
            if f.kind == ci.CursorKind.FIELD_DECL:
                o = f.get_field_offsetof()
                flatten2(f.type, base + (o // 8 if o >= 0 else 0), out)
        return out
    a = t
    while a.kind == ci.TypeKind.CONSTANTARRAY:
        a = a.get_array_element_type().get_canonical()
    ptr = a.kind in (ci.TypeKind.POINTER, ci.TypeKind.BLOCKPOINTER)
    if ptr and a is not t:
        out += [(base + i * a.get_size(), a.get_size(), True) for i in range(t.get_size() // max(a.get_size(), 1))]
    else:
        out.append((base, max(t.get_size(), 0), ptr))
    return out


def unit_records(args, src, cwd, target="linux"):
    """{name: (def location, size, pointer offsets, leaf hash)} of the complete struct/union types one unit sees."""
    import clang.cindex as ci, zlib
    idx = ci.Index.create()
    tu = idx.parse(src, args=["-fsyntax-only", "--target=" + TARGETS[target], "-Wno-everything", "-working-directory=" + cwd] + args,
                   options=ci.TranslationUnit.PARSE_SKIP_FUNCTION_BODIES)
    out, cache = {}, {}
    def add(name, t, loc):
        if not name or t.get_size() <= 0 or name in out:
            return
        k = t.get_canonical().spelling
        if k not in cache:
            lv = flatten2(t)
            cache[k] = (t.get_size(), tuple(sorted(o for o, _, p in lv if p)),
                        zlib.crc32(repr(sorted((o, s) for o, s, _ in lv)).encode()))
        out[name] = (loc,) + cache[k]
    for c in tu.cursor.get_children():
        if c.kind == ci.CursorKind.TYPEDEF_DECL:
            t = c.underlying_typedef_type.get_canonical()
            if t.kind == ci.TypeKind.RECORD:
                d = t.get_declaration()
                add(c.spelling, t, "%s:%d" % (d.location.file.name if d.location.file else "?", d.location.line))
        elif c.kind in (ci.CursorKind.STRUCT_DECL, ci.CursorKind.UNION_DECL) and c.is_definition() and c.spelling \
                and "unnamed" not in c.spelling and "anonymous" not in c.spelling:
            add(c.spelling, c.type, "%s:%d" % (c.location.file.name if c.location.file else "?", c.location.line))
    return out


def named_leaves(t, base=0, path="", out=None):
    """[(offset, size, is_pointer, path:type)] of a record type's leaves, in field order."""
    import clang.cindex as ci
    out = [] if out is None else out
    c = t.get_canonical()
    if c.kind == ci.TypeKind.RECORD and c.get_declaration().kind in (ci.CursorKind.STRUCT_DECL, ci.CursorKind.UNION_DECL):
        for f in c.get_declaration().get_children():
            if f.kind == ci.CursorKind.FIELD_DECL:
                o = f.get_field_offsetof()
                named_leaves(f.type, base + (o // 8 if o >= 0 else 0), path + "." + f.spelling, out)
        return out
    a = c
    while a.kind == ci.TypeKind.CONSTANTARRAY:
        a = a.get_array_element_type().get_canonical()
    ptr = a.kind in (ci.TypeKind.POINTER, ci.TypeKind.BLOCKPOINTER)
    out.append((base, max(c.get_size(), 0), ptr, "%s:%s" % (path.lstrip("."), t.spelling)))
    return out


def explain(args, src, cwd, name):
    """Leaves (named_leaves) of NAME as the unit sees it, or None."""
    import clang.cindex as ci
    tu = ci.Index.create().parse(src, args=["-fsyntax-only", "--target=" + TARGETS["linux"], "-Wno-everything",
                                            "-working-directory=" + cwd] + args, options=ci.TranslationUnit.PARSE_SKIP_FUNCTION_BODIES)
    for c in tu.cursor.get_children():
        if c.spelling == name and c.kind in (ci.CursorKind.TYPEDEF_DECL, ci.CursorKind.STRUCT_DECL):
            t = c.underlying_typedef_type if c.kind == ci.CursorKind.TYPEDEF_DECL else c.type
            if t.get_size() > 0:
                return t.get_size(), named_leaves(t)
    return None


def first_diff(a, b):
    """Text: where two (size, leaves) first differ in offset, size or pointer-ness."""
    la, lb = a[1], b[1]
    for i, (x, y) in enumerate(zip(la, lb)):
        if x[:3] != y[:3]:
            return "+%#x: %s (+%#x,%d%s) vs %s (+%#x,%d%s)" % (x[0], x[3], x[0], x[1], "P" if x[2] else "", y[3], y[0], y[1], "P" if y[2] else "")
    return "common prefix of %d fields, then size %d vs %d" % (min(len(la), len(lb)), a[0], b[0])


def _worker(item):
    key, args, src, cwd = item
    try:
        return key, unit_records(args, src, cwd)
    except Exception as e:  # noqa
        return key, {"!error": (str(e), 0, (), 0)}


def scan_work(dp, games, jobs, limit, lib):
    """All units of a pokedp_gen working copy, each with its own pokedp_cc line; {name: {layout: [(unit, loc)]}}."""
    import multiprocessing
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import pokedp_cc as C
    items = []
    for u, g, args in C.table(dp, games=games):
        items.append(((u["file"], g, u["class"]), [a for a in args if not a.startswith(("-W", "-fsyntax"))],
                      os.path.join(dp, u["src"]), dp))
    if limit:
        items = items[::max(1, len(items) // limit)]
    agg, errs = {}, []
    with multiprocessing.Pool(jobs, initializer=_init, initargs=(lib,)) as p:
        for i, (key, recs) in enumerate(p.imap_unordered(_worker, items, chunksize=4)):
            if "!error" in recs:
                errs.append((key, recs["!error"][0]))
                continue
            for name, (loc, size, ptrs, h) in recs.items():
                agg.setdefault(name, {}).setdefault((size, ptrs, h), []).append((key, loc))
            if i % 500 == 0:
                print("# %d/%d units" % (i, len(items)), file=sys.stderr, flush=True)
    return agg, errs, {it[0]: it for it in items}


def _init(lib):
    import clang.cindex as ci
    if lib:
        ci.Config.set_library_file(lib)


def report_work(agg, out, items=None, lib=None):
    """One line per struct whose layouts differ: DIFF (size or pointer slots) or leaf; returns the number of DIFF."""
    nd = 0
    with open(out, "w") as f:
        for name in sorted(agg):
            lays = agg[name]
            if len(lays) < 2:
                continue
            sz = {k[0] for k in lays}
            pt = {k[1] for k in lays}
            v = "DIFF" if len(sz) > 1 or len(pt) > 1 else "leaf"
            nd += v == "DIFF"
            if v == "DIFF" and items:
                top = [us[0][0] for _, us in sorted(lays.items(), key=lambda kv: -len(kv[1]))[:2]]
                ls = []
                for k in top:
                    _, args, src, cwd = items[k]
                    ls.append(explain(args, src, cwd, name))
                if all(ls):
                    f.write("%s\tFIRST\t%s\n" % (name, first_diff(*ls)))
            for k, us in sorted(lays.items(), key=lambda kv: -len(kv[1])):
                locs = sorted({l for _, l in us})
                f.write("%s\t%s\tsize=%d\tptrs=%s\tunits=%d\t%s\te.g. %s\n" % (
                    name, v, k[0], ",".join("%x" % o for o in k[1][:12]), len(us), ";".join(
                        x.rsplit("/", 2)[-2] + "/" + x.rsplit("/", 1)[-1] for x in locs[:3]), us[0][0][0]))
    return nd


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("root")
    ap.add_argument("--dp-work", action="store_true",
                    help="ROOT is a pokedp_gen working copy: every unit's own pokedp_cc line; report to --out")
    ap.add_argument("--games", default="D")
    ap.add_argument("-j", type=int, default=4)
    ap.add_argument("--limit", type=int, default=0, help="about N units only")
    ap.add_argument("--out", default="layout64.tsv")
    ap.add_argument("--dp-flags")
    ap.add_argument("--plat-flags")
    ap.add_argument("--rows", nargs="*")
    ap.add_argument("--lib", help="libclang's file")
    a = ap.parse_args()
    import clang.cindex as ci
    if a.lib:
        ci.Config.set_library_file(a.lib)
    root = os.path.abspath(a.root)
    if a.dp_work:
        agg, errs, items = scan_work(root, a.games, a.j, a.limit, a.lib)
        _init(a.lib)
        nd = report_work(agg, a.out, items)
        print("# %d structs, %d with several layouts, %d differ in size or pointer slots, %d units failed" % (
            len(agg), sum(len(v) > 1 for v in agg.values()), nd, len(errs)), file=sys.stderr)
        return 1 if nd else 0
    if not (a.dp_flags and a.plat_flags):
        ap.error("--dp-flags and --plat-flags (or --dp-work)")
    dpf, pf = shlex.split(open(a.dp_flags).read()), shlex.split(open(a.plat_flags).read())
    bad = n = 0
    for name, plat_h, dp_h in rows(root):
        if a.rows and name not in a.rows:
            continue
        n += 1
        res = []
        for tg in TARGETS:
            v, d = compare(layout(name, dp_h, dpf, tg, root), layout(name, plat_h, pf, tg, root))
            res.append((tg, v, d))
        worst = "DIFF" if any(v == "DIFF" for _, v, _ in res) else ("nodef" if any(v == "nodef" for _, v, _ in res) else
                "leaf" if any(v == "leaf" for _, v, _ in res) else "ok")
        bad += worst == "DIFF"
        print(f"{name}\t{worst}\t" + "; ".join(f"{tg}: {v} {d}".strip() for tg, v, d in res if v != "ok"))
    print(f"# {n} rows, {bad} differ", file=sys.stderr)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
