#!/usr/bin/env python3
"""Which structs with several 64-bit layouts really cross: an object made or used through one unit's struct and used through
another unit's. hg_abi_layout64.py --dp-work lists the structs whose layouts differ; most are harmless (a world only hands the
pointer on). This tool parses every unit of a Diamond/Pearl working copy with its function bodies and collects, per struct and
layout: the fields that code touches (DS offset, worked out from the types, and 64-bit offset), the sizes it allocates and
fills, casts to a scalar pointer with arithmetic, and which struct each function parameter, result, global and pointer field
has in each unit. Then, for two layouts of one struct, or two structs that meet at a parameter/global/field (ALIAS):

  CRASH     a pointer is at two places, or an allocation is smaller than what the other world touches or fills
  WRONG     a number is at two places (or two widths)
  CHECK     an allocation that is too small on the DS as well (dead code, another object, or a buffer size macro)
  HARMLESS  no field that both touch moves (the rest of the layout may differ)

`linked` / `unlinked`: whether a chain of parameters, results, globals and fields joins the two layouts (unlinked can still
meet through a void *). RAW rows: pointer arithmetic on a struct that holds pointers; LITERAL rows: an allocation by number.

    python3 tools/hg_abi_crossing.py --scan build/pokediamond --out scan.pkl [-j N] [--games D|P] [--units SUBSTR ...]
    python3 tools/hg_abi_crossing.py --report scan.pkl [--names NAME ...] [--max N]
    python3 tools/hg_abi_crossing.py --compare diamond.pkl pearl.pkl    # rows of the second that the first lacks"""
import argparse, collections, glob, os, pickle, re, sys, zlib

TARGET = "x86_64-pc-linux-gnu"
# libclang's python module knows no resource directory: the compiler's own stddef.h etc.
BUILTIN = [x for d in sorted(glob.glob("/usr/lib/llvm-*/lib/clang/*/include"))[:1] for x in ("-isystem", d)]
FILL = re.compile(r"Fill|Copy|Cpy|memset|memcpy|memmove|Clear", re.I)


def clean(s):
    return re.sub(r"\b(const|volatile|struct|union|enum)\b", "", s).strip()


def unnamed(d):
    s = d.type.spelling
    return "unnamed" in s or "anonymous" in s


class Unit:
    """One translation unit's facts (see scan_unit)."""

    def __init__(self, ci, root):
        self.ci, self.root = ci, root
        self.K, self.T = ci.CursorKind, ci.TypeKind
        self.RECS = (self.K.STRUCT_DECL, self.K.UNION_DECL)
        self.lays, self.owner, self.ids, self.text = {}, {}, {}, {}
        self.nodes, self.acc, self.sizes, self.slots = {}, {}, {}, {}
        self.alias, self.raw, self.literal = {}, {}, []
        self.voidp, self.callbacks = {}, []

    # ---- layouts: DS (32-bit) worked out from the types, 64-bit from clang
    def scalar(self, t):
        c = t.get_canonical()
        z64 = max(c.get_size(), 0)
        if c.kind in (self.T.POINTER, self.T.BLOCKPOINTER):
            return 4, 4, 8, "P"
        if c.kind in (self.T.LONG, self.T.ULONG):
            while True:     # int64_t is long on Linux: 8 bytes on the DS too; uintptr_t and plain long are 4
                d = t.get_declaration()
                if "64" in d.spelling:
                    return 8, 4, 8, "s"
                if d.kind != self.K.TYPEDEF_DECL:
                    return 4, 4, 8, "s"
                t = d.underlying_typedef_type
        return z64, max(min(z64, 4), 1), z64, "s"      # MWCC aligns a u64 to 4 (so do the port's types)

    def lay(self, t):
        """(size32, align32, size64, leaves); leaf = (off32, off64, elem32, elem64, count, kind, path, pointee name)"""
        c = t.get_canonical()
        if c.kind == self.T.CONSTANTARRAY:
            n, e = c.get_array_size(), t
            while e.kind != self.T.CONSTANTARRAY:
                d = e.get_declaration()
                e = d.underlying_typedef_type if d.kind == self.K.TYPEDEF_DECL and e.kind != self.T.CONSTANTARRAY else c
            z32, a32, z64, lv = self.lay(e.get_array_element_type())
            if len(lv) == 1 and lv[0][4] * lv[0][2] == z32 and lv[0][4] * lv[0][3] == z64:
                o = lv[0]
                return z32 * n, a32, z64 * n, [(0, 0, o[2], o[3], o[4] * n, o[5], o[6], o[7])]
            if z32 == z64 and all(x[0] == x[1] and x[5] != "P" for x in lv):
                return z32 * n, a32, z64 * n, [(0, 0, 1, 1, z32 * n, "b", "[]", "")]
            return z32 * n, a32, z64 * n, [(x[0] + i * z32, x[1] + i * z64) + x[2:6] + ("[%d]%s" % (i, x[6]), x[7])
                                           for i in range(min(n, 800)) for x in lv]
        if c.kind != self.T.RECORD:
            if c.kind == self.T.INCOMPLETEARRAY:
                return 0, self.lay(c.get_array_element_type())[1], 0, []
            z32, a32, z64, k = self.scalar(t)
            pt = clean(c.get_pointee().get_canonical().spelling) if k == "P" else ""
            return z32, a32, z64, [(0, 0, z32, z64, 1, k, "", pt)] if z64 else []
        d = c.get_declaration()
        key = d.hash
        if key in self.lays:
            return self.lays[key]
        pos, al, big, lv, union = 0, 1, 0, [], d.kind == self.K.UNION_DECL     # pos in bits
        a64 = max(c.get_align(), 1)
        for f in d.get_children():
            anon = f.kind in self.RECS and self.anonymous(f, d)
            if f.kind != self.K.FIELD_DECL and not anon:
                continue
            if anon:      # struct { ... }; / union { ... }; : clang gives the members' offsets from the outer record
                inner = next(iter(self.member_names(f)), None)
                z32, a32, z64, sub = self.lay(f.type)
                off = c.get_offset(inner[0]) - inner[1] if inner else 0
                ft, name = f, ""
            else:
                off = f.get_field_offsetof()
                z32, a32, z64, sub = self.lay(f.type)
                ft, name = f.type.get_canonical().get_declaration(), f.spelling
                if not name:        # the implicit field of an anonymous member (handled above)
                    continue
            if union:
                pos = 0
            if a64 == 1 and z32 > 1:
                a32 = 1
            if not anon and f.is_bitfield():
                w, unit = f.get_bitfield_width(), z32 * 8
                if w == 0:
                    pos = (pos + unit - 1) // unit * unit
                    continue
                if pos // unit != (pos + w - 1) // unit:
                    pos = (pos + unit - 1) // unit * unit
                lv.append((pos // 8, off // 8, 1, 1, max((pos % 8 + w + 7) // 8, 1), "f", "." + name, ""))
                pos += w
                al, big = max(al, a32), max(big, pos)
                continue
            o32 = (pos + a32 * 8 - 1) // (a32 * 8) * a32
            o64 = max(off, 0) // 8
            for x in sub:
                lv.append((x[0] + o32, x[1] + o64) + x[2:6] + (("." + name if name else "") + x[6], x[7]))
            if not anon:
                e = f.type.get_canonical()
                while e.kind == self.T.CONSTANTARRAY:
                    e = e.get_array_element_type().get_canonical()
                ft = e.get_declaration()
            if ft.kind in self.RECS and unnamed(ft):
                self.owner[ft.hash] = (d, o32, o64)
            pos = (o32 + z32) * 8
            al, big = max(al, a32), max(big, pos)
        if a64 > 8:
            al = max(al, a64)      # __attribute__((aligned))
        size = (big + al * 8 - 1) // (al * 8) * al
        self.lays[key] = (size, al, max(c.get_size(), 0), lv)
        return self.lays[key]

    def anonymous(self, r, outer):
        """struct { ... }; inside outer: an unnamed record that no named field has as its type."""
        if not r.is_definition() or not unnamed(r):
            return False
        for f in outer.get_children():
            if f.kind == self.K.FIELD_DECL and f.spelling:
                t = f.type.get_canonical()
                while t.kind == self.T.CONSTANTARRAY:
                    t = t.get_array_element_type().get_canonical()
                if (t.get_pointee().get_canonical() if t.kind == self.T.POINTER else t).get_declaration() == r:
                    return False
        return True

    def member_names(self, rec):
        """(name, its bit offset in rec) of rec's named members, those of anonymous ones too."""
        for m in rec.get_children():
            if m.kind == self.K.FIELD_DECL and m.spelling:
                yield m.spelling, rec.type.get_offset(m.spelling)
            elif m.kind in self.RECS and self.anonymous(m, rec):
                for n, _ in self.member_names(m):
                    yield n, rec.type.get_offset(n)

    def node(self, decl):
        """Id of a complete named record: NAME|size32|size64|crc of the leaves; NAME alone for an incomplete one."""
        h = decl.hash
        if h not in self.ids:
            d = decl.get_definition()
            name = clean(decl.type.get_canonical().spelling)
            if d is None:
                self.ids[h] = name
            else:
                z32, _, z64, lv = self.lay(d.type)
                i = "%s|%d|%d|%08x" % (name, z32, z64, zlib.crc32(repr([x[:6] for x in lv]).encode()))
                self.ids[h] = i
                if i not in self.nodes:
                    if self.host(d):
                        i = self.ids[h] = i.replace("|", "|host", 1)
                    self.nodes[i] = (z32, z64, lv, "%s:%d" % (self.rel(d.location.file), d.location.line))
        return self.ids[h]

    def host(self, d):
        """A struct under `#ifdef SDK_PORT // 64-bit offsets of X`: its DS offsets mean nothing, only the 64-bit ones do."""
        f = d.location.file.name if d.location.file else None
        if f not in self.text:
            self.text[f] = open(f, errors="replace").read().split("\n") if f else []
        return any("64-bit offsets of" in x for x in self.text[f][max(d.location.line - 2, 0):d.location.line - 1])

    def rel(self, f):
        f = os.path.normpath(f.name) if f else "?"
        return f[len(self.root) + 1:] if f.startswith(self.root + "/") else f

    def pointee(self, t):
        """Node id when t is a pointer to (or array of) a record, else None."""
        c = t.get_canonical()
        if c.kind == self.T.POINTER:
            c = c.get_pointee().get_canonical()
        elif c.kind in (self.T.CONSTANTARRAY, self.T.INCOMPLETEARRAY):
            c = c.get_array_element_type().get_canonical()
        else:
            return None
        return self.node(c.get_declaration()) if c.kind == self.T.RECORD else None

    # ---- the walk
    def strip(self, e):
        K = self.K
        while e.kind in (K.UNEXPOSED_EXPR, K.PAREN_EXPR, K.CSTYLE_CAST_EXPR):
            ch = [x for x in e.get_children() if x.kind.is_expression()]
            if not ch:
                break
            e = ch[-1]
        return e

    def slot(self, key, node, where):
        if node:
            self.slots.setdefault(key, {}).setdefault(node, where)

    def param_of(self, e, fn):
        """Index of the parameter of fn that expression e names when its type is no record pointer (void *, u32)."""
        if e.kind == self.K.DECL_REF_EXPR and e.referenced is not None and e.referenced.kind == self.K.PARM_DECL \
                and not self.pointee(e.type):
            return fn["params"].get(e.referenced.spelling)
        return None

    def meet(self, node, expr, fn, where, kind):
        """A pointer expression taken as `node`: a void * parameter's real struct, or another struct (a cast)."""
        e = self.strip(expr)
        i = self.param_of(e, fn)
        if i is not None:
            self.voidp.setdefault((fn["key"], i), {}).setdefault(node, where)
            return
        other = self.pointee(e.type)
        if other and other.split("|")[0] != node.split("|")[0]:
            self.alias.setdefault((kind,) + tuple(sorted((node, other))), where)

    def access(self, f, where):
        d = f.semantic_parent
        d = d.get_definition() or d
        z32, _, z64, lv = self.lay(f.type)
        self.lay(d.type)
        name = f.spelling
        kind = "P" if f.type.get_canonical().kind == self.T.POINTER else "s" if len(lv) == 1 and lv[0][4] == 1 else "r"
        pre = ("." + name + ".", "." + name + "[")
        mine = [x for x in self.lays[d.hash][3] if x[6] == "." + name or x[6].startswith(pre)]
        if not mine:
            return
        o32, o64 = min(x[0] for x in mine), min(x[1] for x in mine)
        for _ in range(8):
            if not unnamed(d):
                break
            if d.hash not in self.owner:
                sp = d.semantic_parent
                if sp is None or sp.kind not in self.RECS:
                    return
                self.lay(sp.type)
                if d.hash not in self.owner:
                    return
            d, u32, u64 = self.owner[d.hash]
            o32, o64 = o32 + u32, o64 + u64
        if f.is_bitfield():
            z32, z64, kind = mine[0][4], mine[0][4], "f"
        a = self.acc.setdefault(self.node(d), {}).setdefault((o32, z32, o64, z64, kind, name), [0, where])
        a[0] += 1

    def walk(self, c, fn, parents):
        K, T = self.K, self.T
        k = c.kind
        where = "%s:%d" % (fn["unit"], c.location.line)
        ch = list(c.get_children())
        if k == K.MEMBER_REF_EXPR:
            f = c.referenced
            if f is not None and f.kind == K.FIELD_DECL and f.spelling:
                self.access(f, where)
        elif k == K.CALL_EXPR:
            self.call(c, fn, where)
        elif k in (K.UNEXPOSED_EXPR, K.CSTYLE_CAST_EXPR) and self.fnptr(c, fn, where):
            pass
        elif k == K.CSTYLE_CAST_EXPR:
            n = self.pointee(c.type)
            if n:
                self.meet(n, c, fn, where, "cast")
            elif c.type.get_canonical().kind == T.POINTER and ch:
                inner = self.strip(c)
                m = self.pointee(inner.type) if inner.type.get_canonical().kind == T.POINTER else None
                up = next((p for p in reversed(parents) if p.kind not in (K.PAREN_EXPR, K.UNEXPOSED_EXPR)), None)
                pt = c.type.get_canonical().get_pointee().kind
                if m and "|" in m and pt not in (T.VOID, T.FUNCTIONPROTO, T.FUNCTIONNOPROTO) and up is not None \
                        and up.kind in (K.ARRAY_SUBSCRIPT_EXPR, K.BINARY_OPERATOR) and self.nodes[m][0] != self.nodes[m][1]:
                    self.raw.setdefault((m, where), fn["name"])
        elif k == K.VAR_DECL:
            n = self.pointee(c.type)
            ini = [x for x in ch if x.kind.is_expression()]
            if n and c.type.get_canonical().kind == T.POINTER and ini:
                self.meet(n, ini[-1], fn, where, "assign")
                self.literal_alloc(n, ini[-1], where)
            self.value(c, where)
        elif k == K.BINARY_OPERATOR and len(ch) == 2:
            n = self.pointee(ch[0].type)
            if n and ch[0].type.get_canonical().kind == T.POINTER and ch[1].type.get_canonical().kind == T.POINTER:
                self.meet(n, ch[1], fn, where, "assign")
                self.literal_alloc(n, ch[1], where)
        elif k == K.CXX_UNARY_EXPR:
            self.sizeof(c, ch, parents, where)
        elif k == K.RETURN_STMT and ch:
            self.slot("R:" + fn["key"], self.pointee(self.strip(ch[0]).type), where)
        elif k == K.DECL_REF_EXPR and c.referenced is not None and c.referenced.kind == K.VAR_DECL:
            self.glob(c.referenced, where, fn)
        parents.append(c)
        for x in ch:
            self.walk(x, fn, parents)
        parents.pop()

    def fnptr(self, c, fn, where):
        """A function taken as another function pointer type (a table of states): its parameters as the table's type has them."""
        t = c.type.get_canonical()
        t = t.get_pointee() if t.kind == self.T.POINTER else t
        if t.kind != self.T.FUNCTIONPROTO:
            return False
        e = self.strip(c)
        g = e.referenced if e.kind == self.K.DECL_REF_EXPR else None
        if g is not None and g.kind == self.K.FUNCTION_DECL:
            key = g.spelling + ("@" + fn["unit"] if g.linkage == self.ci.LinkageKind.INTERNAL else "")
            for i, p in enumerate(t.argument_types()):
                self.slot("P:%s:%d" % (key, i), self.pointee(p), where)
        return True

    def glob(self, v, where, fn):
        if v.semantic_parent is not None and v.semantic_parent.kind == self.K.TRANSLATION_UNIT:
            t = v.type.get_canonical()
            n = self.node(t.get_declaration()) if t.kind == self.T.RECORD else self.pointee(t)
            own = v.linkage == self.ci.LinkageKind.INTERNAL
            self.slot("G:" + v.spelling + ("@" + fn["unit"] if own else ""), n, where)

    def value(self, v, where):
        """A variable that IS a record (or an array of them): an allocation of its size."""
        t = v.type.get_canonical()
        while t.kind == self.T.CONSTANTARRAY:
            t = t.get_array_element_type().get_canonical()
        if t.kind == self.T.RECORD and v.storage_class != self.ci.StorageClass.EXTERN:
            self.sizes.setdefault((self.node(t.get_declaration()), "alloc"), []).append(where)

    def sizeof(self, c, ch, parents, where):
        toks = [x.spelling for x in c.get_tokens()]
        if not toks or toks[0] != "sizeof" or not ch or (ch[-1].kind == self.K.TYPE_REF and "*" in toks):
            return
        t = ch[-1].type.get_canonical()
        while t.kind == self.T.CONSTANTARRAY:
            t = t.get_array_element_type().get_canonical()
        if t.kind != self.T.RECORD:
            return
        call = next((p.spelling for p in reversed(parents) if p.kind == self.K.CALL_EXPR), "")
        self.sizes.setdefault((self.node(t.get_declaration()), "fill" if FILL.search(call) else "alloc"), []).append(where)

    def literal_alloc(self, n, e, where):
        e = self.strip(e)
        if e.kind != self.K.CALL_EXPR or "lloc" not in e.spelling or "|" not in n:
            return
        z32, z64 = self.nodes[n][:2]
        for a in e.get_arguments():
            s = "".join(x.spelling for x in a.get_tokens()) if a is not None else ""
            if re.fullmatch(r"(0x[0-9a-fA-F]+|\d+)[uUlL]*", s):
                v = int(re.sub(r"[uUlL]+$", "", s), 0)
                if max(z32, 4) <= v < z64:
                    self.literal.append((n, v, where))

    def call(self, c, fn, where):
        f = c.referenced
        if f is None or f.kind != self.K.FUNCTION_DECL:
            return
        args = [a for a in c.get_arguments() if a is not None]
        key = f.spelling + ("@" + fn["unit"] if f.linkage == self.ci.LinkageKind.INTERNAL else "")
        ps = list(f.get_arguments())
        self.slot("R:" + key, self.pointee(f.result_type), where)
        inner = [self.strip(a) for a in args]
        for i, e in enumerate(inner):
            got = self.pointee(e.type)
            want = self.pointee(ps[i].type) if i < len(ps) else None
            if want:
                self.slot("P:%s:%d" % (key, i), want, where)
                self.meet(want, args[i], fn, where, "arg")
            if got and i < len(ps):
                self.slot(("P:%s:%d" if want else "V:%s:%d") % (key, i), got, where)
        # a callback and its data: f(SysTask *, void *data) given next to a struct pointer
        fs = [e.referenced for e in inner if e.kind == self.K.DECL_REF_EXPR and e.referenced is not None
              and e.referenced.kind == self.K.FUNCTION_DECL]
        data = [self.pointee(e.type) for i, e in enumerate(inner) if i < len(ps) and not self.pointee(ps[i].type)]
        for g in fs:
            gk = g.spelling + ("@" + fn["unit"] if g.linkage == self.ci.LinkageKind.INTERNAL else "")
            for d in filter(None, data):
                self.callbacks.append((gk, d, where))

    def run(self, tu, unit):
        K = self.K
        for c in tu.cursor.get_children():
            f = c.location.file
            if f is None or not f.name.startswith(self.root + "/"):
                continue
            if c.kind == K.VAR_DECL:
                fn = dict(unit=unit, name="", key="@" + unit, params={})
                self.glob(c, "%s:%d" % (unit, c.location.line), fn)
                if c.is_definition() and "/include/" not in f.name:
                    self.walk(c, fn, [])
            elif c.kind == K.FUNCTION_DECL and c.is_definition():
                own = c.linkage == self.ci.LinkageKind.INTERNAL
                fn = dict(unit=unit, name=c.spelling, key=c.spelling + ("@" + unit if own else ""), params={})
                at = "%s:%d" % (unit, c.location.line)
                for i, p in enumerate(c.get_arguments()):
                    fn["params"][p.spelling] = i
                    self.slot("P:%s:%d" % (fn["key"], i), self.pointee(p.type), at)
                self.slot("R:" + fn["key"], self.pointee(c.result_type), at)
                for b in c.get_children():
                    if b.kind == K.COMPOUND_STMT:
                        self.walk(b, fn, [])
        return {k: getattr(self, k) for k in empty()}


def scan_unit(args, src, root, unit):
    import clang.cindex as ci
    sys.setrecursionlimit(10000)
    tu = ci.Index.create().parse(src, args=["-fsyntax-only", "--target=" + TARGET, "-Wno-everything",
                                            "-working-directory=" + root] + args + BUILTIN)
    r = Unit(ci, root).run(tu, unit)
    r["errors"] = ["%s: %s" % (d.location.line, d.spelling) for d in tu.diagnostics
                   if d.severity >= ci.Diagnostic.Error and "intrin.h" not in str(d.location.file)]
    return r


def _worker(item):
    unit, args, src, root = item
    try:
        return unit, scan_unit(args, src, root, unit)
    except Exception as e:  # noqa
        import traceback
        return unit, {"!": "%s: %s %s" % (type(e).__name__, e, traceback.format_exc().splitlines()[-3].strip())}


def _init(lib):
    import clang.cindex as ci
    if lib:
        ci.Config.set_library_file(lib)


def empty():
    return dict(nodes={}, acc={}, sizes={}, slots={}, alias={}, raw={}, literal=[], voidp={}, callbacks=[])


def merge(out, r):
    out["nodes"].update(r["nodes"])
    for n, a in r["acc"].items():
        d = out["acc"].setdefault(n, {})
        for k, (cnt, w) in a.items():
            d.setdefault(k, [0, w])[0] += cnt
    for k, v in r["sizes"].items():
        out["sizes"].setdefault(k, []).extend(v)
    for t in ("slots", "voidp"):
        for k, v in r[t].items():
            d = out[t].setdefault(k, {})
            for n, w in v.items():
                d.setdefault(n, w)
    for k, w in r["alias"].items():
        out["alias"].setdefault(k, w)
    out["raw"].update(r["raw"])
    out["literal"] += r["literal"]
    out["callbacks"] += r["callbacks"]


def scan(dp, games, jobs, only, lib, out):
    import multiprocessing
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import pokedp_cc as C
    dp = os.path.abspath(dp)
    items = [(u["file"], [a for a in args if not a.startswith(("-W", "-fsyntax"))], os.path.join(dp, u["src"]), dp)
             for u, g, args in C.table(dp, games=games)]
    if only:
        items = [i for i in items if any(o in i[0] for o in only)]
    agg, bad, errs = empty(), [], []
    with multiprocessing.Pool(jobs, initializer=_init, initargs=(lib,)) as p:
        for i, (u, r) in enumerate(p.imap_unordered(_worker, items, chunksize=4)):
            if "!" in r:
                bad.append((u, r["!"]))
                continue
            if r["errors"]:
                errs.append(u + ":" + r["errors"][0])
            merge(agg, r)
            if i % 500 == 0:
                print("# %d/%d units" % (i, len(items)), file=sys.stderr, flush=True)
    with open(out, "wb") as f:
        pickle.dump(agg, f)
    print("# %d units, %d failed, %d with compile errors; %d struct layouts" % (len(items), len(bad), len(errs), len(agg["nodes"])))
    for u, e in bad[:5]:
        print("# FAILED %s: %s" % (u, e))
    for u in errs:
        print("# ERRORS %s" % u)


# ---- the comparison
def lookup(lv, o):
    """(64-bit offset, element size 64, kind, path) of DS offset o in a leaf list, None in a hole."""
    for x in lv:
        if x[0] <= o < x[0] + x[2] * x[4]:
            i, r = divmod(o - x[0], x[2])
            return x[1] + i * x[3] + r, x[3] if r == 0 else -1, x[5], x[6]
    return None


def overlap(a, b, i):
    return a[i] < b[i] + b[i + 1] and b[i] < a[i] + a[i + 1]


def clash(na, a, nb, b):
    """None, or (severity, text): what two field accesses (off32, size32, off64, size64, kind, name) do to each other."""
    if overlap(a, b, 0):
        lo, hi = max(a[0], b[0]), min(a[0] + a[1], b[0] + b[1])
        pts = {lo} | {x[0] for lv in (na[2], nb[2]) for x in lv if lo <= x[0] < hi}
        for o in sorted(pts):
            x, y = lookup(na[2], o), lookup(nb[2], o)
            if x is None or y is None or (x[0] == y[0] and (x[1] == y[1] or "P" not in (x[2], y[2]))):
                continue
            return ("CRASH" if "P" in (x[2], y[2]) else "WRONG",
                    "DS +%#x: %s +%#x/%d%s vs %s +%#x/%d%s" % (o, a[5], x[0], x[1], x[2], b[5], y[0], y[1], y[2]))
    elif overlap(a, b, 2):
        return ("CRASH" if "P" in (a[4], b[4]) else "WRONG",
                "%s (DS +%#x) and %s (DS +%#x) both at +%#x" % (a[5], a[0], b[5], b[0], max(a[2], b[2])))
    return None


def clash64(a, nb):
    """None, or (severity, text): a field access of a host struct against the other world's leaves, by 64-bit offset."""
    for x in nb[2]:
        if x[1] <= a[2] < x[1] + x[3] * x[4]:
            ptr = "P" in (x[5], a[4])
            if a[4] in "Ps" and ((a[2] - x[1]) % x[3] or (ptr and a[3] != x[3])):
                return "CRASH" if ptr else "WRONG", "%s +%#x/%d%s vs %s +%#x/%d%s" % (a[5], a[2], a[3], a[4], x[6], x[1], x[3], x[5])
            return None
    return None


def compare(d, ia, ib):
    """[(severity, text, place, place)] for two layouts of one object."""
    na, nb = d["nodes"][ia], d["nodes"][ib]
    aa, ab = d["acc"].get(ia, {}), d["acc"].get(ib, {})
    res = []
    if "|host" in ia + ib:
        for x, ax, n, o in ((ia, aa, nb, ib), (ib, ab, na, ia)):
            for a, (_, w) in sorted(ax.items() if "|host" in x and "|host" not in o else ()):
                r = clash64(a, n)
                if r:
                    res.append(r + (w, n[3]))
        return res
    for a, (_, wa) in sorted(aa.items()):
        for b, (_, wb) in sorted(ab.items()):
            r = clash(na, a, nb, b)
            if r:
                res.append((r[0], r[1], wa, wb))
    for n, i, m, j, acc in ((na, ia, nb, ib, ab), (nb, ib, na, ia, aa)):
        al = d["sizes"].get((i, "alloc"))
        if not al:
            continue
        end = max([(k[2] + k[3], k[5], w, k[0] + k[1]) for k, (_, w) in acc.items()] or [(0, "", "", 0)])
        if end[0] > n[1]:
            res.append(("CRASH" if end[3] <= n[0] else "CHECK", "allocated %d bytes, %s ends at %d" % (n[1], end[1], end[0]), al[0], end[2]))
        fl = d["sizes"].get((j, "fill"))
        if fl and m[1] > n[1]:
            res.append(("CRASH" if m[0] <= n[0] else "CHECK", "allocated %d bytes, filled %d" % (n[1], m[1]), al[0], fl[0]))
    return res


class Find(dict):
    def root(self, x):
        while self.setdefault(x, x) != x:
            self[x] = self[self[x]]
            x = self[x]
        return x

    def join(self, a, b):
        self[self.root(a)] = self.root(b)


SCALAR = re.compile(r"void|char|int|short|long|float|unsigned.*|signed.*|[us](8|16|32|64)|_Bool")


def links(d):
    """(union-find over layouts and slots, {(name, name): example} of structs that meet under two names)"""
    u, al, vf = Find(), {}, {}
    for (f, i), v in d["voidp"].items():
        vf.setdefault(f, set()).update(v)

    def names_of(names, evid):
        names = sorted(n for n in names if not n.startswith("("))
        if 1 < len(names) <= 4:
            for i, a in enumerate(names):
                for b in names[i + 1:]:
                    al.setdefault((a, b), evid)

    def put(slot, nodes, evid):
        for n in nodes:
            u.join(slot, n if "|" in n else n + "|?")
        names_of({n.split("|")[0] for n in nodes}, "%s %s" % (slot, evid))
    for k, v in d["slots"].items():
        if k[0] == "V":
            f, i = k[2:].rsplit(":", 1)
            real = d["voidp"].get((f, int(i)), {})
            if real and len({n.split("|")[0] for n in v}) <= 3:
                put(k, set(v) | set(real), next(iter(v.values())))
        else:
            put(k, v, next(iter(v.values())))
    for g, n, w in d["callbacks"]:
        if g in vf:
            put("C:" + g, {n} | vf[g], w)
    fld = {}
    for i, (_, _, lv, loc) in d["nodes"].items():
        for x in lv:
            if x[5] == "P" and re.fullmatch(r"\w+", x[7]) and not SCALAR.fullmatch(x[7]):
                fld.setdefault((i.split("|")[0], x[0]), {}).setdefault(x[7], loc)
    for (s, o), v in fld.items():
        names_of(v, "field %s+%#x %s" % (s, o, next(iter(v.values()))))
    for (kind, a, b), w in d["alias"].items():
        names_of({a.split("|")[0], b.split("|")[0]}, "%s %s" % (kind, w))
    return u, al


def report(d, names=(), top=4, out=sys.stdout):
    """Prints the rows; returns {row key: verdict}."""
    u, al = links(d)
    by = {}
    for i in d["nodes"]:
        by.setdefault(i.split("|")[0], []).append(i)
    verdict, order = {}, {"CRASH": 0, "WRONG": 1, "CHECK": 2, "HARMLESS": 3}

    def one(key, pairs, tail):
        worst, text = "HARMLESS", []
        for a, b in pairs:
            res = sorted(compare(d, a, b), key=lambda r: order[r[0]])
            if res:
                worst = min(worst, res[0][0], key=order.get)
                text.append((order[res[0][0]], "  %s %s [%s] vs %s [%s]: %d clashes" % (
                    "linked" if u.root(a) == u.root(b) else "unlinked", a.split("|", 1)[1], d["nodes"][a][3],
                    b.split("|", 1)[1], d["nodes"][b][3], len(res)), res[:top]))
        verdict[key] = worst
        if not names or any(n in key for n in names):
            print("%s\t%s\t%s" % (worst, "~".join(key), tail), file=out)
            for _, t, res in sorted(text, key=lambda t: t[0])[:50 if names else 6]:
                print(t, file=out)
                for r in res:
                    print("      %s %s   %s | %s" % r, file=out)

    for n in sorted(by):
        L = sorted(by[n])
        if len(L) > 1 and not n.startswith("("):
            one((n,), [(a, b) for i, a in enumerate(L) for b in L[i + 1:]], "%d layouts" % len(L))
    for (a, b), w in sorted(al.items()):
        if a in by and b in by:
            one((a, b), [(x, y) for x in by[a] for y in by[b]], "ALIAS " + w)
    lit = sorted(set(d["literal"]))
    for (n, w), f in sorted(d["raw"].items()):
        if not names or n.split("|")[0] in names:
            print("RAW\t%s\t%s %s" % (n.split("|")[0], w, f), file=out)
    for n, v, w in lit:
        if not names or n.split("|")[0] in names:
            print("LITERAL\t%s\t%d of %d bytes at %s" % (n.split("|")[0], v, d["nodes"][n][1], w), file=out)
    cnt = collections.Counter((len(k), v) for k, v in verdict.items())
    print("# structs: %s; aliases: %s; %d raw, %d literal" % (
        ", ".join("%d %s" % (cnt[1, v], v) for v in order), ", ".join("%d %s" % (cnt[2, v], v) for v in order),
        len(d["raw"]), len(lit)), file=out)
    return verdict


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--scan", metavar="WORK")
    ap.add_argument("--out", default="build/crossing.pkl")
    ap.add_argument("-j", type=int, default=4)
    ap.add_argument("--games", default="D")
    ap.add_argument("--units", nargs="*", default=[])
    ap.add_argument("--lib", help="libclang's file")
    ap.add_argument("--report", metavar="PKL")
    ap.add_argument("--names", nargs="*", default=[])
    ap.add_argument("--max", type=int, default=4, help="clashes shown per pair of layouts")
    ap.add_argument("--compare", nargs=2, metavar="PKL")
    a = ap.parse_args()
    if a.scan:
        scan(a.scan, a.games, a.j, a.units, a.lib, a.out)
    if a.report:
        report(pickle.load(open(a.report, "rb")), a.names, a.max)
    if a.compare:
        with open(os.devnull, "w") as null:
            x, y = (report(pickle.load(open(p, "rb")), out=null) for p in a.compare)
        for k in sorted(y):
            if y[k] != x.get(k, "HARMLESS"):
                print("%s\t%s\t(%s in the first)" % (y[k], "~".join(k), x.get(k, "none")))


if __name__ == "__main__":
    main()
