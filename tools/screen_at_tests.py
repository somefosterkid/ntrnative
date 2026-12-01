#!/usr/bin/env python3
"""tools/screen_at.py's tests: python3 tools/screen_at_tests.py"""
import os
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import screen_at

LOG = """boot noise
SCREEN f=0 game=hg ovl=60 app=+0x1000/1 map=- battle=0 menu=-
other line
SCREEN f=100 game=hg ovl=60,71 app=+0x2010/2 map=12 battle=0 menu=+0x3004:7
SCREEN f=250 game=hg ovl=12 app=- map=12 battle=1 menu=-
"""


def check(cond, what):
    if not cond:
        print('FAIL', what)
        sys.exit(1)


def main():
    lines = screen_at.parse(LOG)
    check([d['f'] for d in lines] == [0, 100, 250], 'parse frames')
    check(lines[1]['ovl'] == '60,71' and lines[1]['map'] == '12' and lines[2]['battle'] == '1', 'parse fields')
    check(screen_at.at(lines, 99)['f'] == 0 and screen_at.at(lines, 100)['f'] == 100 and screen_at.at(lines, 9999)['f'] == 250,
          'at')
    check(screen_at.at(lines, -1) is None, 'before the first')
    n = screen_at.Names([0x1000, 0x2000, 0x3000], ['Title_Main', 'PokeathlonTeamSelect_Main', 'Task_RunScripts'])
    check(n.of('+0x1000/1') == 'Title_Main/1', 'name exact + depth')
    check(n.of('+0x2010/2') == 'PokeathlonTeamSelect_Main+0x10/2', 'name + delta')
    check(n.of('+0x3004:7') == 'Task_RunScripts+0x4:7', 'menu with script')
    check(n.of('+0x90000') == '+0x90000', 'too far: unchanged')
    check(n.of('-') == '-' and screen_at.Names().of('+0x10') == '+0x10', 'no symbol')
    check('app=PokeathlonTeamSelect_Main+0x10/2 map=12' in screen_at.show(lines[1], n), 'show')
    check(screen_at.short(lines[2]).startswith('f250 app=- map=12'), 'short')
    with tempfile.TemporaryDirectory() as t:
        p = os.path.join(t, 'log.txt')
        open(p, 'w').write(LOG)
        r = subprocess.run([sys.executable, screen_at.__file__, p, '120', '--exe', '/nonexistent'], capture_output=True, text=True)
        check(r.returncode == 0 and 'f=100' in r.stdout and 'changes next at f=250' in r.stdout, 'cli frame: ' + r.stdout)
        r = subprocess.run([sys.executable, screen_at.__file__, p, '--last', '--exe', '/nonexistent'], capture_output=True, text=True)
        check('f=250' in r.stdout and 'battle=1' in r.stdout, 'cli last')
        open(p, 'w').write('nothing\n')
        r = subprocess.run([sys.executable, screen_at.__file__, p, '--exe', '/nonexistent'], capture_output=True, text=True)
        check(r.returncode == 1 and 'no SCREEN lines' in r.stdout, 'cli none')
    print('screen_at_tests: ok')


main()
