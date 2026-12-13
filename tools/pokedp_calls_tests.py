#!/usr/bin/env python3
"""Tests for tools/pokedp_calls.py: the call targets of made-up code against what a made-up unit calls."""
import contextlib, io, json, os, struct, sys, tempfile, unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pokedp_calls as P  # noqa: E402


def bl(pc, to):
    d = to - pc - 4
    return struct.pack('<2H', 0xF000 | d >> 12 & 0x7FF, 0xF800 | d >> 1 & 0x7FF)


# main at 02000000: caller (bl callee; ldr r3, [pc, #0]; bx r3; .word tail|1), callee, tail, other
CODE = bl(0x02000000, 0x02000010) + struct.pack('<4H', 0x4B00, 0x4718, 0x0021, 0x0200) + b'\0' * 4 + b'\x70\x47\0\0' * 12
SYMS = [('caller', -1, 0x02000000, 12), ('callee', -1, 0x02000010, 4), ('tail', -1, 0x02000020, 4), ('other', -1, 0x02000030, 4)]


class Tests(unittest.TestCase):
    def rom(self, mods=None, syms=()):
        return P.Rom({-1: (0x02000000, CODE), **(mods or {})}, SYMS + list(syms))

    def test_targets(self):
        self.assertEqual(self.rom().targets(-1, 0x02000000, 12), {0x02000010, 0x02000020})
        self.assertIsNone(self.rom().targets(5, 0x02000000, 12))

    def test_call(self):
        unit = {'caller': [[('callee', 3), ('helper', 4)], []], 'helper': [[('tail', 9)], []]}
        rows, n, none, lost, fine = P.compare({'u.c': unit}, self.rom())
        self.assertEqual((rows, n, lost), ([], 1, {'helper'}))       # (the helper is inlined in the ROM)
        unit['caller'][0][0] = ('other', 3)
        rows = P.compare({'u.c': unit}, self.rom())[0]
        self.assertEqual(rows, [('CALL', 'caller', 'other', 'main:02000030', 'callee', 'u.c')])

    def test_inlined(self):
        # `other` is not called, but its one call is there and nothing else is left over: the ROM has it inlined
        code = CODE[:0x30] + bl(0x02000030, 0x02000010) + CODE[0x34:]
        unit = {'caller': [[('other', 3), ('tail', 4), ('memset', 5)], []]}
        rom = self.rom({-1: (0x02000000, code)}, [('memset', -1, 0x02000038, 4)])
        rows, _, _, _, fine = P.compare({'u.c': unit}, rom)
        self.assertEqual((rows, fine), ([], {'inlined': 2}))
        unit['caller'][0][1] = ('memset', 4)          # now `tail` is left over
        self.assertEqual([r[:3] for r in P.compare({'u.c': unit}, rom)[0]], [('CALL', 'caller', 'other')])

    RET, NOP = b'\x70\x47\0\0', b'\xc0\x46\x70\x47'   # (bx lr; nop, bx lr)

    def overlay(self, name, mods, syms, user='user'):
        return P.compare({'u.c': {user: [[(name, 1)], []]}}, self.rom(mods, syms))

    def test_overlay(self):
        # two overlays at one address; the caller is in the second
        mods = {1: (0x02100000, self.RET), 2: (0x02100000, self.NOP + bl(0x02100004, 0x02100000))}
        syms = [('one', 1, 0x02100000, 4), ('two', 2, 0x02100000, 4), ('user', 2, 0x02100004, 4)]
        self.assertEqual(self.overlay('two', mods, syms)[0], [])
        self.assertEqual(self.overlay('one', mods, syms)[0], [('OVL', 'user', 'one', 'ov01:02100000', 'two', 'u.c')])
        mods[1] = (0x02100000, self.NOP)              # the same code in both: harmless
        self.assertEqual(self.overlay('one', mods, syms)[::4], ([], {'same code': 1}))

    def test_overlay_apart(self):
        # the caller's overlay 3 lies over overlay 1 (by its bss alone): its call can only mean overlay 2
        mods = {1: (0x02100000, self.RET), 2: (0x02100000, self.NOP), 3: (0x02100010, bl(0x02100010, 0x02100000))}
        syms = [('one', 1, 0x02100000, 4), ('two', 2, 0x02100000, 4), ('user', 3, 0x02100010, 4)]
        look = lambda n, bss: P.compare({'u.c': {'user': [[(n, 1)], []]}}, P.Rom({-1: (0x02000000, CODE), **mods}, syms, bss))[0]
        self.assertEqual([r[0] for r in look('one', {})], ['OVL?'])
        self.assertEqual([r[0] for r in look('one', {1: 0x20})], ['OVL'])
        self.assertEqual(look('two', {1: 0x20}), [])

    def test_overlay_near(self):
        # both could be there; the caller's overlay calls two more functions that only overlay 2 has
        mods = {1: (0x02100000, self.RET + b'\0' * 8), 2: (0x02100000, self.NOP * 3),
                3: (0x02200000, b''.join(bl(0x02200000 + i, 0x02100000 + i) for i in (0, 4, 8)))}
        syms = [('one', 1, 0x02100000, 4), ('user', 3, 0x02200000, 4), ('more', 3, 0x02200004, 8)]
        syms += [('two%d' % i, 2, 0x02100000 + i, 4) for i in (0, 4, 8)]
        self.assertEqual([r[0] for r in self.overlay('one', mods, syms)[0]], ['OVL'])
        self.assertEqual(self.overlay('two0', mods, syms)[0], [])
        self.assertEqual([r[0] for r in self.overlay('one', mods, syms[:2] + syms[3:5])[0]], ['OVL?'])

    def test_overlay_callers(self):
        # main's `caller` calls 02100000, where overlays 1 and 2 have a function; overlay 3, which lies over 1, calls `caller`
        code = bl(0x02000000, 0x02100000) + CODE[4:]
        mods = {-1: (0x02000000, code), 1: (0x02100000, self.RET * 8), 2: (0x02100000, self.NOP), 3: (0x02100010, bl(0x02100010, 0x02000000))}
        syms = [('one', 1, 0x02100000, 4), ('two', 2, 0x02100000, 4), ('user', 3, 0x02100010, 4)]
        kind = lambda n, s: [r[0] for r in self.overlay(n, mods, s, 'caller')[0]]
        self.assertEqual((kind('one', syms), kind('two', syms)), (['OVL'], []))
        self.assertEqual(kind('one', syms[:2]), ['OVL?'])

    def check(self, callee, allow=''):
        """the exit code of --check on a saved scan in which `caller` calls `callee`, and what it printed"""
        with tempfile.TemporaryDirectory() as d:
            with open(d + '/calls', 'w') as f:
                f.write(json.dumps(['u.c', {'caller': [[(callee, 3), ('tail', 4)], []]}]) + '\n')
            with open(d + '/allow', 'w') as f:
                f.write('# judged\n' + allow)
            out = io.StringIO()
            with mock.patch.object(P, 'read_rom', lambda p: ({-1: (0x02000000, CODE)}, {})), mock.patch.object(P, 'read_map', lambda p: SYMS), \
                    mock.patch.object(sys, 'argv', ['x', '--load', d + '/calls', '--check', '--allow', d + '/allow']), \
                    contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
                try:
                    P.main()
                except SystemExit as e:
                    return e.code, out.getvalue()
                return 0, out.getvalue()

    def test_check(self):
        self.assertEqual(self.check('callee')[0], 0)
        code, out = self.check('other')               # the planted fault: a wrong name
        self.assertEqual(code, 1)
        self.assertIn('CALL\tcaller\tother\tmain:02000030\tcallee\tu.c', out)
        self.assertEqual(self.check('other', 'CALL\tcaller\tother\tthe reason\n')[0], 0)
        self.assertEqual(self.check('other', 'CALL\tcaller\ttail\tanother callee\n')[0], 1)
        self.assertIn('matches nothing: CALL caller tail', self.check('callee', 'CALL\tcaller\ttail\tstale\n')[1])
        self.assertIn('expected', self.check('callee', 'CALL\tcaller\tother\n')[0])       # (no reason)

    def test_table(self):
        # `caller`'s literal points to {one, 1}: an application of overlay 1, which overlay 2 has a function for too
        code = CODE[:8] + struct.pack('<I', 0x02000040) + CODE[12:] + b'\0' * (0x40 - len(CODE)) + struct.pack("<9I", 0x02100001, 1, *[0] * 7)
        mods = {-1: (0x02000000, code), 1: (0x02100000, self.RET), 2: (0x02100000, self.NOP)}
        syms = [('one', 1, 0x02100000, 4), ('two', 2, 0x02100000, 4)]
        self.assertEqual(self.overlay('one', mods, syms, 'caller')[0], [])
        self.assertEqual([r[:3] for r in self.overlay('two', mods, syms, 'caller')[0]], [('CALL', 'caller', 'two')])

    def test_data(self):
        mods = {1: (0x02100000, struct.pack('<8I', 12, 0x02000011, 0x02000021, 0x02200001, 0, 0, 0, 0)), 2: (0x02200000, self.RET),
                3: (0x02200000, self.NOP)}
        rom = self.rom(mods, [('two', 2, 0x02200000, 4), ('three', 3, 0x02200000, 4)])
        rows = lambda *n: [r[:3] for r in P.compare({'u.c': {'data ov01_02100000': [[], [(x, 1) for x in n]]}}, rom)[0]]
        self.assertEqual(rows('callee', 'tail'), [])
        self.assertEqual(rows('tail', 'callee'), [('CALL', 'ov01_02100000', 'callee')])       # (swapped)
        self.assertEqual(rows('other'), [('CALL', 'ov01_02100000', 'other')])
        self.assertEqual(rows('callee', 'three'), [('OVL?', 'ov01_02100000', 'three')])

    def test_table_by_its_user(self):
        # `user`'s literal points to a table of two functions; another table of the data has the same two in the other order
        data = struct.pack('<8I', 0x02000011, 0x02000021, 0, 0, 0x02000021, 0x02000011, 0, 0)
        mods = {1: (0x02100000, struct.pack('<2HI', 0x4B00, 0x4718, 0x02100008) + data)}
        rom = self.rom(mods, [('user', 1, 0x02100000, 8)])
        rows = lambda by, *n: [r[:3] for r in P.compare({'u.c': {'table sTable': [[(x, 0) for x in by], [(x, 1) for x in n]]}}, rom)[0]]
        self.assertEqual(rows(['user'], 'callee', 'tail'), [])
        self.assertEqual(rows(['user'], 'tail', 'other'), [('CALL', 'sTable', 'other')])
        self.assertEqual(rows([], 'tail', 'callee'), [])
        self.assertEqual(rows([], 'tail', 'other'), [('TAB?', 'sTable', 'tail')])
        one = {'table sTable': [[], [('tail', 1)]]}      # (one function is too little to look for; the unit's name has the address)
        self.assertEqual([len(P.compare({u: one}, rom)[0]) for u in ('p__data_ov01_02100018.c', 'p__x.c')], [0, 1])

    def test_arm(self):
        # a Thumb function of BLXs only is no ARM code, though each one's second half starts with 0xE
        blx = lambda pc, to: struct.pack('<2H', 0xF000, 0xE800 | (to - ((pc + 4) & ~3)) >> 1)
        code = b''.join(blx(0x02000000 + i, 0x02000010) for i in (0, 4, 8)) + b'\0' * 4 + self.RET
        rom = P.Rom({-1: (0x02000000, code)}, [('f', -1, 0x02000000, 12), ('g', -1, 0x02000010, 4)])
        self.assertEqual(rom.targets(-1, 0x02000000, 12), {0x02000010})

    def test_cut_function(self):
        # push {lr}; bl callee | (a label the table has as a function) bl tail; pop {pc} | the next one
        code = CODE[:0x40] + struct.pack('<2H', 0xB500, 0x1C00) + bl(0x02000044, 0x02000010) + bl(0x02000048, 0x02000020)
        code += struct.pack('<2H', 0xBD00, 0) + struct.pack('<2H', 0xB500, 0xBD00)
        syms = [('cut', -1, 0x02000040, 8), ('label', -1, 0x02000048, 8), ('next', -1, 0x02000050, 4)]
        rom = P.Rom({-1: (0x02000000, code)}, SYMS + syms)
        self.assertEqual((rom.find('cut')[2], rom.find('next')[2]), (16, 4))

    def test_loads(self):
        # overlay 3 loads 1 through a main function, 1 loads 4; 2 is never with them
        load = struct.pack('<4H', 0x4B01, 0x2001, 0x4718, 0) + struct.pack('<I', 0x02000021)     # r3 = tail, r0 = 1; bx r3
        code = CODE[:0x40] + load
        mods = {-1: (0x02000000, code), 1: (0x02100000, struct.pack('<2H', 0x2004, 0) + bl(0x02100004, 0x02000020)), 2: (0x02100000, self.NOP),
                3: (0x02200000, bl(0x02200000, 0x02000040)), 4: (0x02300000, self.RET)}
        syms = [('caller', -1, 0x02000000, 12), ('HandleLoadOverlay', -1, 0x02000020, 4), ('loadOne', -1, 0x02000040, 12)]
        syms += [('one', 1, 0x02100000, 8), ('two', 2, 0x02100000, 4), ('three', 3, 0x02200000, 4), ('four', 4, 0x02300000, 4)]
        rom = P.Rom(mods, syms)
        self.assertEqual({k: v for k, v in rom.loads.items() if k >= 0 and v}, {1: {4}, 3: {1}})
        self.assertTrue(rom.with_(4, 3) and rom.with_(3, 1) and not rom.with_(3, 2))
        self.assertEqual(rom.choose(3, 0x02200000, 0x02100000), {1})

    def test_open(self):
        with tempfile.NamedTemporaryFile('w', suffix='.txt') as f:
            f.write('CALL\ta\tb\tOPEN: later\nCALL\ta\tc\tread\n')
            f.flush()
            self.assertEqual(P.load_allow(f.name), {('CALL', 'a', 'c'): 'read'})

    def test_name(self):
        r = self.rom()
        self.assertEqual(r.find('ov12_0223E734'), (12, 0x0223E734, 0))
        self.assertIsNone(r.find('Nothing'))


if __name__ == '__main__':
    unittest.main()
