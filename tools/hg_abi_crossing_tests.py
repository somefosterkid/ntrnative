#!/usr/bin/env python3
"""Tests for tools/hg_abi_crossing.py: made-up units (needs libclang's python module, else prints skip)."""
import io, os, sys, tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hg_abi_crossing as X  # noqa: E402

BIG = """typedef struct Save Save;
typedef struct Sys { void *task; int pad[1]; Save *save; int id; union { int u; void *v; }; struct { int x; void *p; } in; } Sys;
"""
SMALL = """typedef struct Sys { unsigned int task; int pad[1]; void *save; int id; union { int u; void *v; }; struct { int x; void *p; } in; } Sys;
"""
UNITS = {
    "a.c": BIG + "void *Heap_Alloc(int, unsigned); void use(Sys *); void raw(Sys *);\n"
                 "void make(void) { Sys *s = Heap_Alloc(1, sizeof(Sys)); s->id = 3; s->save = 0; s->in.p = 0; use(s); raw(s); }\n",
    "b.c": SMALL + "void use(Sys *s) { s->id = 4; s->save = 0; }\n",
    "c.c": SMALL + "void pass(Sys *s); void raw(Sys *s) { ((unsigned *)s)[4] = 1; pass(s); }\n",
    # the same object under another name, and a literal size
    "d.c": "typedef struct Other { void *t; int id; } Other; void *Heap_Alloc(int, unsigned); void take(Other *);\n"
           "void lit(void) { Other *o = Heap_Alloc(1, 8); o->id = 1; take(o); }\n",
    "e.c": "typedef struct Mine { int t; int id; } Mine; void take(Mine *m) { m->id++; }\n",
    # a state table names the struct of a function that was typed for another one; a u64 is aligned to 4 on the DS
    "i.c": "typedef struct App { void *a; int b; } App; typedef struct Stub { int a; int b; } Stub; int state(Stub *s)"
           "{ return s->b; } int (*const tab[])(App *) = { (int (*)(App *))state };",
    "j.c": "typedef struct Wide { int a; unsigned long long v; } Wide; void w(Wide *x) { x->v = 0; }\n",
    # a struct written for 64 bits is compared by its 64-bit offsets
    "k.c": "typedef struct Other { void *t; int id; } Other; void good(Other *); void bad(Other *);"
           "void k(Other *o) { o->id = 1; good(o); bad(o); }\n",
    "l.c": "#ifdef X\n#else // 64-bit offsets of Other\ntypedef struct Good { char pad0[8]; int id; } Good;\n#endif\n"
           "#ifdef X\n#else // 64-bit offsets of Other\ntypedef struct Bad { char pad0[4]; int id; } Bad;\n#endif\n"
           "void good(Good *g) { g->id = 1; } void bad(Bad *g) { g->id = 1; }\n",
    # two layouts, no common field that moves
    "f.c": "typedef struct H { int a; void *b; } H; void h1(H *h) { h->a = 1; }\n",
    "g.c": "typedef struct H { int a; int b; } H; void h2(H *h) { h->a = 2; }\n",
}


def scan(d):
    agg = X.empty()
    for n, t in UNITS.items():
        p = os.path.join(d, n)
        open(p, "w").write(t)
        r = X.scan_unit([], p, d, n)
        assert not r["errors"], (n, r["errors"])
        X.merge(agg, r)
    return agg


def main():
    try:
        import clang.cindex as ci
        ci.Index.create()
    except Exception:  # noqa
        print("skip (no libclang)")
        return
    with tempfile.TemporaryDirectory() as d:
        d = os.path.realpath(d)
        agg = scan(d)
        out = io.StringIO()
        v = X.report(agg, out=out)
        t = out.getvalue()
        n = {i.split("|")[0]: i.split("|")[1:3] for i in agg["nodes"]}
        assert n["Other"] == ["8", "16"] and n["Mine"] == ["8", "8"], n
        assert v[("Sys",)] == "CRASH" and "linked" in t          # save: a pointer at +0x10, at +0x8
        assert v[("H",)] == "HARMLESS"
        assert v[("Mine", "Other")] == "WRONG", v                # id: +8 in one, +4 in the other
        assert "RAW\tSys\tc.c" in t and "LITERAL\tOther\t8 of 16" in t
        # the members of an anonymous union and of an unnamed struct count from the named struct's start
        acc = [k for i, a in agg["acc"].items() if i.startswith("Sys|") for k in a if k[5] == "p"]
        assert acc == [(24, 4, 48, 8, "P", "p")], acc
        assert {"App", "Stub"} == {x.split("|")[0] for x in agg["slots"]["P:state:0"]}
        assert n["Wide"] == ["12", "16"], n["Wide"]
        assert v[("Good", "Other")] == "HARMLESS" and v[("Bad", "Other")] != "HARMLESS", v
        # an identical scan has nothing new
        assert X.report(agg, out=io.StringIO()) == v
    print("hg_abi_crossing_tests: ok")


if __name__ == "__main__":
    main()
