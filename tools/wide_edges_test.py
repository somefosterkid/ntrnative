#!/usr/bin/env python3
"""wide_edges_test.py (2026-12): the settings' Wide edges (WideEdges= in sim_config.ini, the settings' "wideedges", cfgscript
wideedges=; docs/widescreen.md "The side strips' holes: the fill") in the game, on the Mac (tools/mac_run.sh; run it under the
heavy lock).
  python3 tools/wide_edges_test.py [--renderer vcore|gpu|both] [--keep DIR]
B2's Aspertia lookout (save b2-lookout: a walk up tilts the camera over the world's west edge, a hole in the left strip) at 21:9
(BWPORT_WIDESCREEN_MAX=2.4), the window's in-app shots f398-f413 (the input panel and metrics off; the player stands still, and the
field draws at 30 fps: each even frame shows the 3D picture of the frame before, which the GPU renderer reuses). For each renderer
(vcore; gpu, Metal on the Mac):
  ini     WideEdges=mirror|black|off draws what BWPORT_WIDE_FILL=mirror|black|off draws, at every shot
  differ  the three draw differently (the hole's fill)
  still   in the variable's runs the frame after each change shows the same picture as the change's frame (the 3D picture reused)
  saved   a variable's value is not saved: the variable's runs have another WideEdges in the file, and BWPORT_WIDESCREEN=21:9 with
          no Widescreen there; saved at the end (cfgscript saveconfig=1, as a change in the settings saves; the game window's
          close does not save) the file holds its own values
  switch  BWPORT_WIDE_FILL=off over WideEdges=black, then cfgscript wideedges= after shots f399 f401 ... f411: mirror, black, off,
          black, mirror, off, mirror (all six changes); each shows from the next frame drawn, and the save keeps the last pick (mirror)
  encounter  B2's Route 19 (save b2-route19, a walk into the grass to a wild encounter, pinned): in the encounter effect's 4:3
          frames (f466, f480; SIM_SetWideMirror) Mirror's side strips are the DS's 256 mirrored, Black's and Off's are black
BWPORT_EXE (default build/port/macos-release/bwport). Exit 0 = all pass. Broken variants that must fail: the bridges without
vcore_set_wide_fill (ini, switch); gpu_bridge.c's R3Id without the fill (gpu switch: Off to Mirror or Black shows Off); the save
writing a variable's value (saved); the presenter mirroring whatever Wide edges says (encounter)."""
import hashlib, os, shutil, struct, subprocess, sys, tempfile, zlib
import numpy as np

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
SHOTS = list(range(398, 414))
SEQ = ['off', 'mirror', 'black', 'off', 'black', 'mirror', 'off', 'mirror']   # (the start, then a change after every second shot)
SWITCH = [(399 + 2 * i, 'wideedges=' + m) for i, m in enumerate(SEQ[1:])]   # (after an odd frame's shot: the field draws at 30 fps,
WANT = {n: SEQ[(n - 398) // 2] for n in SHOTS}                              # and the even frame after it shows the same 3D picture)
OTHER = {'mirror': 'black', 'black': 'off', 'off': 'black'}   # (the file's WideEdges under each variable's run)
ENC = [466, 480]   # (Route 19's encounter effect, render mode 2 from about f451 to f539; f440 before it)


def read_png(path):
    """8-bit RGB or RGBA, not interlaced (the game's shots): an h x w x 3 array"""
    data = open(path, 'rb').read()
    pos, idat = 8, b''
    while pos < len(data):
        n, kind = struct.unpack('>I4s', data[pos:pos + 8])
        if kind == b'IHDR':
            w, h, _, ctype = struct.unpack('>IIBB', data[pos + 8:pos + 18])
        elif kind == b'IDAT':
            idat += data[pos + 8:pos + 8 + n]
        pos += 12 + n
    bpp = 4 if ctype == 6 else 3
    raw = np.frombuffer(zlib.decompress(idat), np.uint8).reshape(h, 1 + w * bpp)
    out, prev = np.empty((h, w * bpp), np.uint8), np.zeros(w * bpp, np.uint8)
    for y in range(h):
        f, line = raw[y, 0], raw[y, 1:]
        if f == 0:
            out[y] = line
        elif f == 2:
            out[y] = line + prev
        else:   # (Sub, Average, Paeth: byte by byte)
            r, p = bytearray(line.tobytes()), prev.tobytes()
            for i in range(len(r)):
                a = r[i - bpp] if i >= bpp else 0
                b, c = p[i], p[i - bpp] if i >= bpp else 0
                if f == 1: r[i] = (r[i] + a) & 255
                elif f == 3: r[i] = (r[i] + (a + b) // 2) & 255
                else:
                    q = a + b - c
                    r[i] = (r[i] + (a if abs(q - a) <= abs(q - b) and abs(q - a) <= abs(q - c) else b if abs(q - b) <= abs(q - c) else c)) & 255
            out[y] = np.frombuffer(bytes(r), np.uint8)
        prev = out[y]
    return out.reshape(h, w, bpp)[:, :, :3]


def run(out, name, renderer, fill=None, ini='', extra=(), save='b2-lookout', keys='up*f90@f230', shots=SHOTS, ff_off=392,
        end=415, arrays=(400,)):
    """one run: ({frame: (sha1 of the shot's pixels, the array for the frames in arrays, else None)}, {key: value} of the
    sim_config.ini saved at its end, cfgscript saveconfig=1); the run's folder is removed (but with --keep)"""
    import route
    rd = os.path.join(out, name)
    shutil.rmtree(rd, ignore_errors=True)
    subprocess.run(['cp', '-cR', str(route.base_root('b2')), rd], check=True)
    with open(rd + '/sim_config.ini', 'a') as f:
        f.write('\n[General]\nShowInputPanel=false\nShowMetrics=false\n' + ('WideEdges=%s\n' % ini if ini else ''))
    steps = sorted([(0, 'ff=1'), (ff_off, 'ff=0')] + [(n, 'shot=s%d' % n) for n in shots] + list(extra) + [(end, 'ff=1'),
                   (end + 5, 'saveconfig=1'), (end + 7, 'quit=1')], key=lambda s: s[0])   # (stable: a shot before the change at its frame)
    env = dict(os.environ, BWPORT_EXE=os.environ.get('BWPORT_EXE', ROOT + '/build/port/macos-release/bwport'), BWPORT_RENDERER=renderer,
               BWPORT_WIDESCREEN='21:9', BWPORT_WIDESCREEN_MAX='2.4', BWPORT_CFGSCRIPT=';'.join('f%d:%s' % s for s in steps))
    env.pop('BWPORT_WIDE_FILL', None)
    if fill:
        env['BWPORT_WIDE_FILL'] = fill
    subprocess.run([ROOT + '/tools/mac_run.sh', '--pin', '--noskip', '--root', '--save', save, rd, '150', keys],
                   env=env, cwd=ROOT, capture_output=True, text=True)
    got, saved = {}, {}
    for n in shots:
        p = os.path.join(rd, 'Pokemon Black 2', 's%d.png' % n)
        if os.path.exists(p):
            a = read_png(p)
            got[n] = (hashlib.sha1(a.tobytes()).hexdigest(), a if n in arrays else None)
    if os.path.exists(rd + '/sim_config.ini'):
        for line in open(rd + '/sim_config.ini'):
            k, _, v = line.strip().partition('=')
            saved.setdefault(k, v)
    if not KEEP:
        shutil.rmtree(rd, ignore_errors=True)
    return got, saved


def check(renderer, out):
    ok = True
    env, kept = {}, True
    for m in ('mirror', 'black', 'off'):
        env[m], s = run(out, renderer + '-env-' + m, renderer, fill=m, ini=OTHER[m])
        kept &= s.get('WideEdges') == OTHER[m] and s.get('Widescreen') not in (None, '2.333') and s.get('WidescreenPortrait') not in (None, '2.333')
        print('%s saved %-6s: WideEdges=%s Widescreen=%s WidescreenPortrait=%s (the file\'s: WideEdges=%s, not BWPORT_WIDESCREEN\'s 2.333)'
              % (renderer, m, s.get('WideEdges'), s.get('Widescreen'), s.get('WidescreenPortrait'), OTHER[m]))
    ok &= kept
    if any(len(env[m]) != len(SHOTS) for m in env):
        print('%s: shots missing (%s)' % (renderer, ', '.join('%s %d' % (m, len(env[m])) for m in env)))
        return False
    still = [sum(env[m][n + 1][0] == env[m][n][0] for n, _ in SWITCH) for m in env]
    print('%s still: after %s of %d changes the next frame shows the same picture (mirror, black, off): the 3D picture reused'
          % (renderer, ' '.join(map(str, still)), len(SWITCH)))
    ok &= all(s == len(SWITCH) for s in still)
    for m in ('mirror', 'black', 'off'):
        g, _ = run(out, renderer + '-ini-' + m, renderer, ini=m)
        same = [n for n in SHOTS if n in g and g[n][0] == env[m][n][0]]
        print('%s ini %-6s: %d of %d shots as BWPORT_WIDE_FILL=%s draws them' % (renderer, m, len(same), len(SHOTS), m))
        ok &= len(same) == len(SHOTS)
    a = {m: env[m][400][1] for m in env}
    for m1, m2 in (('mirror', 'black'), ('mirror', 'off'), ('black', 'off')):
        d = int((a[m1] != a[m2]).any(axis=2).sum())
        print('%s differ %s/%s: %d px at f400' % (renderer, m1, m2, d))
        ok &= d > 0
    g, s = run(out, renderer + '-switch', renderer, fill='off', ini='black', extra=SWITCH)
    shown = {n: next((m for m in env if n in g and g[n][0] == env[m][n][0]), '?') for n in SHOTS}
    good = all(shown[n] == WANT[n] for n in SHOTS)
    print('%s switch: %s (%s)' % (renderer, ' '.join('f%d %s' % (n, shown[n]) for n in SHOTS),
                                  'as wanted' if good else 'want ' + ' '.join('f%d %s' % (n, WANT[n]) for n in SHOTS)))
    print('%s switch saved: WideEdges=%s (want mirror, the last pick; the file black, BWPORT_WIDE_FILL=off)' % (renderer, s.get('WideEdges')))
    enc = encounter(renderer, out)
    return ok and good and s.get('WideEdges') == 'mirror' and enc


def encounter(renderer, out):
    """the encounter effect's frames: Mirror's side strips the DS's 256 mirrored, Black's and Off's black"""
    keys = 'right*f48@f230 up*f48@f285 ' + ' '.join('%s*f12@f%d' % ('up' if k % 2 else 'down', 340 + 16 * k) for k in range(12))
    ok = True
    for m in ('mirror', 'black', 'off'):
        g, _ = run(out, renderer + '-enc-' + m, renderer, fill=m, save='b2-route19', keys=keys, shots=[440] + ENC, ff_off=330, end=486,
                   arrays=[440] + ENC)
        if len(g) != 1 + len(ENC):
            print('%s encounter %s: shots missing' % (renderer, m))
            ok = False
            continue
        w = g[440][1].shape[1]
        e = int(round((w - 256 * w / 448.0) / 2))   # (the strips' width: the top screen spans the window, 448 DS pixels at 21:9)
        full = list((g[440][1][:, :e].sum(axis=2) > 0).mean(axis=1) > 0.9) + [False]   # (the top screen's rows: the field before the
        runs, y0 = [], None                                                           # effect fills the strip; the longest run, not the menu bar)
        for y, v in enumerate(full):
            if v and y0 is None:
                y0 = y
            elif not v and y0 is not None:
                runs.append((y - y0, y0, y))
                y0 = None
        _, r0, r1 = max(runs)
        rows = slice(r0, r1)
        res = []
        for n in ENC:
            t = g[n][1][rows].astype(int)
            lit = float(np.concatenate([t[:, :e - 3], t[:, w - e + 3:]], axis=1).any(axis=2).mean())
            mir = float(np.abs(t[:, :e - 3] - t[:, e + 3:2 * e][:, ::-1][:, :e - 3]).sum(axis=2).mean())
            good = lit > 0.5 and mir < 4 if m == 'mirror' else lit == 0
            res.append('f%d %s (lit %.3f, mirror diff %.1f)' % (n, 'ok' if good else 'WRONG', lit, mir))
            ok &= good
        print('%s encounter %-6s: top rows %d-%d; %s; want %s' % (renderer, m, r0, r1 - 1, '; '.join(res),
                                                              'mirrored' if m == 'mirror' else 'black'))
    return ok


KEEP = None


def main():
    global KEEP
    r = sys.argv[sys.argv.index('--renderer') + 1] if '--renderer' in sys.argv else 'both'
    KEEP = sys.argv[sys.argv.index('--keep') + 1] if '--keep' in sys.argv else None
    out = KEEP or tempfile.mkdtemp(prefix='wideedges')
    os.makedirs(out, exist_ok=True)
    try:
        ok = all([check(x, out) for x in (['vcore', 'gpu'] if r == 'both' else [r])])
    finally:
        if not KEEP:
            shutil.rmtree(out, ignore_errors=True)
    print('PASS' if ok else 'FAIL')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
