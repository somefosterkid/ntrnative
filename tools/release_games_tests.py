#!/usr/bin/env python3
"""tools/release_games_tests.py: release_games.py on fake packages (no ROM, no build)."""
import os
import sys
import tempfile
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import release_games as rg

H = rg.game_hashes()


def t_the_table_gives_every_game():
    assert sorted(H) == sorted(['Black', 'White', 'Black 2', 'White 2', 'Platinum', 'HeartGold', 'SoulSilver', 'Diamond', 'Pearl']), H
    assert len(rg.game_hashes(dp=False)) == 7


def t_diamond_pearl_are_a_default_releases_games():
    # on by default (a -Ddp=false package: --no-dp); the table's rows sit under BWPORT_DP, set by meson's `dp` option
    assert 'Diamond' in H and 'Pearl' in H, H
    both = rg.game_hashes(dp=True)
    H7 = rg.game_hashes(dp=False)
    assert 'Diamond' in both and 'Pearl' in both and len(both) == len(H7) + 2, both
    root = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
    src = open(os.path.join(root, 'port/src/launcher_core.c')).read()
    for code in rg.DP_CODES:
        i = src.index('{"%s", ' % code)
        assert src.rfind('#ifdef BWPORT_DP', 0, i) > src.rfind('#endif', 0, i), code + ' row is not inside #ifdef BWPORT_DP'
    opt = open(os.path.join(root, 'port/meson.options')).read()
    i = opt.index("option('dp'")
    assert "value: true" in opt[i:opt.index('\n', i + 1) + 1], 'dp must default to true'


def t_a_package_without_diamond_pearl_is_refused_unless_no_dp():
    # a -Ddp=false package (--no-dp) holding the other seven passes; a normal one must hold Diamond's and Pearl's too
    H7 = rg.game_hashes(dp=False)
    both = rg.game_hashes(dp=True)
    data = b'\0' * 200000 + b'\0'.join(h.encode() for h in both.values()) + b'\0' * 10
    assert rg.check(pkg({'lib/a/libmain.so': data}), H) == []
    apple = blob(('Diamond', 'Pearl'))
    assert rg.check(pkg({'lib/a/libmain.so': apple}), H7) == []
    bad = rg.check(pkg({'lib/a/libmain.so': apple}), both)
    assert len(bad) == 1 and 'Diamond' in bad[0] and 'Pearl' in bad[0], bad


def pkg(members):
    p = os.path.join(tempfile.mkdtemp(), 'x.zip')
    with zipfile.ZipFile(p, 'w') as z:
        for n, d in members.items():
            z.writestr(n, d)
    return p


def blob(skip=()):
    return b'\0' * 200000 + b'\0'.join(h.encode() for g, h in H.items() if g not in skip) + b'\0' * 10


def t_all_games_pass():
    assert rg.check(pkg({'lib/a/libmain.so': blob(), 'assets/x': b'y'}), H) == []


def t_a_missing_game_fails_naming_it():
    bad = rg.check(pkg({'lib/a/libmain.so': blob(('Platinum',))}), H)
    assert len(bad) == 1 and 'lacks Platinum' in bad[0], bad


def t_one_abi_without_a_game_fails():
    bad = rg.check(pkg({'lib/arm64/libmain.so': blob(), 'lib/x86_64/libmain.so': blob(('White',))}), H)
    assert len(bad) == 1 and 'x86_64' in bad[0] and 'White' in bad[0], bad


def t_no_binary_fails():
    assert 'no game binary' in rg.check(pkg({'readme': b'x' * 200000}), H)[0]


if __name__ == '__main__':
    n = 0
    for k, v in sorted(globals().items()):
        if k.startswith('t_'):
            v()
            print('ok', k)
            n += 1
    print(f'{n} tests passed')
