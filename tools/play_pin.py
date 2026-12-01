#!/usr/bin/env python3
"""The one rule for pinning a play run (cross-machine determinism): every runner that plays tools/plays/* or a route leg
runs the game with a frozen clock and a fixed random seed, so the same keys play the same frames on every machine (a wild
encounter in the grass on one machine and none on another was a clock/seed difference, not a bug).

    PIN = BWPORT_BENCH_CLOCK=2026-10-29T12:00:00  BWPORT_BENCH_SEED=100  BWPORT_MUSICNORMAL=off     (route.py's legs, the same)

One value for every play and every game (no per-play seed). Precedence, strongest first: the caller's environment, the play
script's own `env` line (ss-cherry-night sets its clock to the night), then PIN. Python runners: `play_pin.pinned(env, play_env)`.
Shell runners (win_play.sh, a Mac or phone runner): `eval "$(python3 tools/play_pin.py [tools/plays/GAME/NAME.txt])"` exports the
play's env line and PIN's missing values. The values live here and in tools/route.py (CLOCK, SEED_FRAME) only.

    python3 tools/play_pin.py [PLAYFILE]     print `export NAME=VALUE` lines (shell-quoted) for what the caller's env lacks
    python3 tools/play_pin.py --json         PIN as JSON
"""
import json
import os
import shlex
import sys

CLOCK = '2026-10-29T12:00:00'
SEED = '100'
PIN = {'BWPORT_BENCH_CLOCK': CLOCK, 'BWPORT_BENCH_SEED': SEED, 'BWPORT_MUSICNORMAL': 'off'}


def pinned(env, play_env=None):
    """env with the play's own variables, then PIN's, added where it has none (env is changed and returned)"""
    for k, v in list(play_env.items() if play_env else []) + list(PIN.items()):
        env.setdefault(k, v)
    return env


def main(argv):
    if argv[:1] == ['--json']:
        print(json.dumps(PIN))
        return 0
    play_env = {}
    if argv:
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import play_script
        play_env = play_script.parse(open(argv[0]).read(), argv[0])['env']
    add = pinned(dict(os.environ), play_env)
    for k, v in add.items():
        if k not in os.environ:
            print(f'export {k}={shlex.quote(v)}')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
