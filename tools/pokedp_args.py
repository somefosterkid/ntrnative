#!/usr/bin/env python3
"""Diamond/Pearl: functions whose definition and whose callers' declaration disagree in a way that only a 64-bit host
shows. Every unit declares what it calls (a drafted piece as plain s32), so the linker joins declarations that the
compiler never compares. On the DS a pointer and an s32 are one register; here an s32 parameter or result cuts a
pointer in half, and a call with fewer arguments leaves the callee whatever the register held.

  TRUNC   a parameter or the result is a pointer on one side and a 32-bit (or smaller) number on the other
  ARITY   the caller passes fewer arguments than the definition takes (by its declaration, or by its call when it declares
          the function without a parameter list)
  RESULT  the caller reads a result that the definition does not give (void): an integer of garbage on the PC
  RESULTP the same, and the caller declares a pointer: a wild pointer on the PC
  RESULT0 the same, but no call in the unit reads the value (a statement of its own): harmless, nothing sees the garbage;
          not part of --check

    python3 tools/pokedp_args.py --work build/pokediamond [--games D] [-j N] [--units SUBSTR ...] > report.txt

One row per function and unit: kind, function, what differs (caller / definition), the defining unit, the calling unit.
A row needs a use in the unit: its C names the function somewhere besides the declaration."""
import argparse, collections, glob, multiprocessing, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))


def kind(t, K):
    """one letter for how a value travels: P pointer, 8 a 64-bit number, 4 a smaller number, V void, S anything else."""
    t = t.get_canonical()
    if t.kind in (K.POINTER, K.CONSTANTARRAY, K.INCOMPLETEARRAY, K.VARIABLEARRAY, K.FUNCTIONPROTO, K.FUNCTIONNOPROTO,
                  K.BLOCKPOINTER):
        return 'P'
    if t.kind == K.VOID:
        return 'V'
    if t.kind in (K.RECORD, K.FLOAT, K.DOUBLE, K.LONGDOUBLE, K.VECTOR):
        return 'S'
    return '8' if t.get_size() == 8 else '4'


def scan_unit(item):
    import clang.cindex as ci
    import hg_abi_crossing as X
    unit, args, src, root = item
    try:
        tu = ci.Index.create().parse(src, args=['-fsyntax-only', '--target=' + X.TARGET, '-Wno-everything',
                                                '-working-directory=' + root] + args + X.BUILTIN)
    except Exception as e:  # noqa
        return unit, None, str(e)
    K, out, refs, shorts = ci.TypeKind, {}, references(tu, ci), short_calls(tu, ci)
    for c in tu.cursor.get_children():
        if c.kind != ci.CursorKind.FUNCTION_DECL or c.storage_class == ci.StorageClass.STATIC:
            continue
        if c.type.kind == K.FUNCTIONNOPROTO and not c.is_definition():
            if c.spelling not in shorts:   # (no parameter list: the compiler checks nothing, so its shortest call speaks)
                continue
            args = shorts[c.spelling]
            out.setdefault((c.mangled_name or c.spelling).lstrip('\x01'), (False, kind(c.result_type, K) + ':' + args, c.spelling))
            continue
        name = (c.mangled_name or c.spelling).lstrip('\x01')
        d = c.is_definition()
        # only what the unit defines or its C refers to: a tree is 7400 units with thousands of declarations each, and a
        # second declaration of the same link name (an asm label) counts only when the C uses that one
        if c.spelling not in refs and (not d or in_header(c)):
            continue
        row = (d, kind(c.result_type, K) + ':' + ''.join(kind(a.type, K) for a in c.get_arguments()), c.spelling)
        if name not in out or d:
            out[name] = row
    sp = {r[2] for r in out.values()}
    return unit, (out, (set(), sp, used_results(tu, ci, src) & sp)), None


# ---- the text scan (default): the signatures as the C writes them, no compiler. A whole-tree clang parse of 7,400 units takes over
# half an hour (headers of the SDK in each); the shapes that cut a pointer are all in the unit's own text (a local prototype or
# a definition), and a type's kind comes from the typedefs of the tree's headers. An unknown type name is `S` (never a row).
BASIC = dict.fromkeys('u8 s8 u16 s16 u32 s32 int char short fx32 fx16 BOOL bool f32 float enum signed unsigned'.split(), '4')
BASIC.update(dict.fromkeys('u64 s64 uintptr_t intptr_t size_t ptrdiff_t long double'.split(), '8'))
BASIC['void'] = 'V'
TYPES, LINK = {}, {}   # LINK[unit]: the link name each name of the unit stands for (its own names header)
KEYWORDS = {'return', 'else', 'if', 'goto', 'case', 'while', 'for', 'switch', 'do', 'typedef', 'sizeof'}
QUAL = {'const', 'volatile', 'static', 'extern', 'register', 'inline', 'struct', 'union', 'enum', 'restrict'}
SIG = re.compile(r'^([A-Za-z_][\w \t*]*?[ \t*])\b(\w+)\s*\(((?:[^;{}()]|\([^()]*\))*)\)\s*([;{])', re.M)


def type_table(work):
    """{typedef name: kind letter or ('alias', base)} of the headers of the tree (SDK_PORT branches taken)"""
    import pokedp_dsoffsets as D
    t = {}
    pats = [(re.compile(r'typedef\s+[^;{}()]*\(\s*\*\s*(\w+)\s*\)\s*\([^;]*\)\s*;'), lambda m: 'P'),
            (re.compile(r'typedef\s+(struct|union|enum)\s*\w*\s*\{.*?^\}\s*(\w+)\s*;', re.M | re.S), None),
            (re.compile(r'typedef\s+(struct|union|enum)\s+\w+\s+(\w+)\s*;'), None),
            (re.compile(r'typedef\s+([\w \t]+?)\s*\*+\s*(?:const\s+)?(\w+)\s*;'), 'ptr'),
            (re.compile(r'typedef\s+([\w \t]+?)\s+(\w+)\s*(\[[^\]]*\])?\s*;'), 'alias')]
    for f in glob.glob(os.path.join(work, '**', '*.h'), recursive=True):
        s = D.host_text(open(f, errors='replace').read(), True)
        for m in pats[0][0].finditer(s):
            t[m[1]] = 'P'
        for m in pats[1][0].finditer(s):
            t.setdefault(m[2], '4' if m[1] == 'enum' else 'S')
        for m in pats[2][0].finditer(s):
            t.setdefault(m[2], '4' if m[1] == 'enum' else 'S')
        for m in pats[3][0].finditer(s):
            t[m[2]] = 'P'
        for m in pats[4][0].finditer(s):
            if not m[1].split()[0] in ('struct', 'union', 'enum') or len(m[1].split()) > 1:
                t.setdefault(m[2], 'P' if m[3] else ('alias', m[1]))
    return t


def kind_text(decl, name=True):
    """kind letter of a declaration's type text (a parameter `u8 *p`, a result `static s32`): P V 4 8 or S"""
    if '*' in decl or '[' in decl or '(' in decl:
        return 'P'
    w = [x for x in re.findall(r'\w+', decl) if x not in QUAL]
    if 'enum' in decl.split():
        return '4'
    if len(w) > 1 and name and not (w[0] in ('unsigned', 'signed', 'long', 'short') and len(w) == 2 and w[1] in BASIC):
        w = w[:-1]   # the parameter's name
    for x in w[::-1]:
        r, n = BASIC.get(x) or TYPES.get(x), 0
        while isinstance(r, tuple) and n < 8:   # (a typedef of a typedef)
            b = r[1].split()[-1]
            r, n = BASIC.get(b) or TYPES.get(b, 'S'), n + 1
        if r:
            return r
    return 'S'


def split_args(s):
    """the top-level pieces of a parameter or argument list"""
    out, d, cur = [], 0, ''
    for ch in s:
        d += ch in '([{'
        d -= ch in ')]}'
        if ch == ',' and d == 0:
            out.append(cur)
            cur = ''
        else:
            cur += ch
    return out + [cur] if cur.strip() else out


def sig_of(ret, params):
    ps = [p for p in split_args(params) if p.strip() not in ('void', '...')]
    return kind_text(ret, False) + ':' + ''.join(kind_text(p) for p in ps)


def call_text(text, i):
    """the argument text of the call whose `(` ends at text[i - 1]"""
    d, j = 1, i
    while j < len(text) and d:
        d += (text[j] == '(') - (text[j] == ')')
        j += 1
    return text[i:j - 1]


def call_dropped(text, i):
    """the call whose name starts at text[i] is a statement of its own (nobody reads its value)"""
    j = i - 1
    while j >= 0 and text[j] in ' \t\n':
        j -= 1
    if j < 0 or text[j] in ';{}:':
        return True
    if text[j] == ')':   # the end of `if (..)`, `while (..)`, `for (..)`: the call is the body
        d, k = 0, j
        while k >= 0:
            d += text[k] == ')'
            d -= text[k] == '('
            if d == 0:
                break
            k -= 1
        return bool(re.search(r'\b(if|while|for)\s*$', text[:k]))
    return bool(re.search(r'\b(else|do)\s*$', text[:j + 1]))


def text_scan(item):
    """one unit by its text: ({link name: (defined, kinds, spelling)}, (set(), names it declares, those whose result is read))"""
    unit, path, names = item
    import pokedp_dsoffsets as D
    try:
        raw = open(path, errors='replace').read()
        text = D.host_text(raw, True)
    except OSError as e:
        return unit, None, str(e)
    lk = dict(LINK.get(unit, {}))   # (the unit's own `#define a b` of a name counts as its link name too)
    for a, b in re.findall(r'(?m)^#define (\w+) ([A-Za-z_]\w*)[ \t]*$', raw):
        lk[a] = lk.get(b, b)
    out, noproto, decl = {}, set(), []
    sigs = [m for m in SIG.finditer(text) if not set(re.findall(r'\w+', m[1])) & KEYWORDS and '=' not in m[1]]
    local = {m[2] for m in sigs if 'static' in m[1].split()}   # (a name the unit makes static is its own, however it is declared again)
    for m in sigs:
        ret, name, params, end = m[1], m[2], m[3], m[4]
        if name in local:
            continue
        n = lk.get(name, name)
        d = end == '{'
        if not d and not params.strip():
            noproto.add(name)
        decl.append((m.start(), m.end()))
        if n not in out or d:
            out[n] = (d, sig_of(ret, params), name)
    body = text
    for a, b in reversed(decl):   # the declarations are not uses
        if text[b - 1] == ';':
            body = body[:a] + body[b:]
    words = set(re.findall(r'\b[A-Za-z_]\w*\b', re.sub(r'(?m)^[ \t]*#[ \t]*include.*$', '', body)))
    for name in noproto:   # (no parameter list: the compiler checks nothing, so the shortest call speaks)
        n = lk.get(name, name)
        calls = [len(split_args(call_text(body, m.end()))) for m in re.finditer(r'\b%s\s*\(' % re.escape(name), body)]
        if out[n][0]:
            continue
        if calls:
            out[n] = (False, out[n][1].split(':')[0] + ':' + 'S' * min(calls), name)
        else:
            del out[n]
    sp = {r[2] for r in out.values()}
    used = {nm for nm in sp for m in re.finditer(r'\b%s\s*\(' % re.escape(nm), body) if not call_dropped(body, m.start())}
    return unit, (out, (set(), words, used)), None


def in_header(c):
    return not c.location.file or c.location.file.name.endswith(('.h', '.inc'))


def references(tu, ci):
    """names of the functions that the unit's own C (not its headers) calls or names"""
    K, refs = ci.CursorKind, set()
    for c in tu.cursor.get_children():
        if in_header(c) or c.kind not in (K.FUNCTION_DECL, K.VAR_DECL):
            continue
        for k in c.walk_preorder():
            if k.kind == K.DECL_REF_EXPR and k.referenced is not None and k.referenced.kind == K.FUNCTION_DECL:
                refs.add(k.referenced.spelling)
    return refs


def used_results(tu, ci, src):
    """names of the functions whose call's value is read somewhere in the unit (a call that is a statement of its own does
    not read it: in a block, after a case or a label, as the body of an if or a loop without braces)"""
    K, used = ci.CursorKind, set()

    def statement(parent, i, n):
        """child i of parent's n is a statement, not an expression that parent reads"""
        return parent == K.COMPOUND_STMT or parent == K.IF_STMT and i > 0 or parent == K.DO_STMT and i == 0 or \
            i == n - 1 and i > 0 and parent in (K.WHILE_STMT, K.FOR_STMT, K.CASE_STMT) or \
            i == n - 1 and parent in (K.DEFAULT_STMT, K.LABEL_STMT)

    def walk(c, dropped):
        if c.kind == K.CALL_EXPR and c.referenced is not None and not dropped:
            used.add(c.referenced.spelling)
        ks = list(c.get_children())
        for i, k in enumerate(ks):
            walk(k, statement(c.kind, i, len(ks)))
    for c in tu.cursor.get_children():
        if c.kind == ci.CursorKind.FUNCTION_DECL and c.is_definition() and c.location.file and not c.location.file.name.endswith('.h'):
            walk(c, True)
    return used


def short_calls(tu, ci):
    """{function declared without a parameter list: the kinds of the arguments of its shortest call in the unit}"""
    CK, K, out = ci.CursorKind, ci.TypeKind, {}
    if not any(c.kind == CK.FUNCTION_DECL and c.type.kind == K.FUNCTIONNOPROTO for c in tu.cursor.get_children()):
        return out
    for c in tu.cursor.walk_preorder():
        if c.kind == CK.CALL_EXPR and c.referenced is not None and c.referenced.kind == CK.FUNCTION_DECL and \
                c.referenced.type.kind == K.FUNCTIONNOPROTO:
            a = ''.join(kind(x.type, K) for x in c.get_arguments())
            if len(a) < len(out.get(c.spelling, a + '4')):
                out[c.spelling] = a
    return out


def names(text):
    """the words of the C, so a row can be kept only for functions the unit uses (through its names header's #defines)"""
    words = set(re.findall(r'\b[A-Za-z_]\w*\b', text))
    body = re.sub(r'(?m)^(?:extern |static |const )*[A-Za-z_][\w \t*]*[ *](\w+)\([^;{]*\);', '', text)
    return words, set(re.findall(r'\b[A-Za-z_]\w*\b', body))


def defines(path):
    """{new name: old name} of a names header"""
    if not path or not os.path.exists(path):
        return {}
    with open(path, errors='replace') as f:
        t = f.read()
    d = {b: a for a, b in re.findall(r'(?m)^#define (\w+) (\w+)\s*$', t)}
    for l in re.findall(r'/\* symren: (.*?) \*/', t):
        d.update((x.split('=')[1], x.split('=')[0]) for x in l.replace(',', ' ').split())
    return d


def links(path):
    """{name the unit's C says: link name} from a names header (#define a b, symren a=b), chains followed"""
    d = {b: a for a, b in defines(path).items()}
    out = {}
    for a in d:
        b, seen = a, set()
        while b in d and b not in seen:
            seen.add(b)
            b = d[b]
        out[a] = b
    return out


def compare(res, ren):
    """the rows of {unit: (functions, (words, body words))}"""
    defs = {}
    for u, (fs, _w) in res.items():
        for n, (d, sig, _s) in fs.items():
            if d:
                defs.setdefault(n, (u, sig))
    rows = []
    for u, (fs, (_w, body, used)) in res.items():
        for n, (d, sig, sp) in fs.items():
            if d or n not in defs or sp not in body:
                continue
            du, ds = defs[n]
            (r, a), (dr, da) = sig.split(':'), ds.split(':')
            k = []
            if len(a) < len(da):
                k.append('ARITY')
            if any(sorted(x) == ['4', 'P'] for x in zip(a, da)) or sorted((r, dr)) == ['4', 'P']:
                k.append('TRUNC')
            if dr == 'V' and r != 'V':
                k.append(('RESULTP' if r == 'P' else 'RESULT') if sp in used else 'RESULT0')
            if k:
                rows.append(('+'.join(k), n, sig + ' / ' + ds, du, u))
    return sorted(rows)


def drop_unread(rows):
    """without RESULT0: a value nobody reads cannot go wrong; a row with no other kind goes"""
    out = []
    for r in rows:
        k = [x for x in r[0].split('+') if x != 'RESULT0']
        if k:
            out.append(('+'.join(k),) + tuple(r[1:]))
    return out


def load_allow(path):
    """{function: (kinds, reason)} from a file of `KINDS<TAB>function<TAB>reason` lines (KINDS: ARITY, TRUNC, RESULT joined by
    + or , or * for any; # starts a comment). A line without a reason is an error: every row kept is explained."""
    allow = {}
    with open(path) as f:
        for no, line in enumerate(f, 1):
            line = line.split('#', 1)[0].rstrip('\n') if line.lstrip().startswith('#') else line.rstrip('\n')
            if not line.strip():
                continue
            p = line.split('\t')
            if len(p) < 3 or not p[2].strip():
                raise SystemExit('%s:%d: KINDS<TAB>function<TAB>reason expected' % (path, no))
            allow[p[1].strip()] = (set(re.split(r'[+,]', p[0].strip())), p[2].strip())
    return allow


def apply_allow(rows, allow):
    """(rows still to look at, allow entries that matched nothing): a row is allowed when its function is listed and
    every one of its kinds is in the entry (or the entry is *)"""
    left, used = [], set()
    for r in rows:
        a = allow.get(r[1])
        if a and ('*' in a[0] or set(r[0].split('+')) <= a[0]):
            used.add(r[1])
        else:
            left.append(r)
    return left, sorted(set(allow) - used)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--work', default='build/pokediamond')
    ap.add_argument('--games', default='D')
    ap.add_argument('-j', type=int, default=min(8, int(os.environ.get('NTR_SLOT_JOBS', os.environ.get('BW_JOBS', 8)))),
                    help='workers, 270 MB each (default: at most 5, under 2 GB in total)')
    ap.add_argument('--units', nargs='*')
    ap.add_argument('--exact', action='store_true', help='read the units with clang (the types as the compiler has them; over half an hour)')
    ap.add_argument('--store', default=os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'port/game/dp_store'),
                    help="the port's own C files (hand-written definitions the pieces call), scanned as units of their own")
    ap.add_argument('--allow', help='file of rows that are known to be harmless, each with its reason')
    ap.add_argument('--check', action='store_true', help='exit 1 when a row is left after --allow')
    a = ap.parse_args()
    import pokedp_cc as C
    dp = os.path.abspath(a.work)
    items, ren = [], {}
    for u, g, args in C.table(dp, games=a.games):
        ren[u['file']] = defines(u['names'] and os.path.join(dp, u['names']))
        if a.exact:
            items.append((u['file'], [x for x in args if not x.startswith(('-W', '-fsyntax'))], os.path.join(dp, u['src']), dp))
        else:
            items.append((u['file'], os.path.join(dp, u['file']), None))
    scan = scan_unit
    if not a.exact:
        for u, g, args in C.table(dp, games=a.games):
            LINK[u['file']] = links(u['names'] and os.path.join(dp, u['names']))
        TYPES.update(type_table(dp))
        items += [('store/' + os.path.basename(f), f, None) for f in sorted(glob.glob(os.path.join(a.store, '*.c')))]
        scan = text_scan
    if a.units:
        items = [i for i in items if any(s in i[0] for s in a.units)]
    res, bad = {}, 0
    with multiprocessing.get_context('fork').Pool(a.j, maxtasksperchild=64) as p:
        for u, r, e in p.imap_unordered(scan, items, chunksize=8):
            if r is None:
                bad += 1
            else:
                res[u] = r
    rows = compare(res, ren)
    if a.allow or a.check:
        rows = drop_unread(rows)
    if a.allow:
        rows, stale = apply_allow(rows, load_allow(a.allow))
        for n in stale:
            print('allow entry matches nothing: %s' % n, file=sys.stderr)
    for r in rows:
        print('\t'.join(r))
    n = collections.Counter(r[0] for r in rows)
    print('# %d units, %d failed; %s' % (len(res), bad, ', '.join('%s %d' % x for x in sorted(n.items()))), file=sys.stderr)
    if a.check and rows:
        sys.exit(1)


if __name__ == '__main__':
    main()
