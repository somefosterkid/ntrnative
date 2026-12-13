#!/usr/bin/env python3
"""tools/battle_sweep_tests.py: unit tests of the sweep core (no game): the dynamic queue claims each unit once, --pairs parsing,
case lists, the watchdog ending a process whose V-blank counter stands still, the report."""
import argparse
import base64
import gzip
import os
import signal
import subprocess
import sys
import tempfile
import threading
import time
import unittest
import unittest.mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import battle_sweep as bs  # noqa: E402
import battle_sweep_hg as hg  # noqa: E402
import battle_sweep_pt as pt  # noqa: E402
import battle_sweep_bw as bw  # noqa: E402


class FakeExe:
    def __init__(self, pid, frames):
        self.pid, self.frames, self.i = pid, frames, 0

    def find(self):
        return self.pid

    def frame(self):
        v = self.frames[min(self.i, len(self.frames) - 1)]
        self.i += 1
        return v


class Cases(unittest.TestCase):
    def test_partner_covers_every_move_once_per_side(self):
        ps = [bs.foe_partner(m, 467) for m in range(1, 468)]
        self.assertEqual(sorted(ps), list(range(1, 468)))

    def test_worker_count_follows_slot_share(self):
        """tl4: env NTR_SLOT_JOBS -> worker count; submit leaves -j to each shard's own slot (a literal 4 baked in before)"""
        a = argparse.Namespace(j=None)
        self.assertEqual(bs.jobs(a, {'NTR_SLOT_JOBS': '3'}), 3)
        self.assertEqual(bs.jobs(a, {}), 4)
        self.assertEqual(bs.jobs(a, {'NTR_SLOT_JOBS': 'x'}), 4)
        self.assertEqual(bs.jobs(argparse.Namespace(j=2), {'NTR_SLOT_JOBS': '9'}), 2)
        self.assertEqual(bs.submit_j(a), '"${NTR_SLOT_JOBS:-4}"')
        self.assertEqual(bs.submit_j(argparse.Namespace(j=2)), 2)

    def test_pairs(self):
        c = bs.make_pairs('464:150@161/5,86:150')
        self.assertEqual(c[0], ('p464-150@161L5', 'moves', 464, 150, '161/5'))
        self.assertEqual(c[1][4], '')
        with self.assertRaises(SystemExit):
            bs.make_pairs('x')

    def test_isolate_reads_pairs_keys(self):
        seen = []
        orig = bs.run_batch
        bs.run_batch = lambda a, ad, kind, cases, slot, rec: (seen.append(cases[0]), rec(dict(outcome='ok')))
        try:
            rows = [dict(case='p433-153@161L5', kind='moves', outcome='hang')]
            a = argparse.Namespace(j=1, pairs='433:153@161/5')
            bs.isolate(a, bw, rows, lambda r: None)
        finally:
            bs.run_batch = orig
        self.assertEqual(rows[0]['culprit'], 'state')
        self.assertEqual([c[2:] for c in seen], [(433, bw.HARMLESS, '161/5'), (bw.HARMLESS, 153, '161/5')])

    def test_pair_env_sets_the_foe_species(self):
        a = argparse.Namespace()
        env = hg.instance_env('moves', [('p464-150@161L5', 'moves', 464, 150, '161/5')], a)
        self.assertIn(':161/5:', env['BWPORT_HG_TESTBATTLE'])
        self.assertEqual(env['BWPORT_HG_TESTLIST'], '464:150')

    def test_decode_rows_survives_a_cut_line(self):
        good = base64.b64encode(gzip.compress(b'a\tb\nc\td\n')).decode()
        self.assertEqual(bs.decode_rows('BSROWS ' + good), ['a\tb', 'c\td'])
        self.assertEqual(bs.decode_rows('BSROWS ' + good[:-9]), [])
        self.assertEqual(bs.decode_rows('BSROWS ' + good[:7] + '\x00\x00' + good[7:]), ['a\tb', 'c\td'])
        self.assertEqual(bs.decode_rows('BSROWS'), [])

    def test_drop_off_machines(self):
        sh = [['bd', '3'], ['laptop', '1']]
        self.assertEqual(bs.drop_off(sh, ''), sh)
        self.assertEqual(bs.drop_off(sh, 'bd'), [['laptop', '1']])
        self.assertEqual(bs.drop_off(sh, 'bd,laptop'), [])

    def test_submit_short_shard_retried_and_counted(self):
        """tl2 11-27: a shard of an unreachable machine (rc 3, no rows) is run again elsewhere; expected vs got is printed"""
        import contextlib
        import io
        import shlex
        stub = r"""
import sys, base64, gzip, re
sys.path.insert(0, TOOLS)
import battle_sweep as bs, battle_sweep_hg as hg
ar = sys.argv[1:]; on = ar[ar.index("--on") + 1]; inner = ar[ar.index("--cmd") + 1]
if on in BAD: sys.exit(3)
g = lambda k: re.search(k + r" (\S+)", inner).group(1)
cs = bs.shard_slice(bs.make_cases(hg, "moves", bs.parse_ids(g("--ids"), hg.MAX_MOVE)), g("--shard"), g("--weights"))
tsv = "".join(chr(9).join([c[0], "moves", "ok", "9", "", "", "", "", "", "1"]) + chr(10) for c in cs)
print("BSROWS " + base64.b64encode(gzip.compress(tsv.encode())).decode())
"""
        with tempfile.TemporaryDirectory() as t:
            def submit(bad, retries):
                path = os.path.join(t, 'stub.py')
                open(path, 'w').write(f'BAD = {bad!r}' + chr(10) + f'TOOLS = {os.path.dirname(os.path.abspath(__file__))!r}' + chr(10) + stub)
                out = os.path.join(t, 'out%d' % len(bad) + str(retries))
                a = argparse.Namespace(out=out, shards='bd:3,laptop:1', adapter='hg', game='heartgold', what='moves', ids='1-40', j=1,
                                       batch=12, case_frames=8000, watchdog=90, isolate=False, pairs=None, limit=0, keep_work=False,
                                       commit='HEAD', wait=1, cwd=None, progress=0, remote_out=None, retries=retries)
                env = dict(os.environ, BATTLE_SWEEP_RUNNER=f'{shlex.quote(sys.executable)} {shlex.quote(path)}', BATTLE_SWEEP_OFF='')
                buf = io.StringIO()
                with unittest.mock.patch.dict(os.environ, env), contextlib.redirect_stdout(buf):
                    rc = bs.cmd_submit(a, hg)
                return rc, buf.getvalue(), len(bs.load_rows(out))
            rc, txt, n = submit(['bd'], 0)   # no retry: loud, rc 1
            self.assertEqual((rc, n), (1, 10), txt)
            self.assertIn('rows: expected 40, got 10', txt)
            self.assertIn('SHORT BY 30', txt)
            rc, txt, n = submit(['bd'], 2)   # retried on laptop: complete
            self.assertEqual((rc, n), (0, 40), txt)
            self.assertIn('RETRY 1/2', txt)
            self.assertIn('rows: expected 40, got 40', txt)
            rc, txt, n = submit(['bd', 'laptop', 'local'], 2)   # every machine lost: still loud
            self.assertEqual((rc, n), (1, 0), txt)

    def test_take_batch(self):
        cs = [('m1', 'moves', 1, 2), ('m2', 'moves', 2, 3), ('m3', 'moves', 3, 4)]
        self.assertEqual(len(bs.take_batch(cs, 2)), 2)
        self.assertEqual(len(bs.take_batch([('p1', 'moves', 1, 2, '161/5')] + cs, 5)), 1)

    def test_shard_slices_cover(self):
        cs = list(range(467))
        parts = [bs.shard_slice(cs, f'{i}/3', '3,3,1') for i in (1, 2, 3)]
        self.assertEqual(sum(parts, []), cs)
        self.assertGreater(len(parts[0]), len(parts[2]) * 2)


class Queue(unittest.TestCase):
    def test_merge_of_shards_equals_unsharded(self):
        rows = [dict(case=f'm{i}-{i}', kind='moves', outcome='crash' if i % 7 == 0 else 'ok', frames='10', top='f' if i % 7 == 0 else '',
                     bt_id='b' if i % 7 == 0 else '', backtrace='x', culprit='', prev='', wall_s='1') for i in range(1, 41)]
        cs = [(r['case'], 'moves', i + 1, i + 1) for i, r in enumerate(rows)]

        def write(d, rs):
            os.makedirs(os.path.join(d, 'runs'), exist_ok=True)
            with open(os.path.join(d, 'results.tsv'), 'w') as f:
                f.write('\t'.join(bs.HEAD) + '\n')
                for r in rs:
                    f.write('\t'.join(str(r[h]) for h in bs.HEAD) + '\n')
        with tempfile.TemporaryDirectory() as t:
            one, m = os.path.join(t, 'one'), os.path.join(t, 'merged')
            write(one, rows)
            dirs = []
            for i in (1, 2, 3):
                keys = {c[0] for c in bs.shard_slice(cs, f'{i}/3', '3,3,1')}
                dirs.append(os.path.join(t, f's{i}'))
                write(dirs[-1], [r for r in rows if r['case'] in keys])
            a = argparse.Namespace(out=m, merge=dirs, case_frames=8000)
            bs.cmd_merge(a, hg)
            self.assertEqual(open(os.path.join(m, 'results.tsv')).read(), open(os.path.join(one, 'results.tsv')).read())
            a1 = argparse.Namespace(out=one, case_frames=8000)
            self.assertEqual(open(os.path.join(m, 'summary.txt')).read(), bs.summarize(a1, hg))

    def test_claim_once_across_threads(self):
        with tempfile.TemporaryDirectory() as d:
            won = []
            lock = threading.Lock()

            def go():
                for k in range(200):
                    if bs.claim(d, f'm{k}-{k}'):
                        with lock:
                            won.append(k)
            ts = [threading.Thread(target=go) for _ in range(8)]
            [t.start() for t in ts]
            [t.join() for t in ts]
            self.assertEqual(sorted(won), list(range(200)))


def stand_in():
    """a process in place of port_run; SIGINT at its default (a background shell's commands inherit it ignored)"""
    return subprocess.Popen(['sleep', '120'], start_new_session=True,
                            preexec_fn=lambda: signal.signal(signal.SIGINT, signal.SIG_DFL))


class Watchdog(unittest.TestCase):
    def run_fake(self, frames, secs, **kw):
        a = argparse.Namespace(watchdog=secs, max_log=300)
        with tempfile.TemporaryDirectory() as d:
            log = os.path.join(d, 'log.txt')
            open(log, 'w').close()
            p = stand_in()
            real = bs._frame_reader
            bs._frame_reader = lambda pid: FakeExe(pid, frames)
            try:
                t0 = time.time()
                why = bs.watch_run(a, p, log)
                return why, time.time() - t0, p.poll()
            finally:
                bs._frame_reader = real
                try:
                    os.killpg(p.pid, 9)
                except OSError:
                    pass

    def test_frozen_counter_is_killed(self):
        why, wall, rc = self.run_fake([5, 6, 7, 8, 8], 3)
        self.assertIn('no V-blank for', why)
        self.assertIsNotNone(rc)
        self.assertLess(wall, 40)

    def test_boot_gets_three_times_the_limit(self):
        # the counter never starts (0): 3x the limit before it is a hang
        why, wall, rc = self.run_fake([0], 2)
        self.assertIn('no V-blank for', why)
        self.assertGreaterEqual(wall, 5)

    def test_spam_log_is_killed(self):
        a = argparse.Namespace(watchdog=1000, max_log=1)
        with tempfile.TemporaryDirectory() as d:
            log = os.path.join(d, 'log.txt')
            with open(log, 'wb') as f:
                f.write(b'x' * (2 * 1048576))
            p = stand_in()
            real = bs._frame_reader
            bs._frame_reader = lambda pid: FakeExe(pid, [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20])
            try:
                why = bs.watch_run(a, p, log)
            finally:
                bs._frame_reader = real
                try:
                    os.killpg(p.pid, 9)
                except OSError:
                    pass
            self.assertIn('log over', why)


class ShardWorkDir(unittest.TestCase):
    """a --rows shard removes its bs-* work dir when it ends (also on failure); --keep-work and other dirs stay"""

    def go(self, name, rows=True, keep=False, boom=False):
        with tempfile.TemporaryDirectory() as d:
            out = os.path.join(d, name)
            a = argparse.Namespace(out=out, rows=rows, keep_work=keep)

            def core(a, ad):
                os.makedirs(os.path.join(a.out, 'runs'))

                if boom:
                    raise RuntimeError('x')
                return 0
            old, bs.run_core = bs.run_core, core
            old_sig = signal.getsignal(signal.SIGTERM)
            try:
                try:
                    bs.cmd_run(a, None)
                except RuntimeError:
                    pass
            finally:
                bs.run_core = old
                signal.signal(signal.SIGTERM, old_sig)
            return os.path.exists(out)

    def test_removed_when_done(self):
        self.assertFalse(self.go('bs-0101-1a'))

    def test_removed_on_failure(self):
        self.assertFalse(self.go('bs-0101-1a', boom=True))

    def test_keep_work(self):
        self.assertTrue(self.go('bs-0101-1a', keep=True))

    def test_other_dirs_and_non_rows_runs_stay(self):
        self.assertTrue(self.go('results'))
        self.assertTrue(self.go('bs-repro', rows=False))


class Resume(unittest.TestCase):
    def rows(self, d, outcomes):
        with open(os.path.join(d, 'results.tsv'), 'w') as f:
            f.write('\t'.join(bs.HEAD) + '\n')
            for i, o in enumerate(outcomes):
                f.write('\t'.join([f'm{i}', 'moves', o] + [''] * (len(bs.HEAD) - 3)) + '\n')

    def test_harness_rows_are_not_done(self):
        with tempfile.TemporaryDirectory() as d:
            self.rows(d, ['ok', 'harness', 'crash', 'harness'])
            self.assertEqual(bs.drop_harness_rows(d), 2)
            self.assertEqual([r['case'] for r in bs.load_rows(d)], ['m0', 'm2'])
            self.assertEqual(bs.drop_harness_rows(d), 0)   # nothing left to drop: the file is untouched

    def test_all_harness_stale_dir_runs_everything_again(self):
        with tempfile.TemporaryDirectory() as d:
            self.rows(d, ['harness'] * 5)
            bs.drop_harness_rows(d)
            done = {r['case'] for r in bs.load_rows(d)}
            self.assertEqual([c for c in ('m0', 'm1', 'm2', 'm3', 'm4') if c not in done], ['m0', 'm1', 'm2', 'm3', 'm4'])

    def test_no_table_is_fine(self):
        with tempfile.TemporaryDirectory() as d:
            self.assertEqual(bs.drop_harness_rows(d), 0)


class Progress(unittest.TestCase):
    def test_write_progress_only_with_a_path(self):
        with tempfile.TemporaryDirectory() as d:
            p = os.path.join(d, 'progress')
            bs.write_progress('[5s] 3/9 cases', p)
            bs.write_progress('[9s] 6/9 cases', p)
            self.assertEqual(open(p).read(), '[9s] 6/9 cases\n')
            os.environ.pop('NTR_PROGRESS', None)
            bs.write_progress('x')   # no path, no env: nothing happens

    def test_peek_progress_asks_the_runner_for_the_runs_progress_file(self):
        with tempfile.TemporaryDirectory() as d:
            runner = os.path.join(d, 'fake_runner.sh')
            with open(runner, 'w') as f:
                f.write('#!/bin/sh\n[ "$1" = --peek ] && [ "$2" = lc-1-ab ] && [ "$3" = progress ] && echo "[40s] 7/20 cases (worker 1)"\n')
            os.chmod(runner, 0o755)
            log = os.path.join(d, 'shard-1a.log')
            self.assertEqual(bs.peek_progress([runner], log), '')   # no log yet
            open(log, 'w').write('hqjob: hq-9 queued\n')
            self.assertEqual(bs.peek_progress([runner], log), '')   # no run id yet
            open(log, 'a').write('lp_route: lc-1-ab: commit 123456789 (x)\n')
            self.assertEqual(bs.peek_progress([runner], log), '[40s] 7/20 cases (worker 1)')
            self.assertEqual(bs.peek_progress([os.path.join(d, 'missing')], log), '')


class Report(unittest.TestCase):
    def test_labels(self):
        self.assertIn('our move 86', bs.case_label(hg, 'm86-150'))
        self.assertIn('THUNDER_WAVE', bs.case_label(hg, 'm86-150')) if hg.names()[0] else None
        self.assertIn('foe species 16', bs.case_label(hg, 'f16'))


class PtAdapter(unittest.TestCase):
    def test_env(self):
        a = argparse.Namespace(game='heartgold', save=None)
        pt.configure(a)
        self.assertEqual(a.game, 'platinum')
        env = pt.instance_env('moves', [('m1-2', 'moves', 1, 2), ('m3-4', 'moves', 3, 4)], a)
        self.assertEqual(env['BWPORT_PT_TESTLIST'], '1:2,3:4')
        self.assertTrue(env['BWPORT_PT_TESTBATTLE'].endswith(':2,2,2,2'))
        self.assertFalse([k for k in env if 'HG' in k])
        env = pt.instance_env('species-foe', [('f16', 'species-foe', 16)], a)
        self.assertEqual((env['BWPORT_PT_TESTBATTLE'], env['BWPORT_PT_TESTSLOT']), ('151:100:150,33,247,94:16/50', 'stop'))

    def test_logs(self):
        self.assertTrue(pt.species_ok('test: moves done (0) at V-blank 2100\n'))
        self.assertEqual(pt.species_frames('test: battle over at V-blank 2100\n'), '2100')
        self.assertFalse(pt.battle_started('nothing'))

    def test_names(self):
        mv, sp = pt.names()
        if mv:
            self.assertEqual((mv[1], sp[1], sp[493]), ('POUND', 'BULBASAUR', 'ARCEUS'))
        self.assertIn('--family', pt.RUNNER_ARGS)


class BwAdapterTests(unittest.TestCase):
    def test_env_and_names(self):
        a = argparse.Namespace(game='heartgold', save=None, what='moves')
        bw.configure(a)
        self.assertEqual(a.game, 'black')
        env = bw.instance_env('moves', [('m1-2', 'moves', 1, 2), ('m3-4', 'moves', 3, 4)], a)
        self.assertEqual((env['BWPORT_BW_TESTLIST'], env['BWPORT_BW_TESTBATTLE']), ('1:2,3:4', '151:50'))
        env = bw.instance_env('species-foe', [('f16', 'species-foe', 16)], a)
        self.assertEqual((env['BWPORT_BW_TESTBATTLE'], env['BWPORT_BW_TESTSLOT']), ('16:50', 'stop'))
        self.assertFalse([k for k in env if '_PT_' in k or '_HG_' in k])
        mv, sp = bw.names()
        if mv:
            self.assertEqual((mv[1], sp[1], sp[649]), ('POUND', 'BULBASAUR', 'GENESECT'))
        self.assertEqual((bw.MAX_MOVE, bw.MAX_SPECIES), (559, 649))


if __name__ == '__main__':
    unittest.main()
