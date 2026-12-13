#!/usr/bin/env python3
"""Diamond/Pearl: does each piece's C call the functions that the ROM calls there?

A piece is Platinum's C with a names header that maps Platinum's names to the D/P functions. The DS build's bytes prove the
address of a call, not its name: the same address is another function in each overlay that loads there, and a C body that the
DS build does not use (a stand-in, a hand-written piece) is proven by nothing. A wrong name builds and links on the PC and runs
the wrong function. This reads, for every function the tree defines, the calls of its C (libclang, static and inline helpers
of the same unit expanded) and the BL/BLX targets and the function addresses in the literal pool of the same function in the ROM.

  CALL   the C calls a function that the ROM's function neither calls nor names
         (or a table of functions, a constant named by its address, has one that the ROM's table has not)
  TAB?   a table of functions that the ROM's functions which use it do not point to, or that the ROM's data has not at all
  OVL    the address is right, but the name is another overlay's function: the caller's own overlay has that address, or the
         named overlay cannot be in memory with the caller (one address range), or the ROM's other calls say which one is
  OVL?   the address is right and several overlays have a function there: neither the ROM's overlay loads nor its other calls say
         which one is in memory

Not reported (the last line counts them): a function with the same code in every overlay that is possible there, memset, memcpy
and GF_AssertFail (the DS compiler clears and copies small structs inline), a callee that the ROM has inlined (no call of the
ROM's function is left over, and those of the callee are all there), and a function in a table that the ROM's function points to:
its own overlay's or main's, or another overlay's beside that overlay's number (an application's entry points).

    python3 tools/pokedp_calls.py [--map SYMBOLS] [--rom ROM] [--work build/pokediamond] [--units SUBSTR ...] [--save FILE] [--load FILE]
        [--allow tools/pokedp_calls_allow.txt] [--check]

SYMBOLS: the decomp's symbol table, port/dp_symbols.tsv: name, region (arm9, ovN), address, size (tab separated).
One row per call: kind, function, what the C calls, its address, the ROM's targets that no call of the C accounts for, the unit.
--allow: rows judged from the ROM's code, each with its reason; --check: exit 1 when a row is left or a unit does not parse."""
import argparse, collections, json, multiprocessing, os, re, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


class Rom:
    """The modules of a ROM and a symbol table; region -1 is main, N overlay N."""

    def __init__(self, mods, syms, bss={}):
        self.mods = mods          # {region: (load address, image)}
        self.at = {}              # {(region, address): name}
        self.by = {}              # {name: (region, address, size)}
        self.size = {}            # {(region, address): size}
        for n, r, a, s in syms:
            self.by.setdefault(n, (r, a, s))
            self.at.setdefault((r, a), n)
            self.size.setdefault((r, a), s)
        self.where = collections.defaultdict(set)
        for (r, a) in self.at:
            self.where[a].add(r)
        self.span = {r: (b, b + len(i) + bss.get(r, 0)) for r, (b, i) in mods.items()}
        for r, a in sorted(self.size):
            self.size[(r, a)] = self.extent(r, a)
        self.loads = self.loaders()
        for n, (r, a, s) in self.by.items():
            self.by[n] = (r, a, max(s, self.size[(r, a)]))
        self.near = collections.defaultdict(collections.Counter)      # {overlay: {overlay that its code surely calls: how often}}
        for (r, a), s in self.size.items():
            if r >= 0:
                self.near[r].update(self.sure(r, a))
        self.user = collections.defaultdict(set)      # {main function: overlays and main functions whose code calls or names it}
        for (r, a), s in self.size.items():
            for x in self.targets(r, a, s) or () if r in mods else ():
                if (-1, x) in self.at and x != a:
                    self.user[x].add(r if r >= 0 else (a,))

    def extent(self, r, a):
        """the size of a Thumb function that the symbol table cuts at a label inside it: while the code runs on or branches past
        the end, the next symbol is a part of it, unless that one starts as a function (push with lr)"""
        n = self.size[(r, a)]
        base, img = self.mods.get(r, (0, b''))
        h = lambda x: struct.unpack_from('<H', img, x - base)[0]
        if a < base or a - base + n > len(img) or n < 2 or h(a) >> 8 != 0xB5:
            return n
        while True:
            pool, last, far, x = set(), 0, a, a
            while x < a + n - 1:
                v = h(x)
                if x not in pool and (v and v != 0x46C0 or last >> 8 not in (0xBD, 0x47) and last >> 11 != 0x1C):
                    last = v
                    if v >> 11 == 9:
                        p = ((x + 4) & ~3) + (v & 0xFF) * 4
                        pool |= {p, p + 2}
                    elif v >> 12 == 0xD and v >> 8 & 0xF < 14:
                        far = max(far, x + 4 + ((v & 0xFF ^ 0x80) - 0x80) * 2)
                    elif v >> 11 == 0x1C:
                        far = max(far, x + 4 + ((v & 0x7FF ^ 0x400) - 0x400) * 2)
                    elif v >> 11 == 0x1E:
                        x += 2
                x += 2
            ends = last >> 8 == 0xBD or last >> 7 == 0x8E or last >> 11 == 0x1C
            m = self.size.get((r, a + n))
            if ends and far < a + n or not m or a + n + m - base > len(img) or h(a + n) >> 8 == 0xB5:
                return n
            n += m

    def loaders(self):
        """{overlay: the overlays that its code loads}: calls of HandleLoadOverlay (or of a main function that only passes a number
        on to it) with a constant"""
        out, wrap = collections.defaultdict(set), {}
        load = self.by.get('HandleLoadOverlay', (-1, None))[1]
        for main in (True, False):
            for (r, a), n in self.size.items():
                if r not in self.mods or load is None or (r < 0) != main or not {load, *wrap} & (self.targets(r, a, n) or set()):
                    continue
                base, img = self.mods[r]
                h = struct.unpack_from('<%dH' % (n // 2), img, a - base)
                r0 = None
                for i, v in enumerate(h):
                    if v >> 8 == 0x20:                           # movs r0, #n
                        r0 = v & 255
                    elif v >> 8 == 0x48:                         # ldr r0, [pc, #n]
                        r0 = struct.unpack_from('<I', img, ((a + i * 2 + 4) & ~3) + (v & 255) * 4 - base)[0]
                    elif v >> 11 == 0x1E and i + 1 < len(h):
                        t = a + i * 2 + 4 + (((v & 0x7FF) ^ 0x400) - 0x400 << 12) + ((h[i + 1] & 0x7FF) << 1)
                        out[r] |= {r0} & set(self.mods) if t == load else wrap.get(t, set())
                        r0 = None
                    elif v == 0x4718 and main and n <= 16 and r0 in self.mods:      # bx r3: the whole function
                        wrap[a] = {r0}
        return out

    def with_(self, r, q):
        """overlay q is in memory with r by the ROM's load calls: r's code loads it, or it is, or has loaded, one of r's loaders"""
        up, todo = {r}, [r]
        while todo:
            x = todo.pop()
            for z, s in self.loads.items():
                if x in s and z >= 0 and z not in up:
                    up.add(z)
                    todo.append(z)
        return q in up or any(q in self.loads.get(z, ()) for z in up)

    def apart(self, r, q):
        """two overlays that are never in memory together: they share addresses"""
        (a, b), (c, d) = self.span.get(r, (0, 0)), self.span.get(q, (0, 0))
        return r != q and r >= 0 and q >= 0 and a < d and c < b

    def could(self, r, a):
        """the regions whose function a call of address a from region r can reach"""
        if {r, -1} & self.where[a]:
            return {r} if r in self.where[a] else {-1}
        return {q for q in self.where[a] if not self.apart(r, q)}

    def sure(self, r, a):
        """the other overlays that function a of region r calls at an address where no other one has a function"""
        out = []
        for x in self.targets(r, a, self.size[(r, a)]) or () if r in self.mods else ():
            c = self.could(r, x) if x in self.where else ()
            if len(c) == 1 and not c & {r, -1}:
                out += c
        return out

    def table(self, r, t):
        """{address: the words beside it} of the functions in the data that the literals t point to: a static table of the C's
        function (states; an application's three entry points and its overlay's number, where the table ends)"""
        out = {}
        for x in t:
            for q in {r, -1} & set(self.mods):
                b, i = self.mods[q]
                while not {r, -1} & self.where.get(x, set()) and x % 4 == 0 and b <= x < b + len(i):
                    w = [y[0] for y in struct.iter_unpack('<I', i[x - b:min(x - b + 32, len(i) & ~3)])]
                    if len(w) > 3 and all((w[3], y & ~1) in self.at for y in w[:3]):
                        w = w[:4]
                    f = {y & ~1: set(w) for y in w if y & ~1 in self.where and (y & 1 or y % 4 == 0 and (-1, y) in self.at)}
                    if not f:
                        break
                    out.update(f)
                    if len(w) < 8:
                        break
                    x += 32
        return out

    def above(self, f):
        """the overlays whose code reaches main's function f through main alone: they are in memory while it runs"""
        out, seen, todo = set(), {f}, [f]
        while todo:
            for u in self.user.get(todo.pop(), ()):
                if not isinstance(u, tuple):
                    out.add(u)
                elif u[0] not in seen:
                    seen.add(u[0])
                    todo.append(u[0])
        return out

    def choose(self, r, f, a):
        """could(r, a), cut down: for an overlay, to those that the load calls put in memory with it or that it surely calls; for
        function f of main, by what else it surely calls, then by the overlays that call f"""
        c = self.could(r, a)
        if r >= 0:
            return {q for q in c if self.near[r][q] or self.with_(r, q)} or c
        c = c & set(self.sure(r, f)) or c
        return {q for q in c if not any(self.apart(q, z) for z in self.above(f))} or c

    def same(self, r, q, a, seen=()):
        """regions r and q have the same function at a, down to what it calls in them"""
        if (r, q, a) in seen:
            return True
        n = self.size.get((r, a))
        if not n or (q, a) not in self.at or r not in self.mods or q not in self.mods:
            return False
        (b, i), (c, k) = self.mods[r], self.mods[q]
        if a < b or a < c or i[a - b:a - b + n] != k[a - c:a - c + n] or a - b + n > len(i):
            return False
        inside = lambda x: any(self.span[z][0] <= x < self.span[z][1] for z in (r, q))
        return all(self.same(r, q, x, seen + ((r, q, a),)) for x in self.targets(r, a, n) if inside(x))

    def find(self, name):
        """(region, address, size) of a link name: the table's, else the address in the name itself, else None"""
        if name in self.by:
            return self.by[name]
        m = re.match(r'^(?:ov(\d\d)|MOD(\d\d)|sub|FUN)_(0[12][0-9A-Fa-f]{6})$', name)
        if not m:
            return None
        r, a = int(m[1] or m[2] or -1), int(m[3], 16)
        return self.by.get(self.at.get((r, a)), (r, a, 0))

    def name(self, region, a):
        """the name of address a as seen from region"""
        for r in (region, -1):
            if (r, a) in self.at:
                return self.at[(r, a)]
        w = sorted(self.where.get(a, ()))
        return '|'.join(self.at[(r, a)] for r in w[:3]) or '%08X' % a

    def targets(self, region, a, size):
        """{address} that the code at a calls or names in its literal pool; None: not in the image"""
        base, img = self.mods.get(region, (0, b''))
        o = a - base
        if o < 0 or size <= 0 or o + size > len(img):
            return None
        code, out = img[o:o + size], set()
        w = [x[0] for x in struct.iter_unpack('<I', code[:size & ~3])]
        if a % 4 == 0 and size >= 4 and sum(x >> 28 == 0xE and x & 0xF800F800 != 0xE800F000 for x in w) * 2 > len(w):     # ARM (not BLXs)
            for i, x in enumerate(w):
                if x >> 25 == 0x7D or (x >> 24) & 0xF == 0xB or (x >> 24) & 0xF == 0xA:
                    d = ((x & 0xFFFFFF) ^ 0x800000) - 0x800000
                    out.add(a + i * 4 + 8 + d * 4 + (2 if x >> 25 == 0x7D and x >> 24 & 1 else 0))
                if x & 0xF7F0000 == 0x51F0000 and x >> 28 != 0xF:
                    p = i * 4 + 8 + (x & 0xFFF if x >> 23 & 1 else -(x & 0xFFF))
                    if 0 <= p <= size - 4:
                        out.add(struct.unpack_from('<I', code, p)[0] & ~1)
            return out
        h = [x[0] for x in struct.iter_unpack('<H', code[:size & ~1])]
        pool, i = set(), 0
        while i < len(h):
            pc = a + i * 2
            if i in pool:
                i += 1
                continue
            x = h[i]
            if x >> 11 == 9:                                  # ldr rX, [pc, #n]
                p = ((pc + 4) & ~3) + (x & 0xFF) * 4 - a
                if 0 <= p <= size - 4:
                    pool |= {p // 2, p // 2 + 1}
                    out.add(struct.unpack_from('<I', code, p)[0] & ~1)
            elif x >> 11 == 0x1E and i + 1 < len(h) and h[i + 1] >> 11 in (0x1F, 0x1D):
                d = ((x & 0x7FF) ^ 0x400) - 0x400
                t = pc + 4 + (d << 12) + ((h[i + 1] & 0x7FF) << 1)
                out.add(t & ~3 if h[i + 1] >> 11 == 0x1D else t)
                i += 1
            i += 1
        return out


def read_map(path):
    out = []
    for l in open(path):
        p = l.rstrip('\n').split('\t')
        m = re.match(r'^(?:arm9|ov(\d+))$', p[1]) if len(p) > 3 else None
        if m and re.match(r'^[0-9A-Fa-f]{8}$', p[2]) and p[3].isdigit():
            out.append((p[0], int(m[1]) if m[1] else -1, int(p[2], 16) & ~1, int(p[3])))
    return out


def read_rom(path):
    import rom_modules as R
    with open(path, 'rb') as f:
        rom = f.read()
    ovt, n = struct.unpack_from('<2I', rom, 0x50)
    load = {struct.unpack_from('<I', rom, e)[0]: struct.unpack_from('<I', rom, e + 4)[0] for e in range(ovt, ovt + n, 32)}
    mods = {i: (load[i], img) for i, img in R.overlays(rom)}
    mods[-1] = (struct.unpack_from('<I', rom, 0x28)[0], R.arm9(rom))
    return mods, {struct.unpack_from('<I', rom, e)[0]: struct.unpack_from('<I', rom, e + 12)[0] for e in range(ovt, ovt + n, 32)}


def calls(tu, ci):
    """{link name: [calls [(link name, line)], functions it only names [(link name, line)]]} of the unit's own functions and
    of the headers' helpers that they reach: the thousands of others would fill the parent's memory.
    'data NAME': [[], functions] of a table named by its address; 'table NAME': [[(the unit's functions that use it, 0)],
    functions] of any other one (a static one that nothing uses is left out)"""
    K, out = ci.CursorKind, {}
    users = collections.defaultdict(set)      # {variable: functions and variables that name it}

    def link(c):
        return (c.mangled_name or c.spelling).lstrip('\x01')

    def walk(c, f, skip, n):
        for k in c.get_children():
            s = None
            if k.kind == K.DECL_REF_EXPR and k.referenced is not None and k.referenced.kind == K.VAR_DECL:
                users[link(k.referenced)].add(n)
            if k.kind == K.CALL_EXPR and k.referenced is not None and k.referenced.kind == K.FUNCTION_DECL:
                f[0].append((link(k.referenced), k.location.line))
                s = k.referenced.hash
            elif k.kind == K.DECL_REF_EXPR and k.referenced is not None and k.referenced.kind == K.FUNCTION_DECL \
                    and k.referenced.hash != skip:
                f[1].append((link(k.referenced), k.location.line))
            # (the callee is the call's first child, under casts)
            walk(k, f, s if s is not None else (skip if k.kind in (K.UNEXPOSED_EXPR, K.PAREN_EXPR) else None), n)
    defs = {link(c): c for c in tu.cursor.get_children() if c.kind == K.FUNCTION_DECL and c.is_definition()}
    todo = [n for n, c in defs.items() if c.location.file and not c.location.file.name.endswith(('.h', '.inc'))]
    while todo:
        n = todo.pop()
        if n not in out:
            f = out[n] = [[], []]
            walk(defs[n], f, None, n)
            todo += [x for k in f for x, _ in k if x in defs]
    tabs = {}
    for c in tu.cursor.get_children():
        if c.kind == K.VAR_DECL and c.is_definition():
            f = [[], []]
            walk(c, f, None, link(c))
            if f[1]:
                tabs[link(c)] = f[1], c.storage_class == ci.StorageClass.STATIC
    for n, (f, static) in tabs.items():
        if DATA.match(n):
            out['data ' + n] = [[], f]
            continue
        by, todo = set(), [n]
        while todo:      # (through a table of tables)
            for u in users.get(todo.pop(), set()) - by:
                by.add(u)
                todo.append(u)
        by = sorted(u for u in by if u in out)
        if by or not static:
            out['table ' + n] = [[(u, 0) for u in by], f]
    return out


DATA = re.compile(r'^(?:UNK|(?:data_)?ov(\d\d))_(0[12][0-9A-Fa-f]{6})$')      # (a table named by its address)


def compare_table(name, users, refs, rom, u):
    """rows of a table without an address: it is at the one in the unit's name (X__data_LABEL.c), at one that a function which
    uses it has in its literal pool, or where the ROM's data has it whole; the rows of the address with the fewest"""
    m = re.search(r'__data_(\w+)\.c$', u)
    m = m and DATA.match(m[1])
    if m and compare_data(name, refs, rom, u, (int(m[1] or -1), int(m[2], 16))) == []:
        return []
    at = [x for x in map(rom.find, users) if x and x[2]]
    best = None
    for r, f, n in at:
        for q in {r, -1}:
            for x in sorted(rom.targets(r, f, n) or ()):
                d = compare_data(name, refs, rom, u, (q, x)) if x % 4 == 0 else None
                if d is not None and (best is None or len(d) < len(best)):
                    best = d
    if best or best is None:
        # (a table that another table points to, or a field of a struct: only a whole match counts)
        t = [rom.find(x) for x, _ in refs if rom.find(x)]
        for q, (b, i) in sorted(rom.mods.items()) if len(t) > 1 else ():
            for v in (t[0][1], t[0][1] | 1):
                o = i.find(struct.pack('<I', v))
                while o >= 0:
                    if o % 4 == 0 and compare_data(name, refs, rom, u, (q, b + o)) == []:
                        return [('TAB?', name, t and refs[0][0], '%s:%08X' % ('main' if q < 0 else 'ov%02d' % q, b + o),
                                 ' '.join(users) or '-', u)] if at else []
                    o = i.find(struct.pack('<I', v), o + 1)
    return best


def compare_data(name, refs, rom, u, at=None):
    """rows of a table of functions: each is in the ROM's table, in the same order, and of an overlay that can be meant there"""
    if not at:
        m = DATA.match(name)
        at = int(m[1] or -1), int(m[2], 16)
    r, a = at
    b, i = rom.mods.get(r, (0, b''))
    if not b <= a < b + len(i) - 3:
        return None
    w = struct.unpack_from('<%dI' % min(len(refs) * 32, (b + len(i) - a) // 4), i, a - b)
    rows, at = [], 0
    for x, line in refs:
        t = rom.find(x)
        if not t:
            continue
        k = next((j for j in range(at, len(w)) if w[j] & ~1 == t[1]), None)
        row = (x, '%s:%08X' % ('main' if t[0] < 0 else 'ov%02d' % t[0], t[1]))
        if k is None:
            rows.append(('CALL', name) + row + (' '.join(rom.name(r, y & ~1) for y in w[at:at + 4] if y & ~1 in rom.where) or '-', u))
            continue
        at = k + 1
        c = rom.could(r, t[1])
        if t[0] not in (r, -1) and c != {t[0]} and t[0] not in w[max(0, k - 4):k + 4] and not all(rom.same(t[0], q, t[1]) for q in c):
            rows.append(('OVL?' if t[0] in c else 'OVL', name) + row + (' '.join(rom.at[(q, t[1])] for q in sorted(c) if q != t[0]), u))
    return rows


ROM, SAVE = None, False      # (the workers' copies, by fork)


def scan_unit(item):
    import clang.cindex as ci
    import hg_abi_crossing as X
    unit, args, src, root = item
    try:
        tu = ci.Index.create().parse(src, args=['-fsyntax-only', '--target=' + X.TARGET, '-Wno-everything',
                                                '-working-directory=' + root] + args + X.BUILTIN)
    except Exception as e:  # noqa
        return unit, None, str(e)
    fs = calls(tu, ci)
    return unit, (fs if SAVE else None, compare({unit: fs}, ROM)), None


def flat(fs, name, has, seen=()):      # (fs also has 'data X' and 'table X': no function's name)
    """the calls and names of a function, with those of the unit's own functions that the ROM has inlined there:
    [(callee, line, the unit's function it comes from or '')]"""
    out = []
    for kind in (0, 1):
        for n, line in fs[name][kind]:
            if n in fs and n not in seen and n != name and not has(n):
                out += [(x, y, z or n) for x, y, z in flat(fs, n, has, seen + (name,))]
            else:
                out.append((n, line, ''))
    return out


INLINE = {'memset', 'memcpy', 'GF_AssertFail'}


def compare(res, rom):
    """(rows, functions compared, callees without an address, functions without one, {why: harmless rows})"""
    rows, n, none, lost, fine = [], 0, set(), set(), collections.Counter()
    for u, fs in sorted(res.items()):
        for f in fs:
            if f.startswith('data '):
                d = compare_data(f[5:], fs[f][1], rom, u)
                fine['tables compared'] += d is not None
                rows += d or []
                continue
            if f.startswith('table '):
                d = compare_table(f[6:], [x for x, _ in fs[f][0]], fs[f][1], rom, u)
                fine['tables compared'] += d is not None
                if d is None:
                    rows.append(('TAB?', f[6:], fs[f][1][0][0], '-', ' '.join(x for x, _ in fs[f][0]) or '-', u))
                rows += d or []
                continue
            at = rom.find(f)
            if f.startswith('inline_'):      # a header's helper, in every unit that includes it
                continue
            if not at or not at[2]:
                lost.add(f)
                continue
            t = rom.targets(*at)
            if t is None:
                continue
            n += 1
            tab = rom.table(at[0], t)

            def has(x):
                w = rom.find(x)
                return bool(w) and (w[1] in t or w[1] in tab)
            cs = flat(fs, f, has)
            known = {rom.find(x)[1] for x, _, _ in cs if rom.find(x)}
            over = {x for x in t - known if x in rom.where}
            left = [rom.name(at[0], x) for x in sorted(over)]
            nest = [rom.targets(r, y, rom.size[(r, y)]) or () for y in over for r in (at[0], -1) if (r, y) in rom.size]
            for x, line, by in sorted(set(cs), key=lambda y: (y[1], y[0], y[2])):
                w = rom.find(x)
                if not w:
                    none.add(x)
                    continue
                if x == f or w[1] == at[1]:
                    continue
                row = (x, '%s:%08X' % ('main' if w[0] < 0 else 'ov%02d' % w[0], w[1]))
                if w[1] not in t:
                    its = {y for y in rom.targets(*w) or () if y in rom.where}
                    if x in INLINE or its and its <= t and over <= its:
                        fine['inlined'] += 1
                    elif by and not rom.find(by) and any(w[1] in y for y in nest):
                        fine['one call deeper'] += 1
                    elif w[1] in tab and (w[0] in (-1, at[0]) or w[0] in tab[w[1]]):
                        fine['in its table'] += 1
                    else:
                        rows.append(('CALL', f) + row + (' '.join(left) or '-', u))
                elif w[0] not in (at[0], -1):
                    c = rom.choose(at[0], at[1], w[1])
                    if c == {w[0]}:
                        fine['only that overlay is loaded with it'] += at[0] >= 0 and len(rom.could(at[0], w[1])) > 1
                        continue
                    if all(rom.same(w[0], r, w[1]) for r in c - {w[0]}):
                        fine['same code'] += 1
                        continue
                    rows.append(('OVL?' if w[0] in c else 'OVL', f) + row
                                + (' '.join(rom.at[(r, w[1])] for r in sorted(c) if r != w[0]), u))
    return once(rows), n, none, lost, fine


def once(rows):
    """a function in several units: one row"""
    seen = {}
    for r in rows:
        seen.setdefault(tuple(r[:5]), r)
    return list(seen.values())


def load_allow(path):
    """{(kind, function, callee): reason} from lines KIND<TAB>function<TAB>callee<TAB>reason; # starts a comment. A line whose
    reason starts with OPEN is not judged: its row is reported"""
    allow = {}
    with open(path) as f:
        for no, line in enumerate(f, 1):
            if not line.strip() or line.startswith('#'):
                continue
            p = line.rstrip('\n').split('\t')
            if len(p) != 4 or not all(x.strip() for x in p) or tuple(p[:3]) in allow:
                raise SystemExit('%s:%d: KIND<TAB>function<TAB>callee<TAB>reason expected, each row once' % (path, no))
            allow[tuple(p[:3])] = p[3]
    return {k: v for k, v in allow.items() if not v.startswith('OPEN')}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--map', default=os.path.join(ROOT, 'port/dp_symbols.tsv'))
    ap.add_argument('--rom', default=os.path.join(ROOT, 'orig/baserom_d_us.nds'))
    ap.add_argument('--work', default='build/pokediamond')
    ap.add_argument('-j', type=int, default=min(5, int(os.environ.get('NTR_SLOT_JOBS', os.environ.get('BW_JOBS', 8)))),
                    help='workers, 270 MB each (default: at most 5, under 2 GB in total)')
    ap.add_argument('--units', nargs='*')
    ap.add_argument('--save', help='write what the C calls (the slow half) to a JSON file')
    ap.add_argument('--load', help='read it from there; --units then names the units to read again')
    ap.add_argument('--lost', action='store_true', help='list the functions that the symbol table lacks')
    ap.add_argument('--allow', help='file of the rows that are right or harmless, each with its reason')
    ap.add_argument('--check', action='store_true', help='exit 1 when a row is left after --allow')
    a = ap.parse_args()
    allow = load_allow(a.allow) if a.allow else {}
    global ROM, SAVE
    mods, bss = read_rom(a.rom)
    ROM, SAVE = Rom(mods, read_map(a.map), bss), bool(a.save)
    rows, n, none, lost, units, bad, again, fine = [], 0, set(), set(), 0, 0, set(), collections.Counter()

    def add(r):
        nonlocal n, units
        rows.extend(r[0])
        n += r[1]
        none.update(r[2])
        lost.update(r[3])
        fine.update(r[4])
        units += 1
    out = open(a.save, 'w') if a.save else None      # (one JSON line per unit, written as it comes)
    if not a.load or a.units:
        import pokedp_cc as C
        dp = os.path.abspath(a.work)
        items = [(u['file'], [x for x in args if not x.startswith(('-W', '-fsyntax'))], os.path.join(dp, u['src']), dp)
                 for u, g, args in C.table(dp, games='D') if not a.units or any(s in u['file'] for s in a.units)]
        again = {i[0] for i in items}
        with multiprocessing.get_context('fork').Pool(a.j, maxtasksperchild=4) as p:
            for u, r, e in p.imap_unordered(scan_unit, items, chunksize=8):
                if r is None:
                    bad += 1
                    continue
                add(r[1])
                if out:
                    out.write(json.dumps([u, r[0]]) + '\n')
    if a.load:
        with open(a.load) as f:
            for l in f:
                u, fs = json.loads(l)
                if u not in again:
                    add(compare({u: fs}, ROM))
                    if out:
                        out.write(l)
    if out:
        out.close()
    rows = once(sorted(rows, key=lambda r: r[5]))
    if not a.units:
        for k in sorted(set(allow) - {r[:3] for r in rows}):
            print('allow entry matches nothing: ' + ' '.join(k), file=sys.stderr)
    rows = [r for r in rows if r[:3] not in allow]
    for r in rows:
        print('\t'.join(r))
    k = collections.Counter(r[0] for r in rows)
    print('# %d units (%d failed), %d functions compared; %s; not reported: %s; without an address: %d functions (not compared), %d callees' % (
        units, bad, n, ', '.join('%s %d' % x for x in sorted(k.items())) or 'no rows',
        ', '.join('%s %d' % x for x in sorted(fine.items())) or 'none', len(lost), len(none)), file=sys.stderr)
    if a.lost:
        print('\n'.join('# no address: ' + x for x in sorted(lost)), file=sys.stderr)
    if a.check and (rows or bad or not n):
        sys.exit(1)


if __name__ == '__main__':
    main()
