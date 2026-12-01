#!/usr/bin/env python3
"""Tests for play_pin.py:  python3 tools/play_pin_tests.py   (prints "ok" per test, exits 1 on a failure)"""
import glob
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import play_pin as P  # noqa: E402
import play_script  # noqa: E402


def test_precedence():
    assert P.pinned({}) == P.PIN
    e = P.pinned({'BWPORT_BENCH_SEED': '7'}, {'BWPORT_BENCH_CLOCK': '2026-11-24T00:26:00', 'BWPORT_HG_WARP': '1:2:3'})
    assert e['BWPORT_BENCH_SEED'] == '7' and e['BWPORT_BENCH_CLOCK'] == '2026-11-24T00:26:00' and e['BWPORT_HG_WARP'] == '1:2:3'
    assert e['BWPORT_MUSICNORMAL'] == 'off'


def test_route_agrees():
    src = open(os.path.join(HERE, 'route.py')).read()
    assert f'CLOCK = "{P.CLOCK}"' in src and f'SEED_FRAME = "{P.SEED}"' in src


def test_cli():
    play = os.path.join(HERE, 'plays/soulsilver/ss-cherry-night.txt')
    env = {k: v for k, v in os.environ.items() if not k.startswith('BWPORT_')}
    out = subprocess.run([sys.executable, os.path.join(HERE, 'play_pin.py'), play], env=env, capture_output=True, text=True).stdout
    assert 'export BWPORT_BENCH_CLOCK=2026-11-24T00:26:00' in out.splitlines()   # the play's own clock wins
    assert f'export BWPORT_BENCH_SEED={P.SEED}' in out.splitlines()
    env['BWPORT_BENCH_SEED'] = '5'                                                # the caller's wins over both
    out = subprocess.run([sys.executable, os.path.join(HERE, 'play_pin.py')], env=env, capture_output=True, text=True).stdout
    assert 'BWPORT_BENCH_SEED' not in out and 'export BWPORT_BENCH_CLOCK=' in out


def test_no_play_sets_a_seed():
    # a play that wants its own seed says so on its env line; today none does (one rule for all)
    for f in glob.glob(os.path.join(HERE, 'plays/*/*.txt')):
        env = play_script.parse(open(f).read(), f)['env']
        assert 'BWPORT_BENCH_SEED' not in env, f


if __name__ == '__main__':
    bad = 0
    for n, f in sorted(globals().items()):
        if n.startswith('test_'):
            try:
                f()
                print('ok', n)
            except AssertionError as e:
                bad += 1
                print('FAIL', n, e)
    sys.exit(1 if bad else 0)
