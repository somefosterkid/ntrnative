#!/usr/bin/env python3
"""tools/pokedp_args.py: which declaration mismatches make a row."""
import os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pokedp_args as A  # noqa: E402


def unit(words, used=None, **fs):
    return {n: (d, sig, n) for n, (d, sig) in fs.items()}, (set(words), set(words), set(words if used is None else used))


def main():
    d = unit([], f=(True, 'P:P4'), g=(True, 'V:4'), h=(True, '4:44'), k=(True, '4:8'))
    rows = A.compare({'def.c': d, 'cut.c': unit('f', f=(False, '4:P4')), 'ok.c': unit('fg', f=(False, 'P:P4'), g=(False, 'V:4')),
                      'few.c': unit('h', h=(False, '4:4')), 'res.c': unit('g', g=(False, '4:4')),
                      'unused.c': unit('', f=(False, '4:44'))}, {})
    rows += A.compare({'def.c': d, 'ign.c': unit('g', used='', g=(False, '4:4'))}, {})
    got = {(r[0], r[1], r[4]) for r in rows}
    want = {('TRUNC', 'f', 'cut.c'), ('ARITY', 'h', 'few.c'), ('RESULT', 'g', 'res.c'), ('RESULT0', 'g', 'ign.c')}
    assert got == want, got
    # a value nobody reads is no row once an allow file or --check is in play
    got = A.drop_unread([('RESULT0', 'g', '', 'd', 'u'), ('ARITY+RESULT0', 'h', '', 'd', 'u'), ('RESULT', 'k', '', 'd', 'u')])
    assert [(r[0], r[1]) for r in got] == [('ARITY', 'h'), ('RESULT', 'k')], got
    # the allow file: a listed function with all its kinds is dropped, a new kind or an unlisted function stays
    import tempfile
    with tempfile.TemporaryDirectory() as t:
        p = os.path.join(t, 'allow.txt')
        with open(p, 'w') as f:
            f.write('# comment\nARITY\th\tthe callee never reads the missing argument\nTRUNC,RESULT\tf\tfar side only\nARITY\tnone\tx\n')
        left, stale = A.apply_allow(rows_for_allow(), A.load_allow(p))
        assert [(r[0], r[1]) for r in left] == [('TRUNC+ARITY', 'f'), ('ARITY', 'g')], left
        assert stale == ['none'], stale
        with open(p, 'w') as f:
            f.write('ARITY\th\n')
        try:
            A.load_allow(p)
            raise AssertionError('a line without a reason must fail')
        except SystemExit:
            pass
    text_tests()
    print('pokedp_args tests: ok')


def text_tests():
    """the text scan: signatures as the C writes them, no compiler"""
    import tempfile
    A.TYPES.clear(); A.TYPES.update({'Handle': 'P', 'Id': ('alias', 'u32'), 'Obj': 'S'})
    assert A.kind_text('void *') == 'P' and A.kind_text('static s32', False) == '4' and A.kind_text('void', False) == 'V'
    assert A.kind_text('u8 *p') == 'P' and A.kind_text('u8 buf[4]') == 'P' and A.kind_text('void (*cb)(int)') == 'P'
    assert A.kind_text('Handle h') == 'P' and A.kind_text('Id id') == '4' and A.kind_text('Obj o') == 'S'
    assert A.kind_text('s32') == '4' and A.kind_text('unsigned int n') == '4' and A.kind_text('enum E e') == '4' and A.kind_text('u64 x') == '8'
    assert A.sig_of('s32', 'void *a, s32 b, ...') == '4:P4' and A.sig_of('void', 'void') == 'V:'
    t = 'a(); if (x)\n  b();\nelse c();\nr = d(); e: f();'
    assert [A.call_dropped(t, t.index(n + '(')) for n in 'abcdf'] == [True, True, True, False, True]
    with tempfile.TemporaryDirectory() as d:
        def unit_file(name, text):
            p = os.path.join(d, name)
            os.makedirs(os.path.dirname(p), exist_ok=True)
            open(p, 'w').write(text)
            return (name, p, None)
        res = {}
        A.LINK['cut.c'] = {'New': 'Old'}   # (the unit's names header: its New is the link name Old)
        for it in (unit_file('def.c', 'void *Get(void *p, s32 n) {\n    return p;\n}\nvoid Set(Handle h) {\n}\ns32 Old(void *p) {\n    return 0;\n}\n'),
                   unit_file('cut.c', 's32 Get(s32 p, s32 n);\nvoid Set(s32 h);\nvoid New(s32 p);\nvoid g(s32 x) {\n    Get(x, 1);\n    Set(x);\n    New(x);\n}\n'),
                   unit_file('store/s.c', 'void *Get(void *p);\nvoid h(void) {\n    Get(0);\n}\n'),
                   unit_file('inc.c', '#include "Get.h"\ns32 Get(s32 p);\n'),
                   unit_file('own.c', '#define Set Other\nvoid Set(s32 h);\nvoid z(void) {\n    Set(1);\n}\n'),
                   unit_file('static.c', 'static s32 Get(s32 p) {\n    return p;\n}\n#ifdef SDK_PORT\nvoid Set(Handle h);\n#else\nvoid Set(s32 h);\n#endif\n')):
            u, r, e = A.text_scan(it)
            res[u] = r
        rows = A.compare(res, {})
        got = {(r[1], r[0]) for r in rows}
        assert ('Get', 'TRUNC+RESULTP') in got or ('Get', 'TRUNC') in got, got
        assert ('Set', 'TRUNC') in got and ('Old', 'TRUNC') in got, got   # (Old: through its symren name New)
        assert not any(r[4] in ('inc.c', 'own.c') for r in rows), rows   # (a name in an #include path is no use; an own #define is another link name)
        assert not any(r[4] == 'static.c' for r in rows), rows           # (a static function, and the port's branch)
        assert any(r[4] == 'store/s.c' and r[1] == 'Get' and 'ARITY' in r[0] for r in rows), rows   # (a dp_store file is a unit too)
        res['cut.c'] = A.text_scan(unit_file('cut.c', 's32 Get(s32 p, s32 n);\nvoid k(void) {\n}\n'))[1]
        assert not [r for r in A.compare(res, {}) if r[4] == 'cut.c'], 'a declaration nobody uses is no row'


def rows_for_allow():
    return [('ARITY', 'h', '', 'd.c', 'a.c'), ('TRUNC', 'f', '', 'd.c', 'a.c'), ('TRUNC+ARITY', 'f', '', 'd.c', 'b.c'), ('ARITY', 'g', '', 'd.c', 'c.c')]


if __name__ == '__main__':
    main()
