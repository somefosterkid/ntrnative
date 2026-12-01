#!/usr/bin/env python3
"""Tests of tools/sweepcache.py (the sweep result cache) and its use in hg_app_sweep.run_play: a repeated play on an unchanged exe is
answered from the cache without a game run, any change of exe / play / env / save misses, a failure that depends on the machine's load
(hang, timeout) is never stored, the dir is kept small (TTL, MB cap)."""
import argparse
import io
import json
import os
import sys
import tarfile
import tempfile
import time
import unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hg_app_sweep  # noqa: E402
import sweepcache  # noqa: E402
from hg_sweep_wall_tests import CAPPED, HANG, fake_run  # noqa: E402


class CacheTests(unittest.TestCase):
    def setUp(self):
        self.t = tempfile.TemporaryDirectory()
        self.addCleanup(self.t.cleanup)
        self.env = mock.patch.dict(os.environ, {'BWPORT_SWEEP_CACHE': os.path.join(self.t.name, 'c')})
        self.env.start()
        self.addCleanup(self.env.stop)

    def src(self, **files):
        d = tempfile.mkdtemp(dir=self.t.name)
        for n, c in files.items():
            os.makedirs(os.path.dirname(os.path.join(d, n)), exist_ok=True)
            open(os.path.join(d, n), 'w').write(c)
        return d

    def test_roundtrip(self):
        k = sweepcache.key('a', 1, {'x': 2})
        self.assertIsNone(sweepcache.get(k, self.src()))
        self.assertTrue(sweepcache.put(k, self.src(**{'run.txt': 'hi', 'shots/a.png': 'png'}), {'row': [1, 2]}))
        d = tempfile.mkdtemp(dir=self.t.name)
        self.assertEqual(sweepcache.get(k, d), {'row': [1, 2]})
        self.assertEqual(open(os.path.join(d, 'shots', 'a.png')).read(), 'png')
        self.assertFalse(os.path.exists(os.path.join(d, 'row.json')))

    def test_key_changes(self):
        base = sweepcache.key('x', 'exe1', {'k': 'a'}, ['env'])
        self.assertEqual(base, sweepcache.key('x', 'exe1', {'k': 'a'}, ['env']))
        for other in (('x', 'exe2', {'k': 'a'}, ['env']), ('x', 'exe1', {'k': 'b'}, ['env']), ('x', 'exe1', {'k': 'a'}, ['env2'])):
            self.assertNotEqual(base, sweepcache.key(*other))

    def test_file_sha_by_content(self):
        p = os.path.join(self.t.name, 'exe')
        open(p, 'w').write('one')
        a = sweepcache.file_sha(p)
        open(p, 'w').write('two')
        os.utime(p, ns=(1, 2))
        self.assertNotEqual(a, sweepcache.file_sha(p))
        self.assertEqual(sweepcache.file_sha(p + '.none'), '')

    def test_damaged_entry_and_traversal(self):
        k = 'k' * 40
        os.makedirs(sweepcache.cache_dir())
        open(sweepcache._path(k), 'wb').write(b'not a tar')
        self.assertIsNone(sweepcache.get(k, self.src()))
        # a member named ../x is skipped, not written outside DEST
        with tarfile.open(sweepcache._path(k), 'w:gz') as t:
            for n, b in (('row.json', json.dumps({'r': 1}).encode()), ('../evil', b'x')):
                ti = tarfile.TarInfo(n)
                ti.size = len(b)
                t.addfile(ti, io.BytesIO(b))
        d = os.path.join(self.t.name, 'dest', 'in')
        os.makedirs(d)
        self.assertEqual(sweepcache.get(k, d), {'r': 1})
        self.assertFalse(os.path.exists(os.path.join(self.t.name, 'dest', 'evil')))

    def test_too_big_not_stored(self):
        with mock.patch.object(sweepcache, 'MAX_ENTRY', 10):
            self.assertFalse(sweepcache.put('b' * 40, self.src(big=os.urandom(5000).hex()), {}))
        self.assertEqual(os.listdir(sweepcache.cache_dir()), [])

    def test_prune_ttl_and_size(self):
        for i in range(4):
            sweepcache.put(f'{i:040d}', self.src(f=os.urandom(200000).hex()), {})
        old = sweepcache._path(f'{0:040d}')
        os.utime(old, (time.time() - 9 * 86400,) * 2)
        self.assertEqual(sweepcache.prune(days=7)[0], 3)               # the TTL drops the old one
        n, tot = sweepcache.prune(max_mb=0)                             # the cap drops the rest, least recently used first
        self.assertEqual((n, tot), (0, 0))


class RunPlayTests(unittest.TestCase):
    OK = 'warp 1700 5\nend 4800\n'

    def setUp(self):
        self.t = tempfile.TemporaryDirectory()
        self.addCleanup(self.t.cleanup)
        for k, v in (('BWPORT_SWEEP_CACHE', os.path.join(self.t.name, 'c')), ('BWPORT_SAVES', os.path.join(self.t.name, 's'))):
            p = mock.patch.dict(os.environ, {k: v})
            p.start()
            self.addCleanup(p.stop)
        os.makedirs(os.path.join(self.t.name, 's'))
        open(os.path.join(self.t.name, 's', 'hg-r30c.bin'), 'w').write('save')
        self.build = os.path.join(self.t.name, 'b')
        os.makedirs(self.build)
        open(os.path.join(self.build, 'bwport'), 'w').write('exe v1')
        self.out = os.path.join(self.t.name, 'o')

    def play(self, line, warp, p=None, build=None, no_cache=False):
        calls = []
        a = argparse.Namespace(out=self.out, build=build or self.build, reload='', shots=0, skip=4, heapcheck=None, no_cache=no_cache)
        p = p or hg_app_sweep.Play('x', 'X', 'a+60', warp=(1, 2, 3))
        with mock.patch('subprocess.run', fake_run(line, calls, warp=warp)):
            row, text = hg_app_sweep.run_play(a, p, 0, None)
        return row, calls

    def test_hit_after_ok_and_misses(self):
        row, calls = self.play(CAPPED, self.OK)
        self.assertEqual((row[2], len(calls)), ('ok', 1))
        row2, calls = self.play(CAPPED, self.OK)                                  # the same play on the same exe: no game run
        self.assertEqual((row2[:8], len(calls)), (row[:8], 0))
        self.assertTrue(os.path.exists(os.path.join(self.out, 'plays', 'x', 'warp.txt')))
        self.assertEqual(len(self.play(CAPPED, self.OK, no_cache=True)[1]), 1)    # --no-cache plays it
        open(os.path.join(self.build, 'bwport'), 'w').write('exe v2')             # another exe (a cov / asan build is one too)
        self.assertEqual(len(self.play(CAPPED, self.OK)[1]), 1)
        self.assertEqual(len(self.play(CAPPED, self.OK, p=hg_app_sweep.Play('x', 'X', 'a+61', warp=(1, 2, 3)))[1]), 1)   # another play
        with mock.patch.dict(os.environ, {'BWPORT_HG_X': '1'}):
            self.assertEqual(len(self.play(CAPPED, self.OK)[1]), 1)               # another environment
        open(os.path.join(self.t.name, 's', 'hg-r30c.bin'), 'w').write('save2')   # another save
        self.assertEqual(len(self.play(CAPPED, self.OK)[1]), 1)

    def test_load_dependent_verdicts_not_stored(self):
        for line, want in ((HANG, 'hang'), (CAPPED, 'timeout')):
            row, calls = self.play(line, 'warp 1700 5\n')
            row2, calls2 = self.play(line, 'warp 1700 5\n')
            self.assertEqual((row[2], row2[2], len(calls), len(calls2)), (want, want, 1, 1))

    def test_no_exe_no_cache(self):
        none = os.path.join(self.t.name, 'none')
        self.play(CAPPED, self.OK, build=none)
        self.assertEqual(len(self.play(CAPPED, self.OK, build=none)[1]), 1)


if __name__ == '__main__':
    unittest.main()
