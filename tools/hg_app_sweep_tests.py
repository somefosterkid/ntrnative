#!/usr/bin/env python3
"""tools/hg_app_sweep_tests.py: --shard I/N splits the play selection into N disjoint parts that cover it, and --merge joins the
shards' sweep.tsv + plays/ into the rows (and summary) a one-piece run writes."""
import argparse
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hg_app_sweep as S  # noqa: E402


class SlotJobsTests(unittest.TestCase):
    def test_follows_slot_share(self):
        self.assertEqual(S.slot_jobs({'NTR_SLOT_JOBS': '3'}), 3)
        for env in ({}, {'NTR_SLOT_JOBS': 'x'}, {'NTR_SLOT_JOBS': ''}):
            self.assertEqual(S.slot_jobs(env), 4)
        self.assertEqual(S.slot_jobs({'NTR_SLOT_JOBS': '0'}), 1)


class ShardTests(unittest.TestCase):
    def test_shard_partitions(self):
        ps = [p.id for p in S.plays()]
        self.assertEqual(S.shard(ps, None), ps)
        for n in (1, 2, 3, 5):
            parts = [S.shard(ps, '%d/%d' % (i, n)) for i in range(1, n + 1)]
            self.assertEqual(sorted(x for q in parts for x in q), sorted(ps))
            self.assertEqual(len({x for q in parts for x in q}), len(ps))
        self.assertEqual(S.shard(ps, '2/2'), ps[1::2])

    def test_shard_bad_spec(self):
        for bad in ('0/2', '3/2', 'x', '1/'):
            with self.assertRaises(SystemExit):
                S.shard([1, 2, 3], bad)

    def test_merge_rows_equal_one_piece_run(self):
        row = lambda i, v: '\t'.join([i, 'name ' + i, v, '100', 'top_' + i, '', 'yes', '', '5', '']) + '\n'
        ids = [p.id for p in S.plays()][:6]
        with tempfile.TemporaryDirectory() as t:
            dirs = []
            for k in (0, 1):
                d = os.path.join(t, 'shard%d' % k)
                os.makedirs(os.path.join(d, 'plays', ids[k]))
                open(os.path.join(d, 'plays', ids[k], 'run.txt'), 'w').write('x')
                with open(os.path.join(d, 'sweep.tsv'), 'w') as f:
                    f.write('\t'.join(S.HEAD) + '\n')
                    for i in reversed(ids[k::2]):      # completion order differs from id order
                        f.write(row(i, 'ok'))
                dirs.append(d)
            out = os.path.join(t, 'out')
            os.makedirs(os.path.join(out, 'plays'))
            S.merge(argparse.Namespace(out=out, merge=dirs, save=None))
            got = [l.split('\t')[0] for l in open(os.path.join(out, 'sweep.tsv'))][1:]
            self.assertEqual(got, sorted(ids))
            self.assertTrue(os.path.exists(os.path.join(out, 'plays', ids[0], 'run.txt')))
            self.assertTrue(os.path.exists(os.path.join(out, 'plays', ids[1], 'run.txt')))
            self.assertIn('%d plays, ok %d' % (len(ids), len(ids)), open(os.path.join(out, 'summary.txt')).read())


if __name__ == '__main__':
    unittest.main()
