#!/usr/bin/env python3
"""screen_at.py LOG [FRAME]: where the game was, from the SCREEN lines of a run's log (docs/screen-log.md).

    python3 tools/screen_at.py build/port/run/out/log.txt                 # the timeline: one line per change
    python3 tools/screen_at.py log.txt 4200                               # the screen at V-blank 4200 (and when it changed)
    python3 tools/screen_at.py log.txt --last                             # the last SCREEN line (where a crash was)
    python3 tools/screen_at.py log.txt --exe build/port/linux/bwport      # names for the app / menu addresses (nm)

The exe prints `SCREEN f=<V-blank> game=<hg|ss|pt|b|w|b2|w2> ovl=<overlays> app=<main function>[/depth] map=<id> battle=<0|1>
menu=<field task>[:script]` once a V-blank where one of them changed (port/src/screen_log.c). `+0xOFF` is an image offset:
--exe (default: the newest build/port/*/bwport) turns it into the function's name. Find where the game is with this; read a
screenshot only to see the layout or a coordinate. LOG may be .gz.
"""
import bisect
import glob
import gzip
import os
import re
import subprocess
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LINE = re.compile(r'^SCREEN f=(\d+) (.*)$')
FIELD = re.compile(r'(\w+)=(\S*)')


def read(path):
    op = gzip.open if path.endswith('.gz') else open
    with op(path, 'rt', errors='replace') as f:
        return f.read()


def parse(text):
    """the SCREEN lines of a log -> [{'f': frame, 'game':, 'ovl':, 'app':, 'map':, 'battle':, 'menu':}], in order"""
    out = []
    for line in text.splitlines():
        m = LINE.match(line.strip())
        if m:
            d = dict(FIELD.findall(m.group(2)))
            d['f'] = int(m.group(1))
            out.append(d)
    return out


class Names:
    """the exe's function symbols by image offset (nm; PIE: nm's address is the offset)"""

    def __init__(self, addrs=(), names=()):
        self.addr, self.name = list(addrs), list(names)

    @classmethod
    def from_exe(cls, exe):
        r = subprocess.run(['nm', '--defined-only', exe], capture_output=True, text=True)
        rows = sorted((int(p[0], 16), p[2]) for p in (l.split() for l in r.stdout.splitlines())
                      if len(p) == 3 and p[1] in 'tTwW')
        return cls([a for a, _ in rows], [n for _, n in rows])

    def of(self, text):
        """'+0x1f71780/1' or '+0x253f170:12' -> 'Name/1' (the text unchanged when no name is known)"""
        m = re.match(r'^\+0x([0-9a-f]+)(.*)$', text)
        if not m or not self.addr:
            return text
        a = int(m.group(1), 16)
        i = bisect.bisect_right(self.addr, a) - 1
        if i < 0 or a - self.addr[i] > 0x2000:   # (a symbol that far back is some other function)
            return text
        return self.name[i] + ('+0x%x' % (a - self.addr[i]) if a != self.addr[i] else '') + m.group(2)


def show(d, names=None):
    nm = names.of if names else (lambda s: s)
    return 'f=%d game=%s ovl=%s app=%s map=%s battle=%s menu=%s' % (
        d['f'], d.get('game', '?'), d.get('ovl', '-'), nm(d.get('app', '-')), d.get('map', '-'), d.get('battle', '0'),
        nm(d.get('menu', '-')))


def at(lines, frame):
    """the line in force at V-blank `frame` (the last with f <= frame), or None before the first"""
    i = bisect.bisect_right([d['f'] for d in lines], frame) - 1
    return lines[i] if i >= 0 else None


def short(d, names=None):
    """one cell for a sweep row: the last screen's app / map / overlays"""
    nm = names.of if names else (lambda s: s)
    return 'f%d app=%s map=%s ovl=%s' % (d['f'], nm(d.get('app', '-')), d.get('map', '-'), d.get('ovl', '-'))


def find_exe():
    c = sorted(glob.glob(os.path.join(REPO, 'build/port/*/bwport')), key=os.path.getmtime)
    return c[-1] if c else None


def main(argv):
    args = [a for a in argv if not a.startswith('--')]
    exe = None
    if '--exe' in argv:
        exe = argv[argv.index('--exe') + 1]
        args.remove(exe)
    if not args:
        print(__doc__)
        return 2
    lines = parse(read(args[0]))
    if not lines:
        print('no SCREEN lines in %s (an exe before the SCREEN line, or BWPORT_SCREEN=0)' % args[0])
        return 1
    exe = exe or find_exe()
    names = Names.from_exe(exe) if exe and os.path.exists(exe) else None
    if '--last' in argv:
        print(show(lines[-1], names))
    elif len(args) > 1:
        frame = int(args[1])
        d = at(lines, frame)
        if d is None:
            print('before the first SCREEN line (f=%d)' % lines[0]['f'])
            return 1
        nxt = [x for x in lines if x['f'] > d['f']]
        print(show(d, names))
        print('  since f=%d%s' % (d['f'], '; changes next at f=%d' % nxt[0]['f'] if nxt else '; no later change'))
    else:
        for d in lines:
            print(show(d, names))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
