#!/usr/bin/env python3
"""mac_touch_wide_test.py: the phone touch layout (sim_touch.cpp; BWPORT_TOUCH=WxH: the iOS / Android layout in a desktop window,
the same code) with Widescreen and every screen layout, on four phones: 932x430 and 956x440 points (Pro Maxes: the test window's
insets, 62 at the sides and 21 at the bottom in landscape), 667x375 (no insets) and 568x320 (the smallest supported: an Android
phone with its 48 dp navigation bar at the right / bottom). Per phone, orientation and Widescreen (off, 16:9,
21:9, full): one run steps layout stacked / big / top x swap 0 / 1 and picture in picture (cfgscript layout= and layoutp=, the
portrait one) and reads where the touch screen is drawn (TOUCHLOG
"layout": s_TouchPanelCoords, the rectangle the quads draw it in) and the controls ("controls"); a second run holds a finger
4 frames at each probe and reads what the game got (TOUCHLOG "tp" for the stylus, "keys" for the pad bits). The taps can change
what the game shows and with it the picture's width (2026-12-02: Gen 5's cap per map, map_load.c; the town save's D-pad taps walk
into a house, whose map keeps 2.13, so 21:9 goes from 448 to 408 wide): each probe must meet the layout it was aimed at, the one the
taps run showed at its frame (TOUCHLOG "at VBLANK" before a frame's "layout" and "controls" lines); those that met another are
aimed at it and the taps run again, with the same inputs up to the change (at most AIM_RUNS runs; aims.tsv: each run's taps runs
and the top widths probed; BWPORT_TEST_AIM_ONCE=1, the one run aimed at the layout run's layouts as before, fails 446). Every
layout probed gets the checks below, and no run draws a picture into a box of another width (TOUCHLOG "stretch"; BWPORT_VIEW_OLD=1
fails it where the cap changed). Checks:
- the touch screen is exactly the DS's 4:3, 4n x 3n pixels, and every screen's edges lie on whole pixels (px_checks), and no
  control is drawn over it (a button's margin may reach in: the touch screen comes first there), nor over another control (the
  D-pad as its two arms);
- the performance overlay's place (sim_touch.cpp SimTouch_Clear) is a part of the screens at least 140 x 140 with no control
  drawn over it;
- landscape (big top, top only, a wide stacked): the screens are as large as the safe area allows with the controls lying over
  the top screen (BWPORT_TOUCH_OVERLAY): they fill its height or width, or the part kept clear (the touch screen; big top
  swapped: both) spans the room between the zones or meets one zone with the box at the safe area's other edge;
- a finger on the touch screen gives the DS pixel under it: 5 points (2% from the corners, the centre) and 4 at 0.3 points
  inside each edge (0 / 255 / 191). The finger's point is taken as it is (not a whole point), so the only allowed error is 1 DS
  pixel, for the log's 2 decimals at a pixel's boundary; 0.3 points outside each edge gives no touch;
- a finger on each button and on each arm of the D-pad gives that bit alone; on the menu and fast-forward buttons (TOUCHLOG
  "menu", "ff") and 2 points inside both ends of them and of L, R, SELECT and START, that control and no pad bit;
- 2026-12 (place_checks): the controls and the touch screen in the safe area; top only and picture in picture fill the display
  (landscape: its height or width; portrait: its width), the other landscape layouts reach the safe area's bottom (no band under
  them); landscape SELECT, menu and START side by side at the middle; a layout button, whose tap (the last probe) sets the
  orientation's next layout (TOUCHLOG "laybtn") and no pad bit; picture in picture's touch screen in the top's lower right quarter
  (upright: at least its Widescreen Off size, 0.4 of the safe width);
- pixels: the same edges on whole pixels at an iPhone's fractional scale (BWPORT_TOUCH_PIXELS: 2.88, a 12 / 13 mini; 2.608, a Plus);
- held: a finger on the touch screen while the layout changes (a layout button tap with another finger, or the setting): no touch
  from the change until it lifts; a D-pad finger held across the tap keeps its direction;
- migrate: an ini without ScreenLayoutPortrait (ScreenLayout top / pip / large / horizontal) starts upright as top / pip / stacked;
- orient: ScreenLayout big top and ScreenLayoutPortrait top only through two turns and a layout-button tap in portrait (the saved
  ini keeps both);
- dpad: a finger held on the D-pad keeps its direction when the layout is redone under it (stacked -> big top moves the D-pad),
  and two fingers, the D-pad and A, both stay pressed across the same switch;
- fit: Widescreen=full while the layout, the swap and the window change every 15 frames (desktop window and a turning phone):
  no picture is drawn into a box of another width (TOUCHLOG "stretch", sim_main.cpp StretchCheck); the phone again with
  Smooth motion at 120, whose in-betweens are checked too ("midcheck" lines: at least 3);
- edit, room, margins, drag, give, hide: the layout editor and the room for the controls (each part's own docstring);
- wide (2026-12-03): Widescreen per orientation (WidescreenPortrait): landscape and upright widths through turns, a change
  while it runs, an ini without the key, both keys saved, no stretched frame (part_wide's docstring);
- edge (2026-12-02; 2026-12-03 partly off the display and snapping): the touch screen the player drags in the editor goes past
  each edge and corner of the display on the iPhones, at least half of it on, but never past the island's side (both turns, and
  the turn over), and snaps flush within 10 points of an edge, with a haptic tick when Haptics is on; the tiny Android phone
  keeps it in the safe area unless BWPORT_TOUCH_EDGE=1; the controls stay in the safe area and a finger on its visible part
  (and at the window's edge exactly) touches the DS pixel under it; places from the ini load as they are (part_edge's docstring).
Writes OUTDIR/sizes.tsv (the top screen, the touch screen and the D-pad's cell per configuration). Exit 0 = pass.
usage (from the worktree, macOS bwport built; holds the game, so under the shared lock):
  lockf -k LOCK tools/mac_touch_wide_test.py OUTDIR [touch,pixels,dpad,held,orient,migrate,wide,fit,edit,room,margins,drag,give,hide,edge]
  (BWPORT_EXE: the exe, default build/port/macos/bwport; BWPORT_TEST_PHONES=tiny,small: the touch and edge parts on those alone;
  BWPORT_TEST_JOBS: games at a time, default the Mac's cores up to 8 (4 while another agent builds). 2026-12-02 on the 8 GB M2,
  the whole test: 116 s at 8 (about 270 MB a game), 150 s at 6, 230 s at 4; 840 s one at a time before; with the edge review's
  items 155 s at 6. OUTDIR/runs.tsv: each run's time)
  A/B: BWPORT_TOUCH_LAYOUT_OLD=1 (the touch layer before 2026-12: fails aspect, swap, edges, overlaps, the menu / fast-forward
  taps, the landscape size, dpad), BWPORT_TOUCH_OVERLAY=0 (the landscape box kept off the controls: fails the landscape size),
  BWPORT_VIEW_OLD=1 (fails fit: the stretched frames, in-betweens among them), BWPORT_TOUCH_PLACE_OLD=1 (leaves picture in
  picture out; fails 244 place checks: no layout button, SELECT / menu / START, the band under the landscape screens, top only
  short of the display). BWPORT_QUADS_OLD=1 fails the whole-pixel checks (the screens' rectangles unsnapped: the sliver;
  scratch/layout2/sliver.py measures it in a frame). 2026-12-03 (scratch/layout4): the build before fails 761 (touch 64: the
  upright layout button's loop; migrate 3, wide 5, edit 4, edge 685), BWPORT_TOUCH_PAST=0 686 (edge 685, edit 1),
  BWPORT_TOUCH_SNAP=0 410, BWPORT_TOUCH_EDGE=1 (Android's default on) 327, BWPORT_VIEW_OLD=1 wide 2 and fit 3; broken builds:
  the island's side not kept 825, the half-on limit at 3/4 913, the haptic tick with Haptics off 1, a finger mapped by the
  visible part 191. 2026-12-04 (the review's S1-S3; part_edge's edge_hold, edge_relaunch, edge_loads): the snap held to 15
  points and its tick at most once in 60 ms, flush edges saved with the place and back after a relaunch at every size, the
  builds before's corner place flush. BWPORT_TOUCH_SNAPHOLD=1 fails 10, BWPORT_TOUCH_FLUSH=0 30; broken builds: the tick
  without its limit 2, the flush edges not saved 11"""
import concurrent.futures, heapq, itertools, math, os, re, shutil, subprocess, sys, threading, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# (None: the Pro Max's insets; a pair: landscape, portrait. tiny: the smallest window the layout supports, an Android phone of 568 x 320
# dp with its 48 dp navigation bar at the right / bottom, a safe area 520 wide in landscape)
PHONES = [('promax', 932, 430, None), ('small', 667, 375, '0,0,0,0'), ('promax16', 956, 440, None), ('tiny', 568, 320, ('0,0,48,0', '0,0,0,48'))]
WIDES = ('off', '16:9', '21:9', 'full')
# (picture in picture has no swap; it came with the 2026-12 placements, so BWPORT_TOUCH_PLACE_OLD=1 leaves it out)
# (2026-12: side by side on the phones, landscape: BWPORT_TOUCH_SIDE=0 or PLACE_OLD = stacked there, as before, so not stepped)
SIDE = os.environ.get('BWPORT_TOUCH_PLACE_OLD', '0') in ('', '0') and os.environ.get('BWPORT_TOUCH_LAYOUT_OLD', '0') in ('', '0')
# (as PLACE, below; BWPORT_TOUCH_SIDE=0, the A/B, then fails: stacked)
CONF = [(l, s) for l in ('stacked', 'big', 'top') + (('side',) if SIDE else ()) for s in (0, 1)] + \
    ([('pip', 0)] if os.environ.get('BWPORT_TOUCH_PLACE_OLD', '0') in ('', '0') else [])
LAYNUM = {'stacked': 0, 'side': 1, 'big': 2, 'top': 3, 'pip': 4}
# the layout button's loop (sim_layout.c SimLayout_NextIn; portrait: stacked and top only, 2026-12-03; landscape: side by side after
# stacked, 2026-12)
NEXT = {0: 1, 1: 2, 2: 4, 4: 3, 3: 0} if SIDE else {0: 2, 2: 4, 4: 3, 3: 0}
TOGS = ('MENU', 'LAYOUT', 'FF', 'HIDE')   # (the buttons HitTest asks first; HIDE: the corner's, 2026-12, in picture in picture alone)


def togs(c):
    """the toggles a controls line has and shows"""
    return [m for m in TOGS if m in c and c[m][2] > c[m][0]]
PLACE = os.environ.get('BWPORT_TOUCH_PLACE_OLD', '0') in ('', '0') and os.environ.get('BWPORT_TOUCH_LAYOUT_OLD', '0') in ('', '0')
BIT = {'A': 0, 'B': 1, 'X': 2, 'Y': 3, 'L': 4, 'R': 5, 'START': 6, 'SELECT': 7, 'UP': 8, 'DOWN': 9, 'LEFT': 10, 'RIGHT': 11}
ROUND = ('A', 'B', 'X', 'Y')
T0, STEP_L, GAP = 300, 40, 8
PTS = [(0.02, 0.02), (0.5, 0.5), (0.98, 0.98), (0.02, 0.98), (0.98, 0.02)]
ORDER = ['L', 'R', 'UP', 'DOWN', 'LEFT', 'RIGHT', 'SELECT', 'START', 'A', 'Y', 'X', 'B']   # (B last: it closes what X opened)


# 2026-12: the runs go JOBS at a time (BWPORT_TEST_JOBS; each game run is about one core at ~300 frames a second): every part runs at
# once in its own thread and the parts that try many windows run those at once too (fan); a run waits for a slot (Slots), the parts
# whose runs follow one another (each needs the last one's places) first, so they are not left to the end. Each run has its own
# folder, all names of one length (w0001, ...)
JOBS = max(1, int(os.environ.get('BWPORT_TEST_JOBS', '') or min(8, os.cpu_count() or 4)))
_local = threading.local()
_seq = itertools.count(1)
_lock = threading.Lock()
_base = []


class Slots:
    """a counting semaphore that lets the waiter with the lowest priority (the part's, then its item's, then its turn) in first"""
    def __init__(self, n):
        self.n, self.cv, self.wait = n, threading.Condition(), []

    def __enter__(self):
        with self.cv:
            me = getattr(_local, 'prio', (1, 0)) + (next(_seq),)
            heapq.heappush(self.wait, me)
            while self.n == 0 or self.wait[0] != me:
                self.cv.wait()
            heapq.heappop(self.wait)
            self.n -= 1
            self.cv.notify_all()

    def __exit__(self, *a):
        with self.cv:
            self.n += 1
            self.cv.notify_all()


SLOTS = Slots(JOBS)


def fan(items, body, fails):
    """body(item, fails) -> checks for every item at once (their runs wait for slots); their fails kept in the items' order"""
    prio = getattr(_local, 'prio', (1, 0))

    def one(k):
        _local.prio = (prio[0], prio[1] * 1000 + k)
        f = []
        return body(items[k], f), f
    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, len(items))) as ex:
        res = list(ex.map(one, range(len(items))))
    for (_, f) in res:
        fails.extend(f)
    return sum(n for (n, _) in res)


def run(out, name, ww, wh, insets, wide, cfg, keys, env=None, ini='FrameRate=60\n', keep_ini=False, layout='vertical'):
    with _lock:
        if not _base:
            _base.append(subprocess.run([ROOT + '/tools/mac_runbase.sh'], capture_output=True, text=True, cwd=ROOT).stdout.strip())
        rd = os.path.join(out, 'w%04d' % next(_seq))
    log = rd + '/touch.txt'
    # (BWPORT_ACORE_SKIP: no sound is made or mixed, nobody listens; no check reads it)
    e = dict(os.environ, BWPORT_TOUCHLOG=log, BWPORT_CFGSCRIPT=';'.join(cfg), BWPORT_FRAMESKIP='0', BWPORT_FFMAX='0', BWPORT_ACORE_SKIP='1')
    if ww:
        e['BWPORT_TOUCH'] = '%dx%d' % (ww, wh)
    if isinstance(insets, tuple):
        insets = insets[0 if ww > wh else 1]
    if insets:
        e['BWPORT_TOUCH_INSETS'] = insets
    e.update(env or {})
    # (the run's folder made once it has its slot and gone before it gives it back: at most JOBS folders at a time, also after a Ctrl-C)
    with SLOTS:
        try:
            shutil.rmtree(rd, ignore_errors=True)
            subprocess.run(['cp', '-cR', _base[0], rd], check=True)
            with open(rd + '/sim_config.ini', 'w') as f:
                f.write('[General]\nMasterVolume=0\nWidescreen=%s\nScreenLayout=%s\n%s' % (wide, layout, ini))
            t = time.time()
            subprocess.run([ROOT + '/tools/mac_run.sh', '--pin', '--save', 'town', rd, '150', keys], env=e, cwd=ROOT,
                           capture_output=True, text=True)
            t = time.time() - t
            lines = [l.split() for l in open(log)] if os.path.exists(log) else []
            with _lock:
                TIMES.append('%s\t%s\t%.1f\t%d' % (os.path.basename(rd), name, t, max([int(l[1]) for l in lines if len(l) > 1 and l[1].isdigit()] or [0])))
                if os.path.exists(log):
                    shutil.copy(log, os.path.join(out, name + '.touch.txt'))   # (the last run of each name, for a look)
                if keep_ini and os.path.exists(rd + '/sim_config.ini'):
                    shutil.copy(rd + '/sim_config.ini', os.path.join(out, name + '.ini'))
        finally:
            shutil.rmtree(rd, ignore_errors=True)
    return lines


TIMES = []
SIDEPADS = []   # (part side's low: each phone's side by side, the pads' places: side_pads.tsv)
AIMS = []   # (part_touch: each run's taps runs and the top widths its probes met)


def steps(step, extra=0):
    cfg = []
    for k, (l, s) in enumerate(CONF):
        # (the portrait layout is its own setting, ScreenLayoutPortrait: big top is stacked there)
        cfg += ['f%d:layout=%s' % (T0 + step * k, l), 'f%d:layoutp=%s' % (T0 + step * k, 'stacked' if l in ('big', 'side') else l),
                'f%d:swap=%d' % (T0 + step * k, s)]
    return cfg + ['f%d:quit=1' % (T0 + step * len(CONF) + 10 + extra)]


def layouts(lines, views=None):
    """(layout, swap) -> (touch rect, controls) from the last lines of each; views: (layout, swap) -> the screens' box (the view)"""
    got, cur, lastc = {}, None, None
    for t in lines:
        if t and t[0] == 'layout':
            cur = (int(t[1]), int(t[3]))
            if views is not None:
                vx, vy, vw, vh = (float(x) for x in t[12:16])
                views[cur] = [vx, vy, vx + vw, vy + vh]
            got[cur] = [[float(x) for x in t[17:21]], lastc]   # (a controls line comes only when they change)
        elif t and t[0] == 'controls' and cur is not None:
            got[cur][1] = lastc = controls_of(t)
    return got


def hit_areas(c, drawn=False):
    """each control's hit area (sim_touch.cpp HitTest; the touch screen comes first there, so a margin reaching into it takes
    nothing), or drawn: its shape as drawn: ('c', cx, cy, r) or ('r', x0, y0, x1, y1)"""
    a, m = {}, 0 if drawn else 1
    for n in ('A', 'B', 'X', 'Y', 'L', 'R', 'START', 'SELECT', 'MENU', 'FF', 'LAYOUT', 'HIDE'):
        if n not in c:
            continue
        x0, y0, x1, y1 = c[n]
        if x1 <= x0:
            continue
        a[n] = ('c', (x0 + x1) / 2, (y0 + y1) / 2, (x1 - x0) / 2 + 7 * m) if n in ROUND else ('r', x0 - 6 * m, y0 - 6 * m, x1 + 6 * m, y1 + 6 * m)
    dx, dy, dc = c['dpad']
    if dc > 0:
        a['DPAD'] = ('r', dx - 1.5 * dc, dy - 1.5 * dc, dx + 1.5 * dc, dy + 1.5 * dc) if drawn else ('c', dx, dy, 2 * dc)
    return a


def shapes(c):
    """each control's shape as drawn, the D-pad as its two arms"""
    s = hit_areas(c, True)
    if 'DPAD' in s:
        dx, dy, dc = c['dpad']
        del s['DPAD']
        s['DPAD-'] = ('r', dx - 1.5 * dc, dy - 0.5 * dc, dx + 1.5 * dc, dy + 0.5 * dc)
        s['DPAD|'] = ('r', dx - 0.5 * dc, dy - 1.5 * dc, dx + 0.5 * dc, dy + 1.5 * dc)
    return s


def collide(a, b, eps=0.01):
    """two shapes overlap"""
    if a[0] == 'c' and b[0] == 'c':
        return math.hypot(a[1] - b[1], a[2] - b[2]) < a[3] + b[3] - eps
    if a[0] == 'r':
        a, b = b, a
    return overlaps(a, b[1:], eps)


def overlaps(h, r, eps=0.01):
    if h[0] == 'r':
        return h[1] < r[2] - eps and h[3] > r[0] + eps and h[2] < r[3] - eps and h[4] > r[1] + eps
    nx, ny = min(max(h[1], r[0]), r[2]), min(max(h[2], r[1]), r[3])
    return (nx - h[1]) ** 2 + (ny - h[2]) ** 2 < (h[3] - eps) ** 2


def inside(h, x, y):
    return h[1] <= x < h[3] and h[2] <= y < h[4] if h[0] == 'r' else (x - h[1]) ** 2 + (y - h[2]) ** 2 <= h[3] ** 2


def toggles_in_margins(c):
    """the menu, fast-forward, layout and (the corner's) hide buttons that lie in a game button's hit area (sim_touch.cpp HitTest)"""
    a = hit_areas(c)
    return ['%s/%s' % (t, n) for t in ('MENU', 'FF', 'LAYOUT', 'HIDE') if t in a for n in ('A', 'B', 'X', 'Y', 'L', 'R', 'START', 'SELECT')
            if n in a and overlaps(a[n], c[t])]


def controls_of(t):
    """a "controls" line's places (layouts)"""
    c = {'eff': int(t[2]), 'wt': int(t[4]), 'top': [float(x) for x in t[6:10]], 'dpad': [float(x) for x in t[11:14]]}
    for i in range(14, len(t) - 4, 5):
        c[t[i]] = [float(x) for x in t[i + 1:i + 5]]
    return c


def shown(lines):
    """what a run showed, frame by frame: [(frame, (layout, swap), touch rect, controls, the screens' box)], an entry each time
    its "layout" or "controls" line changed, from the frame of the "at VBLANK" line before them (sim_main.cpp: the frame whose input
    the layout took). None: the exe logs no "at" lines (one from before 2026-12-02)"""
    out, at, cur, r, c, box = [], None, None, None, None, None
    for t in lines:
        if not t:
            continue
        if t[0] == 'at':
            at = int(t[1])
        elif t[0] in ('layout', 'controls'):
            if at is None:
                return None
            if t[0] == 'layout':
                cur, r = (int(t[1]), int(t[3])), [float(x) for x in t[17:21]]
                vx, vy, vw, vh = (float(x) for x in t[12:16])
                box = [vx, vy, vx + vw, vy + vh]
            else:
                c = controls_of(t)
            out.append((at, cur, r, c, box))
    return out


def shown_at(sh, fr):
    """the layout a finger put down at frame fr met: (layout, swap), touch rect, controls, box (None: none yet)"""
    now = None
    for e in sh:
        if e[0] > fr:
            break
        now = e[1:]
    return now


def layout_checks(head, l, s, r, c, box, ww, wh, fails):
    """one layout's checks as it is drawn (part_touch): the controls, the overlay's place, the screens' size and edges, the touch
    screen. Returns (checks, whether it has a touch screen to probe)"""
    checks, top = 0, c['top']
    # no control drawn over another (the landscape top row's L / menu and fast-forward / R overlapped in big top; a
    # 375 pt phone's portrait diamond lay over SELECT)
    checks += 1
    sh = shapes(c)
    ks = sorted(sh)
    bad = ['%s/%s' % (p, q) for i, p in enumerate(ks) for q in ks[i + 1:] if not (p[:4] == q[:4] == 'DPAD') and collide(sh[p], sh[q])]
    if bad:
        fails.append('%s: controls drawn over each other: %s' % (head, ' '.join(bad)))
    # (2026-12) the menu, fast-forward and layout buttons off every button's hit area: HitTest asks them before the
    # buttons (the way out takes its own taps whatever the player put near it), which then changes nothing here
    checks += 1
    bad = toggles_in_margins(c)
    if bad:
        fails.append('%s: toggles in the buttons\' hit areas: %s' % (head, bad))
    # the performance overlay's place (CLEAR, sim_gui.cpp TouchOverlay): a part of the screens with room for its 11 lines
    # and no control drawn over it (on the box's corner it lay over L and the menu button in landscape big top / top only)
    checks += 1
    cl = c.get('CLEAR')
    # (1 unit allowed at the box's edges: the box is in whole units, the overlay's place is not)
    # (or as wide / high as the screens, when they are smaller: big top swapped on the 568 x 320 phone is 220 x 110)
    mw, mh = min(140, box[2] - box[0] - 1), min(140, box[3] - box[1] - 1)
    if cl is None or cl[2] - cl[0] < mw or cl[3] - cl[1] < mh or cl[0] < box[0] - 1 or cl[1] < box[1] - 1 or \
            cl[2] > box[2] + 1 or cl[3] > box[3] + 1:
        fails.append('%s: the overlay\'s place %s is not a 140 x 140 part of the screens %s' % (head, cl, box))
    else:
        bad = [n for n, h in sh.items() if overlaps(h, cl)]
        if bad:
            fails.append('%s: controls drawn over the overlay\'s place: %s' % (head, ' '.join(bad)))
    # landscape: the controls may lie over the top screen (sim_touch.cpp, BWPORT_TOUCH_OVERLAY), so the screens are as
    # large as the safe area allows when only the touch screen (big top swapped: both) is kept between the zones' inner
    # edges (8 inside the menu and fast-forward buttons): they fill its height or width, or the kept part spans the room
    # between the zones, or reaches one zone's edge with the box at the safe area's other edge (OVERLAY=0 fails: big
    # top, top only, and stacked wide on the small phone)
    if ww > wh and (l != 'stacked' or c['wt'] > 256):
        checks += 1
        sa = c.get('SAFE', [0, 0, ww, wh])
        kept = box if l == 'big' and s else r if l != 'top' else None
        e = 0.5 if kept is box else 4.5   # (the touch screen's 4:3 snap)
        ok = box[3] - box[1] >= sa[3] - sa[1] - 1 or box[2] - box[0] >= sa[2] - sa[0] - 1
        if kept is not None and not ok:
            inner = c['LAYOUT'] if PLACE else c['MENU']   # (2026-12: the layout button is where the menu button was)
            kl_, kr_ = kept[0] <= inner[2] + 8 + e, kept[2] >= c['FF'][0] - 8 - e
            ok = (kl_ and (kr_ or box[2] >= sa[2] - e)) or (kr_ and box[0] <= sa[0] + e)
        if not ok:
            fails.append('%s: the screens (%.0f x %.0f at %.0f) are smaller than the safe area (%.0f x %.0f) and the room between the zones allow' % (
                head, box[2] - box[0], box[3] - box[1], box[0], sa[2] - sa[0], sa[3] - sa[1]))
    if PLACE:   # (2026-12: the layout asked for is the one drawn: side by side was stacked on the phones before; upright: stacked or top only)
        checks += 1
        want = LAYNUM[l] if ww > wh else 3 if l == 'top' else 0
        if c['eff'] != want:
            fails.append('%s: drawn as layout %d, not %d' % (head, c['eff'], want))
    checks += px_checks(head, top, r if l != 'top' else None, 1.0, fails)
    if PLACE or os.environ.get('BWPORT_TOUCH_PLACE_OLD'):   # (the A/B: what the switch fails)
        checks += place_checks(head, c, sh, top, box, r if l != 'top' else None, l, s, ww, wh, fails)
    if l != 'top':
        checks += 2
        if r is None or r[2] <= r[0]:
            fails.append('%s: no touch screen' % head)
            return checks, False
        bad = [n for n, h in hit_areas(c, True).items() if overlaps(h, r)]
        if bad:
            fails.append('%s: controls drawn over the touch screen: %s' % (head, ' '.join(bad)))
    return checks, True


def conf_probes(l, s, r, c, ww, wh):
    """one layout's probes, aimed at its touch rect r and controls c: (kind, x, y, expected, what), each in its own slot, None where
    the layout has no place for it (a control not shown; a point off the window or on the menu or fast-forward button), so a probe
    keeps its frame when it is aimed at the same layout drawn at another width (part_touch)"""
    pr = []
    if l != 'top':
        cx, cy = (r[0] + r[2]) / 2, (r[1] + r[3]) / 2
        sx, sy = 256.0 / (r[2] - r[0]), 192.0 / (r[3] - r[1])
        for (fx, fy) in PTS:
            x, y = round(r[0] + fx * (r[2] - r[0]), 2), round(r[1] + fy * (r[3] - r[1]), 2)
            pr.append(('tp', x, y, (int((x - r[0]) * sx), int((y - r[1]) * sy)), 'at (%.2f, %.2f)' % (fx, fy)))
        for (x, y, ex, what) in ((r[0] + 0.3, cy, (0, None), 'left edge'), (r[2] - 0.3, cy, (255, None), 'right edge'),
                                 (cx, r[1] + 0.3, (None, 0), 'top edge'), (cx, r[3] - 0.3, (None, 191), 'bottom edge')):
            pr.append(('tp', round(x, 2), round(y, 2), ex, what))
        areas = hit_areas(c)
        for (x, y, what) in ((r[0] - 0.3, cy, 'left'), (r[2] + 0.3, cy, 'right'), (cx, r[1] - 0.3, 'above'), (cx, r[3] + 0.3, 'below')):
            ok = 0 <= x < ww and 0 <= y < wh and not any(inside(areas[n], x, y) for n in ('MENU', 'FF', 'HIDE') if n in areas)
            pr.append(('none', round(x, 2), round(y, 2), None, '0.3 pt %s the touch screen' % what) if ok else None)
    for n in ORDER:
        if n in ('UP', 'DOWN', 'LEFT', 'RIGHT'):
            dx, dy, dc = c['dpad']
            ox, oy = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}[n]
            pr.append(('key', round(dx + ox * dc, 2), round(dy + oy * dc, 2), n, 'the D-pad ' + n) if dc > 0 else None)
        else:
            b = c[n]
            pr.append(('key', round((b[0] + b[2]) / 2, 2), round((b[1] + b[3]) / 2, 2), n, n) if b[2] > b[0] else None)
    # the menu and fast-forward buttons, and both ends (2 pt inside) of them and of the buttons in their rows: a tap on
    # what shows takes it (HitTest asks the buttons first, so a button's margin over the menu's edge took the tap).
    # Desktop: the menu opens and shuts at once (TOUCHLOG "menu"); fast forward goes on and off (an even number of taps)
    for n in ('L', 'R', 'SELECT', 'START', 'MENU', 'FF'):
        b = c[n]
        mid = (b[0] + b[2]) / 2
        at = [(b[0] + 2, 'left end'), (b[2] - 2, 'right end')] + {'MENU': [(mid, 'middle')], 'FF': [(mid, 'middle')] * 2}.get(n, [])
        for (x, what) in at:
            pr.append(({'MENU': 'menu', 'FF': 'ff'}.get(n, 'key'), round(x, 2), round((b[1] + b[3]) / 2, 2), n, '%s %s' % (n, what))
                      if b[2] > b[0] else None)
    if PLACE:
        # the layout button, last (it changes the layout): the orientation's next layout, saved, and no pad bit
        b = c.get('LAYOUT', [0, 0, 0, 0])
        cur = LAYNUM[l] if ww > wh or l not in ('big', 'pip', 'side') else 0
        nx = NEXT[cur]
        nx = 3 if ww < wh and nx in (1, 2, 4) else nx
        pr.append(('lay', round((b[0] + b[2]) / 2, 2), round((b[1] + b[3]) / 2, 2), (int(ww > wh), nx), 'the layout button')
                  if b[2] > b[0] else None)
    return pr


AIM_RUNS = 4   # (part_touch: the taps runs at most, each aimed at the layouts the last one showed; 568 x 320 at 21:9 takes 3)


def part_touch(out, fails, sizes):
    only = os.environ.get('BWPORT_TEST_PHONES', '')   # (a quick A/B: the phones named, e.g. tiny,small)
    items = [(pn, ww, wh, ins, wide) for (pn, pw, ph, ins) in PHONES if not only or pn in only.split(',')
             for (ww, wh) in ((pw, ph), (ph, pw)) for wide in WIDES]
    rows = [[] for _ in items]

    def one(it, fails):
        (pn, ww, wh, ins, wide), sizes, checks = it, rows[items.index(it)], 0
        tag = '%s %dx%d %s' % (pn, ww, wh, wide)
        views = {}
        res0 = run(out, 'layout', ww, wh, ins, wide, steps(STEP_L), '')
        lay = layouts(res0, views)
        todo = []
        for k, (l, s) in enumerate(CONF):
            r, c = lay.get((LAYNUM[l], s), (None, None))
            if c is None:
                fails.append('%s %s swap %d: no controls line' % (tag, l, s))
                continue
            top = c['top']
            sizes.append('%s\t%d\t%d\t%s\t%d\t%d\t%.1f\t%.1f\t%.1f\t%.1f\t%.1f' % (pn, ww, wh, wide, LAYNUM[l], s, top[2] - top[0], top[3] - top[1],
                         (r[2] - r[0]) if r else 0, (r[3] - r[1]) if r else 0, c['dpad'][2]))
            # (the screens' box: the view; the touch screen in it is exactly 4:3, up to 4 units short of the box's side)
            box = views.get((LAYNUM[l], s), list(top))
            n, ok = layout_checks('%s %s swap %d' % (tag, l, s), l, s, r, c, box, ww, wh, fails)
            checks += n
            if ok:
                todo.append((l, s, k, (r, c, box), conf_probes(l, s, r, c, ww, wh)))
        # (each layout's step as long as its taps need, 8 frames a tap: was 360 frames for any number)
        step = max([STEP_L] + [12 + GAP * len(pr) + 12 for (_, _, _, _, pr) in todo])
        # each probe aimed at a layout as the layout run showed it. The taps run's own inputs can change what the game shows and with
        # it the picture's width (Gen 5's cap per map, map_load.c: the town save's D-pad taps walk into a house, whose map keeps 2.13
        # where the town's has 32:9, so 21:9 goes from 448 to 408 wide and the screens and the controls move with it): the probes from
        # there on are aimed again at the layouts that run showed at their frames, and the taps run again (the same inputs up to the
        # change, so the game makes the same change at the same frame), until every probe met the layout it was aimed at
        # (BWPORT_TEST_AIM_ONCE=1: the one run, aimed at the layout run's layouts, as before 2026-12-02: the A/B)
        plan = [(l, s, i, T0 + step * k + 12 + GAP * i, aim, p) for (l, s, k, aim, pr) in todo for i, p in enumerate(pr)]
        base = {(l, s): aim for (l, s, _, aim, _) in todo}
        once = os.environ.get('BWPORT_TEST_AIM_ONCE', '0') not in ('', '0')
        aimed = {}   # ((layout, swap), touch rect, controls) -> its probes
        for runs in range(1, (1 if once else AIM_RUNS) + 1):
            keys = ['hold:%.2f,%.2f@f%d-f%d' % (p[1], p[2], fr, fr + 4) for (_, _, _, fr, _, p) in plan if p is not None]
            res = run(out, 'taps', ww, wh, ins, wide, steps(step), ' '.join(keys))
            sh = None if once else shown(res)
            if sh is None:
                if not once:
                    checks += 1
                    fails.append('%s: the taps run logged no "at" lines (an exe from before 2026-12-02)' % tag)
                break
            moved = []
            for j, (l, s, i, fr, aim, p) in enumerate(plan):
                now = shown_at(sh, fr)
                if now is None or now[0] != (LAYNUM[l], s) or now[2] is None or now[1:] == tuple(aim):
                    continue
                key = (now[0], tuple(now[1]), repr(now[2]))
                if key not in aimed:
                    aimed[key] = conf_probes(l, s, now[1], now[2], ww, wh)
                moved.append((j, (l, s, i, fr, now[1:], aimed[key][i])))
            if not moved or runs == AIM_RUNS:
                break
            for (j, e) in moved:
                plan[j] = e
        # every other layout a probe was aimed at, checked as the layout run's are
        seen = set()
        for (l, s, _, fr, (r, c, box), p) in plan:
            if p is None or (r, c, box) == base[(l, s)]:
                continue
            key = (l, s, tuple(r), repr(c))
            if key not in seen:
                seen.add(key)
                checks += layout_checks('%s %s swap %d, the top %d wide (from f%d)' % (tag, l, s, c['wt'], fr), l, s, r, c, box, ww, wh, fails)[0]
        # each picture drawn into a box of its own width, also where the game changed the width (TOUCHLOG "stretch", StretchCheck:
        # BWPORT_VIEW_OLD=1, the view of the frame's start, fails where the house's map narrows the picture)
        for (what, rr) in (('layout', res0), ('taps', res)):
            checks += 1
            st = [' '.join(t) for t in rr if t and t[0] == 'stretch']
            if st:
                fails.append('%s: the %s run drew %d pictures into a box of another width: %s' % (tag, what, len(st), st[0]))
        with _lock:
            AIMS.append('%s\t%d\t%s' % (tag, runs, ' '.join(sorted({str(a[1]['wt']) for (_, _, _, _, a, p) in plan if p is not None}))))
        tp = [(int(t[1]), int(t[4]), int(t[5])) for t in res if len(t) == 6 and t[0] == 'tp' and t[3] == '1']
        kl = [(int(t[1]), int(t[2])) for t in res if len(t) == 3 and t[0] == 'keys']
        tl = {'menu': [int(t[1]) for t in res if len(t) == 2 and t[0] == 'menu'], 'ff': [int(t[1]) for t in res if len(t) == 3 and t[0] == 'ff']}
        lb = [(int(t[1]), int(t[2]), int(t[3])) for t in res if len(t) == 4 and t[0] == 'laybtn']
        for (l, s, i, fr, aim, p) in plan:
            # the layout shown at the probe's frame is the one it was aimed at (the last taps run's)
            now = None if sh is None else shown_at(sh, fr)
            if sh is not None and (now is None or now[0] != (LAYNUM[l], s) or now[1:] != tuple(aim)):
                checks += 1
                fails.append('%s %s swap %d: probe %d at f%d aimed at the layout with the top %d wide, the one shown was %s (%d taps runs)' % (
                    tag, l, s, i, fr, aim[1]['wt'], 'none' if now is None or now[2] is None else 'layout %d swap %d, the top %d wide' % (
                        now[0] + (now[2]['wt'],)), runs))
                continue
            if p is None:
                continue
            kind, x, y, ex, what = p
            checks += 1
            head = '%s %s swap %d: %s (%.2f, %.2f)' % (tag, l, s, what, x, y)
            got = [(gx, gy) for (v, gx, gy) in tp if fr <= v <= fr + 6]
            if kind == 'lay':
                hit = [(o, n) for (v, o, n) in lb if fr <= v <= fr + 6]
                masks = [m for (v, m) in kl if fr <= v <= fr + 6 and m]
                if hit != [ex] or masks:
                    fails.append('%s: set %s, not %s (orientation, layout), pad bits %s' % (head, hit, ex, ['%03x' % m for m in masks]))
            elif kind == 'none':
                if got:
                    fails.append('%s: a touch at %s' % (head, got[0]))
            elif kind in tl:
                hit = [v for v in tl[kind] if fr <= v <= fr + 6]
                masks = [m for (v, m) in kl if fr <= v <= fr + 6 and m]
                if not hit or masks:
                    fails.append('%s: %s, pad bits %s' % (head, 'taken' if hit else 'no %s tap' % kind, ['%03x' % m for m in masks]))
            elif kind == 'tp':
                if not got:
                    fails.append('%s: no touch' % head)
                elif (ex[0] is not None and abs(got[0][0] - ex[0]) > 1) or (ex[1] is not None and abs(got[0][1] - ex[1]) > 1):
                    fails.append('%s: landed at %s, not %s' % (head, got[0], ex))
            else:
                masks = [m for (v, m) in kl if fr <= v <= fr + 6 and m]
                if masks != [1 << BIT[ex]]:
                    fails.append('%s: pad bits %s, not %03x' % (head, ['%03x' % m for m in masks], 1 << BIT[ex]))
        return checks
    n = fan(items, one, fails)
    for r in rows:
        sizes.extend(r)
    with open(os.path.join(out, 'aims.tsv'), 'w') as f:   # (each phone, orientation and Widescreen: its taps runs, the top widths probed)
        f.write('run\ttaps_runs\ttop_widths\n' + '\n'.join(sorted(AIMS)) + '\n')
    return n


def px_checks(head, top, r, s, fails):
    """2026-12: each screen's edges on whole pixels of the drawable (s pixels a window unit: 1 on the desktops and Android, an
    iPhone's nativeScale; BWPORT_TOUCH_PIXELS=s sets the grid on the desktop) and the touch screen exactly the DS's 4:3, 4n x 3n
    pixels (sim_layout.c SimLayout_Snap43). BWPORT_QUADS_OLD=1 fails (no snap: a pixel row cut by an edge showed the other
    screen's row, the sliver), and so do edges on whole points at 2.88 / 2.608 (an iPhone 12 / 13 mini, a Plus)"""
    e = 0.0051 * s + 1e-3   # (the log's 2 decimals)
    off = lambda v: abs(v * s - round(v * s)) > e
    bad = ['top %.2f' % v for v in top if off(v)]
    if r is not None and r[2] > r[0]:
        bad += ['touch %.2f' % v for v in r if off(v)]
        w, h = round((r[2] - r[0]) * s), round((r[3] - r[1]) * s)
        if w % 4 or w * 3 != h * 4:
            bad.append('the touch screen %d x %d pixels, not 4:3' % (w, h))
    if bad:
        fails.append('%s: not on whole pixels at %g a unit: %s (top %s, touch %s)' % (head, s, ' '.join(bad[:4]), top, r))
    return 1


def place_checks(head, c, sh, top, box, r, l, s, ww, wh, fails):
    """2026-12 (BWPORT_TOUCH_PLACE_OLD=1: before; fails these): the controls and the touch screen in the safe area, the picture
    may reach under its insets; top only and picture in picture fill the display (landscape: its height or width; portrait: its
    width), the other landscape layouts reach the safe area's bottom; landscape SELECT, menu and START side by side at the middle
    (big top swapped: SELECT and START at the zones' bottoms); a layout button; picture in picture's touch screen over the top
    screen's lower right quarter"""
    land, n = ww > wh, 0
    # (upright, picture in picture is stacked: 2026-12-03, no corner layout upright)
    l = 'stacked' if l == 'pip' and not land else l
    sa = c.get('SAFE', [0, 0, ww, wh])
    e = 0.5
    out_ = []
    for k, h in sh.items():
        b = h[1:] if h[0] == 'r' else (h[1] - h[3], h[2] - h[3], h[1] + h[3], h[2] + h[3])
        if b[0] < sa[0] - e or b[1] < sa[1] - e or b[2] > sa[2] + e or b[3] > sa[3] + e:
            out_.append(k)
    if r is not None and (r[0] < sa[0] - e or r[1] < sa[1] - e or r[2] > sa[2] + e or r[3] > sa[3] + e):
        out_.append('the touch screen %s' % r)
    n += 1
    if out_:
        fails.append('%s: outside the safe area %s: %s' % (head, sa, ' '.join(out_)))
    n += 1
    if l in ('top', 'pip'):
        if not ((land and top[3] - top[1] >= wh - 1) or top[2] - top[0] >= ww - 1):
            fails.append('%s: the top screen %.0f x %.0f does not fill the display %d x %d' % (head, top[2] - top[0], top[3] - top[1], ww, wh))
    elif land and box[3] < sa[3] - 1:
        fails.append('%s: the screens end at %.0f, above the safe area\'s bottom %.0f' % (head, box[3], sa[3]))
    if land and not (l == 'big' and s):
        n += 1
        se, me, st = c['SELECT'], c['MENU'], c['START']
        cy = [(b[1] + b[3]) / 2 for b in (se, me, st)]
        mx = (me[0] + me[2]) / 2
        if not (se[2] <= me[0] and me[2] <= st[0] and max(cy) - min(cy) < 1 and abs(mx - (sa[0] + sa[2]) / 2) < 2):
            fails.append('%s: SELECT %s, menu %s, START %s are not side by side at the middle' % (head, se, me, st))
    n += 1
    ly = c.get('LAYOUT')
    if ly is None or ly[2] <= ly[0]:
        fails.append('%s: no layout button' % head)
    if l == 'pip' and not land:
        # upright picture in picture: the corner screen as Widescreen Off has it (0.4 of the safe width: 150 x 112 on a 375 pt
        # phone, 0.59 points a DS pixel), not 0.4 of a wide top screen's scale (96 x 72 at 21:9), or the top's height less 16
        n += 1
        want = min(0.4 * (sa[2] - sa[0]), (top[3] - top[1] - 16) * 4 / 3) - 5   # (5: the 4:3 snap)
        if r is None or r[2] - r[0] < want:
            fails.append('%s: the corner touch screen %s is %.0f wide, under %.0f' % (head, r, (r[2] - r[0]) if r else 0, want))
    if l == 'pip':
        # (upright, a wide top screen is lower than the corner screen's Widescreen Off size is twice: then it reaches above the middle)
        n += 1
        if r is None or r[0] < (top[0] + top[2]) / 2 or (land and r[1] < (top[1] + top[3]) / 2) or r[1] < top[1] - e or r[2] > top[2] + e or r[3] > top[3] + e:
            fails.append('%s: picture in picture\'s touch screen %s is not in the top screen %s\'s lower right quarter' % (head, r, top))
    return n


def part_orient(out, fails):
    """the layout per orientation (2026-12): ScreenLayout big top (landscape), ScreenLayoutPortrait top only; the phone turns to
    portrait, the layout button there sets the portrait one alone (top only -> stacked), it turns back: big top again"""
    pn, ww, wh, ins = PHONES[0]
    cfg = ['f%d:layout=big' % T0, 'f%d:layoutp=top' % T0, 'f%d:window=%dx%d' % (T0 + 30, wh, ww), 'f%d:window=%dx%d' % (T0 + 120, ww, wh),
           'f%d:quit=1' % (T0 + 170)]
    res = run(out, 'orient0', ww, wh, ins, 'full', cfg, '')
    cs = [t for t in res if t and t[0] == 'controls']
    lay = None
    for t in cs:
        d = {t[i]: [float(x) for x in t[i + 1:i + 5]] for i in range(14, len(t) - 4, 5)}
        if int(t[2]) == 3 and 'LAYOUT' in d:
            lay = d['LAYOUT']
    if lay is None:
        fails.append('orient: no portrait top only with a layout button: %s' % [t[2] for t in cs])
        return 1
    x, y = (lay[0] + lay[2]) / 2, (lay[1] + lay[3]) / 2
    res = run(out, 'orient', ww, wh, ins, 'full', cfg, 'hold:%.2f,%.2f@f%d-f%d' % (x, y, T0 + 80, T0 + 84), keep_ini=True)
    effs = []
    for t in res:
        if t and t[0] == 'controls' and (not effs or effs[-1] != int(t[2])):
            effs.append(int(t[2]))
    lb = [(int(t[2]), int(t[3])) for t in res if len(t) == 4 and t[0] == 'laybtn']
    ini = open(os.path.join(out, 'orient.ini')).read() if os.path.exists(os.path.join(out, 'orient.ini')) else ''
    if effs[-4:] != [2, 3, 0, 2] or lb != [(0, 0)] or 'ScreenLayout=large' not in ini or 'ScreenLayoutPortrait=vertical' not in ini:
        fails.append('orient: layouts %s (not ... 2 3 0 2), layout button %s (not portrait stacked), saved %s' % (
            effs, lb, [l for l in ini.split('\n') if l.startswith('ScreenLayout')]))
    return 1


def part_dpad(out, fails):
    """a finger on the D-pad's left arm, held (moving a little) while the layout goes stacked -> big top (the D-pad moves and
    shrinks: measured against the new centre the finger sat in its dead zone and LEFT was let go)"""
    pn, ww, wh, ins = PHONES[0]
    lay = layouts(run(out, 'layout', ww, wh, ins, 'off', steps(STEP_L), ''))
    c = lay.get((0, 0), (None, None))[1]
    if c is None:
        fails.append('dpad: no controls line')
        return 1
    dx, dy, dc = c['dpad']
    a, b = T0 + 20, T0 + 80
    cfg = ['f%d:layout=stacked' % T0, 'f%d:layout=big' % (T0 + 50), 'f%d:quit=1' % (T0 + 120)]
    # (a drag of half a point: a thumb's motion events, which measure the finger again)
    res = run(out, 'dpad', ww, wh, ins, 'off', cfg, 'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (dx - dc, dy, dx - dc + 0.5, dy, a, b))
    ch = [(v, m) for (v, m) in [(int(t[1]), int(t[2])) for t in res if len(t) == 3 and t[0] == 'keys'] if a <= v <= b + 3]
    if [m for (v, m) in ch] != [1 << BIT['LEFT'], 0] or ch[1][0] < b:
        fails.append('dpad: a left arm held f%d-f%d across stacked -> big top (f%d) gave %s, not %03x until the lift' % (
            a, b, T0 + 50, ['f%d:%03x' % (v, m) for (v, m) in ch], 1 << BIT['LEFT']))
    # two fingers, the D-pad's left arm and A, down together and held across the same switch: both stay pressed until they lift
    ax, ay = (c['A'][0] + c['A'][2]) / 2, (c['A'][1] + c['A'][3]) / 2
    res = run(out, 'dpad2', ww, wh, ins, 'off', cfg, 'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d hold:%.2f,%.2f@f%d-f%d' % (
        dx - dc, dy, dx - dc + 0.5, dy, a, b, ax, ay, a, b))
    both = 1 << BIT['LEFT'] | 1 << BIT['A']
    ch = [(v, m) for (v, m) in [(int(t[1]), int(t[2])) for t in res if len(t) == 3 and t[0] == 'keys'] if a <= v <= b + 3]
    k = [i for i, (v, m) in enumerate(ch) if m == both]
    if not k or ch[k[0]][0] > a + 4 or [m for (v, m) in ch[k[0]:]] != [both, 0] or ch[-1][0] < b:
        fails.append('dpad: the left arm and A held f%d-f%d across stacked -> big top (f%d) gave %s, not %03x until the lift' % (
            a, b, T0 + 50, ['f%d:%03x' % (v, m) for (v, m) in ch], both))
    return 2


def part_pixels(out, fails):
    """the screens' edges on whole pixels at an iPhone's fractional scale (BWPORT_TOUCH_PIXELS=s: the snap grid alone, the desktop
    still draws a pixel a unit): 2.88 (a 12 / 13 mini, 375 points wide) on the 667 x 375 window, 2.608 (a Plus) on the Pro Max's;
    on whole points the edges cut pixel rows there and the sliver came back"""
    n = 0
    items = [(pn, ww, wh, ins, s, wide) for (pn, pw, ph, ins), s in ((PHONES[1], 2.88), (PHONES[0], 2.608)) for (ww, wh) in ((pw, ph), (ph, pw))
             for wide in ('off', '21:9')]

    def one(it, fails):
        (pn, ww, wh, ins, s, wide), n = it, 0
        lay = layouts(run(out, 'pixels', ww, wh, ins, wide, steps(STEP_L), '', env={'BWPORT_TOUCH_PIXELS': '%g' % s}))
        for (l, sw) in CONF:
            r, c = lay.get((LAYNUM[l], sw), (None, None))
            head = 'pixels %s %dx%d %s %s swap %d' % (pn, ww, wh, wide, l, sw)
            n += 1
            if c is None:
                fails.append(head + ': no controls line')
                continue
            n += px_checks(head, c['top'], r if l != 'top' else None, s, fails)
        return n
    n += fan(items, one, fails)
    return n


def part_migrate(out, fails):
    """an ini from before ScreenLayoutPortrait (2026-12; sim_config.c): upright, the layout is ScreenLayout when that is top only, else
    stacked (big top and side by side don't fit; 2026-12-03: picture in picture is landscape's alone); and a saved upright picture in
    picture (ScreenLayoutPortrait=pip, written by the builds before 2026-12-03) reads as stacked, and is saved so; its places
    (TouchPlacePortraitPip) are dropped as read and not saved again (2026-12-04)"""
    pn, wh, ww, ins = PHONES[0]   # (upright: 430 x 932)
    n = 0
    items = (('top', 3), ('pip', 0), ('large', 0), ('horizontal', 0), ('portrait-pip', 0))

    def one(it, fails):
        (lay, want), n = it, 0
        if lay == 'portrait-pip':
            # (saved by the layout editor's Done after the D-pad moved 30 points up, cfgscript layedit=1 then 0: stacked; landscape keeps
            # picture in picture)
            # (2026-12-04: its places too, TouchPlacePortraitPip: dropped as read, so the save leaves them out; landscape's kept)
            ini = 'FrameRate=60\nScreenLayoutPortrait=pip\nTouchPlacePortraitPip=screen:5000,5000 dpad:1000,5000\nTouchPlaceLandscapePip=dpad:1100,6000\n'
            cfg = ['f%d:layedit=1' % (T0 + 10), 'f%d:layedit=0' % (T0 + 50), 'f%d:quit=1' % (T0 + 70)]
            c0 = [c for c in ctls(run(out, 'migrate-pp0', ww, wh, ins, 'off', cfg[:1] + ['f%d:quit=1' % (T0 + 30)], '', layout='pip', ini=ini))
                  if c['MODE'][0] == 1]
            if not c0:
                fails.append('migrate: ScreenLayoutPortrait=pip: the editor did not open')
                return n + 1
            dx, dy, _ = c0[-1]['dpad']
            res = run(out, 'migrate-pp', ww, wh, ins, 'off', cfg, 'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (dx, dy, dx, dy - 30, T0 + 20, T0 + 40),
                      layout='pip', ini=ini, keep_ini=True)
            effs = [int(t[2]) for t in res if t and t[0] == 'controls']
            sv = open(os.path.join(out, 'migrate-pp.ini')).read() if os.path.exists(os.path.join(out, 'migrate-pp.ini')) else ''
            tp = [l for l in sv.split('\n') if l.startswith('TouchPlace') and 'Pip' in l]
            sv = [l for l in sv.split('\n') if l.startswith('ScreenLayout')]
            n += 3
            if tp != ['TouchPlaceLandscapePip=dpad:1100,6000']:
                fails.append('migrate: TouchPlacePortraitPip read and saved as %s (only the landscape one wanted)' % tp)
            if not effs or set(effs) != {want}:
                fails.append('migrate: ScreenLayoutPortrait=pip shows layouts %s upright, not %d' % (sorted(set(effs)), want))
            if sv != ['ScreenLayout=pip', 'ScreenLayoutPortrait=vertical']:
                fails.append('migrate: ScreenLayoutPortrait=pip saved as %s' % sv)
            return n
        res = run(out, 'migrate', ww, wh, ins, 'off', ['f%d:quit=1' % (T0 + 20)], '', layout=lay)
        effs = [int(t[2]) for t in res if t and t[0] == 'controls']
        n += 1
        if not effs or effs[-1] != want:
            fails.append('migrate: ScreenLayout=%s without ScreenLayoutPortrait shows layout %s upright, not %d' % (lay, effs[-1:], want))
        return n
    n += fan(items, one, fails)
    return n


def part_held(out, fails):
    """a finger on the touch screen (the stylus) while the layout changes under it, by a tap on the layout button with another
    finger or by the setting (cfgscript layoutp=): its stroke ends there (sim_touch.cpp EndStylus), the game sees no touch from
    the change until the finger lifts (before: the finger clamped to the new touch screen's edge, pressed there for frames); a
    finger on the D-pad held across the same tap keeps its direction"""
    pn, wh, ww, ins = PHONES[0]   # (upright: 430 x 932, stacked -> picture in picture)
    lay = layouts(run(out, 'layout', ww, wh, ins, 'off', steps(STEP_L), ''))
    r, c = lay.get((0, 0), (None, None))
    if c is None or r is None or 'LAYOUT' not in c:
        fails.append('held: no upright stacked layout with a layout button')
        return 1
    a, b = T0 + 20, T0 + 80
    cfg = ['f%d:layout=stacked' % T0, 'f%d:layoutp=stacked' % T0, 'f%d:quit=1' % (T0 + 120)]
    cx, cy = (r[0] + r[2]) / 2, (r[1] + r[3]) / 2
    dx, dy, dc = c['dpad']
    ly = c['LAYOUT']
    tap = 'hold:%.2f,%.2f@f%d-f%d' % ((ly[0] + ly[2]) / 2, (ly[1] + ly[3]) / 2, a + 20, a + 24)
    n = 0
    for name, keys, cf in (('held', 'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d %s' % (cx - 20, cy, cx + 20, cy, a, b, tap), cfg),
                           ('held-cfg', 'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (cx - 20, cy, cx + 20, cy, a, b), cfg[:-1] + ['f%d:layoutp=top' % (a + 20)] + cfg[-1:]),
                           ('held-dpad', 'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d %s' % (dx - dc, dy, dx - dc + 0.5, dy, a, b, tap), cfg)):
        res = run(out, name, ww, wh, ins, 'off', cf, keys)
        n += 1
        lb = [int(t[1]) for t in res if len(t) == 4 and t[0] == 'laybtn']
        ch = a + 20 if name == 'held-cfg' else lb[0] if lb else None
        if ch is None:
            fails.append('%s: the layout button tap set no layout' % name)
            continue
        if name == 'held-dpad':
            ks = [(v, m) for (v, m) in [(int(t[1]), int(t[2])) for t in res if len(t) == 3 and t[0] == 'keys'] if a <= v <= b + 3]
            if [m for (v, m) in ks] != [1 << BIT['LEFT'], 0] or ks[1][0] < b:
                fails.append('held-dpad: a left arm held f%d-f%d across a layout button tap (f%d) gave %s, not %03x until the lift' % (
                    a, b, ch, ['f%d:%03x' % (v, m) for (v, m) in ks], 1 << BIT['LEFT']))
            continue
        tps = [(int(t[1]), int(t[3])) for t in res if len(t) == 6 and t[0] == 'tp']
        before = [v for (v, d) in tps if d == 1 and a <= v < ch]
        after = [v for (v, d) in tps if d == 1 and v > ch]
        if not before or after:
            fails.append('%s: the stylus held f%d-f%d across a layout change (f%d): touched %d frames before, %d after (%s)' % (
                name, a, b, ch, len(before), len(after), ['f%d' % v for v in after[:4]]))
    return n


def part_fit(out, fails):
    checks = 0
    seq = ['layout=stacked', 'layout=big', 'swap=1', 'layout=top', 'swap=0', 'layout=big', 'layout=side', 'layout=stacked']
    items = (('fit-phone', 932, 430, ['932x430', '430x932']), ('fit-desk', 0, 0, ['1100x600', '700x780']))

    def one(it, fails):
        (name, ww, wh, wins), checks = it, 0
        cfg, f = [], T0
        for rep in range(3):
            for w in wins:
                cfg.append('f%d:window=%s' % (f, w))
                f += 15
                for st in seq:
                    cfg.append('f%d:%s' % (f, st))
                    f += 15
        cfg.append('f%d:quit=1' % (f + 20))
        for smooth in (0, 1) if ww else (0,):
            # (smooth: Smooth motion at 120, an in-between after each keyframe: they are drawn with their size, so StretchCheck sees them
            # too, its "midcheck" lines; before 2026-12 they were drawn without, and no check saw them)
            ini = 'FrameRate=120\nInterpolation=on\n' if smooth else 'FrameRate=60\n'
            res = run(out, name + ('-smooth' if smooth else ''), ww, wh, None, 'full', cfg, '', ini=ini,
                      env={'BWPORT_FRAMERATE': '120'} if smooth else None)   # (mac_run.sh's default: unlimited, no in-betweens)
            n = sum(1 for t in res if t and t[0] == 'stretch')
            checks += 1
            lays = sum(1 for t in res if t and t[0] == 'layout')
            mids = sum(1 for t in res if t and t[0] == 'midcheck')
            if n or lays < 10 or (smooth and mids < 3):
                ex = [' '.join(t) for t in res if t and t[0] == 'stretch'][:3]
                fails.append('%s%s: %d stretched frames in %d layout changes (%d midcheck lines) %s' % (
                    name, ' smooth' if smooth else '', n, lays, mids, ex))
        return checks
    checks += fan(items, one, fails)
    return checks


def ctl(t):
    """a controls line as a dict: NAME -> its four numbers (MODE: edit, hidden, places, room)"""
    d = {t[i]: [float(x) for x in t[i + 1:i + 5]] for i in range(14, len(t) - 4, 5)}
    d['eff'], d['top'], d['dpad'] = int(t[2]), [float(x) for x in t[6:10]], [float(x) for x in t[11:14]]
    d['wt'] = int(t[4])
    return d


def ctls(res):
    return [ctl(t) for t in res if t and t[0] == 'controls']


def mid(r):
    return ((r[0] + r[2]) / 2, (r[1] + r[3]) / 2)


def face(c):
    return [c['Y'][0], c['X'][1], c['A'][2], c['B'][3]]


def near(a, b, e):
    return all(abs(x - y) <= e for x, y in zip(a, b))


def in_safe(r, s, e=0.02):
    return r[0] >= s[0] - e and r[1] >= s[1] - e and r[2] <= s[2] + e and r[3] <= s[3] + e


def meets(a, b):
    return a[0] < b[2] and b[0] < a[2] and a[1] < b[3] and b[1] < a[3]


def exact43(r, fails, head):
    w, h = r[2] - r[0], r[3] - r[1]
    if abs(w * 3 - h * 4) > 0.05 or abs(w - round(w)) > 0.02:
        fails.append('%s: touch screen %.2f x %.2f, not 4n x 3n' % (head, w, h))


def part_wide(out, fails):
    """2026-12-03: Widescreen per orientation (WidescreenPortrait; sim_config.c, sim_main.cpp SIM_WideTopWidth): on the 956 x 440 phone,
    Widescreen=16:9 and WidescreenPortrait=off: landscape's top screen is wider than 256 DS pixels (the controls line's picture width),
    upright 256, through three turns (cfgscript window=) and back, then upright widep=16:9 and widep=off while it runs (wider, 256
    again; upright Full is 256 in stacked: the top's room is narrower than 4:3); the first layout after a turn or a change is the
    picture drawn before it, at its width (two layout lines at most), then the new width; at 60 and with Smooth motion at 120, no
    picture drawn into a box of another width (TOUCHLOG "stretch"; "midcheck": the in-betweens checked). An ini from before the key (no WidescreenPortrait): upright follows Widescreen; a tap on the layout button
    saves both keys (the old ini: upright as Widescreen; the new: off kept). Broken variants: the build before (upright follows
    Widescreen), BWPORT_VIEW_OLD=1 (stretched frames)"""
    pn, ww, wh, ins = PHONES[2]
    cfg, f = [], T0 + 20
    for k in range(3):
        cfg += ['f%d:window=%dx%d' % (f, wh, ww), 'f%d:window=%dx%d' % (f + 30, ww, wh)]
        f += 60
    cfg += ['f%d:window=%dx%d' % (f, wh, ww), 'f%d:widep=16:9' % (f + 30), 'f%d:widep=off' % (f + 60), 'f%d:quit=1' % (f + 90)]
    want = ['L+', 'P='] * 4 + ['P+', 'P=']
    items = [('turn', 0), ('turn', 1), ('old', 0), ('new', 0)]

    def one(it, fails):
        (kind, smooth), n = it, 1
        if kind == 'turn':
            ini = ('FrameRate=120\nInterpolation=on\n' if smooth else 'FrameRate=60\n') + 'WidescreenPortrait=off\n'
            res = run(out, 'wide-turn%s' % ('-smooth' if smooth else ''), ww, wh, ins, '16:9', ['f%d:layout=stacked' % T0] + cfg, '', ini=ini,
                      env={'BWPORT_FRAMERATE': '120'} if smooth else None)
            seq, cnt = [], []
            for t in res:
                if t and t[0] == 'controls':
                    c = ctl(t)
                    st = ('L' if c['SAFE'][2] - c['SAFE'][0] > c['SAFE'][3] - c['SAFE'][1] else 'P') + ('+' if int(t[4]) > 256 else '=')
                    if not seq or seq[-1] != st:
                        seq.append(st)
                        cnt.append(0)
                    cnt[-1] += 1
            # (the first state after a turn followed by the same orientation's other width: the picture drawn before the turn)
            keep = [i for i in range(len(seq)) if not ((i == 0 or seq[i - 1][0] != seq[i][0]) and i + 1 < len(seq) and seq[i + 1][0] == seq[i][0])]
            long_ = [(seq[i], cnt[i]) for i in range(len(seq)) if i not in keep and cnt[i] > 2]
            raw, seq = seq, [seq[i] for i in keep]
            st = sum(1 for t in res if t and t[0] == 'stretch')
            mids = sum(1 for t in res if t and t[0] == 'midcheck')
            n += 1
            if seq != want or long_:
                fails.append('wide%s: landscape 16:9 / upright off gave the picture widths %s (+ wider than 256, = 256; %s with the turns\' '
                             'first layouts), not %s; the old width kept after a turn for %s layout lines' % (' smooth' if smooth else '', seq, raw, want, long_))
            if st or (smooth and mids < 3):
                ex = [' '.join(t) for t in res if t and t[0] == 'stretch'][:3]
                fails.append('wide%s: %d stretched frames through the turns (%d midcheck lines) %s' % (' smooth' if smooth else '', st, mids, ex))
            return n
        # (upright from the start; a tap on the layout button saves the settings)
        ini = 'FrameRate=60\n' + ('' if kind == 'old' else 'WidescreenPortrait=off\n')
        r0 = [t for t in run(out, 'wide-%s0' % kind, wh, ww, ins, '16:9', ['f%d:layout=stacked' % T0, 'f%d:quit=1' % (T0 + 20)], '', ini=ini)
              if t and t[0] == 'controls']
        if not r0 or 'LAYOUT' not in ctl(r0[-1]):
            fails.append('wide %s ini: no upright layout' % kind)
            return n
        n += 2
        wt = int(r0[-1][4])
        if (wt > 256) != (kind == 'old'):
            fails.append('wide %s ini: upright the picture is %d wide (Widescreen=16:9, %s)' % (kind, wt, 'no WidescreenPortrait' if kind == 'old'
                                                                                              else 'WidescreenPortrait=off'))
        ly = mid(ctl(r0[-1])['LAYOUT'])
        run(out, 'wide-%s' % kind, wh, ww, ins, '16:9', ['f%d:layout=stacked' % T0, 'f%d:quit=1' % (T0 + 50)],
            'tap:%.2f,%.2f@f%d' % (ly[0], ly[1], T0 + 20), ini=ini, keep_ini=True)
        p = os.path.join(out, 'wide-%s.ini' % kind)
        sv = [l for l in (open(p).read() if os.path.exists(p) else '').split('\n') if l.startswith('Widescreen')]
        land = [l for l in sv if l.startswith('Widescreen=')]
        por = [l for l in sv if l.startswith('WidescreenPortrait=')]
        if not land or land[0] in ('Widescreen=off', 'Widescreen=full') or not por or (por[0] == 'WidescreenPortrait=off') != (kind == 'new') \
                or (kind == 'old' and por[0].split('=')[1] != land[0].split('=')[1]):
            fails.append('wide %s ini: saved %s' % (kind, sv))
        return n
    return fan(items, one, fails)


def part_edit(out, fails):
    """the layout editor (2026-12, sim_touch.cpp; docs/widescreen.md "Layout editor") on the 956 x 440 phone, picture in picture: it opens
    (cfgscript layedit=1, and a long press on the layout button, which then does not cycle the layout), a drag on the touch screen's
    corner dot sizes it (4:3, the far corner kept), drags move the touch screen, the D-pad and A / B / X / Y (the group left half over
    the touch screen: a tap there is the stylus's, beside it A's), Done keeps them through two turns (portrait has its own: stacked
    there since 2026-12-03, its touch screen stays put), a restart
    (the ini), a smaller phone (clamped into its safe area, the menu off the touch screen); Cancel undoes, Reset gives the layout's own"""
    pn, ww, wh, ins = PHONES[2]
    n = 0
    a0 = T0 + 20
    base = ['f%d:layout=pip' % T0, 'f%d:layoutp=pip' % T0]
    res = run(out, 'edit0', ww, wh, ins, 'off', base + ['f%d:layedit=1' % a0, 'f%d:window=%dx%d' % (a0 + 40, wh, ww), 'f%d:quit=1' % (a0 + 80)], '')
    cs = ctls(res)
    dflt = [c for c in cs if c.get('MODE', [0])[0] == 0 and c['eff'] == 4 and c['SAFE'][2] > c['SAFE'][3]]
    el = [c for c in cs if c.get('MODE', [0])[0] == 1 and c['SAFE'][2] > c['SAFE'][3]]
    ep = [c for c in cs if c.get('MODE', [0])[0] == 1 and c['SAFE'][2] < c['SAFE'][3]]
    n += 1
    if not dflt or not el or not ep or 'HANDLE' not in el[-1] or 'DONE' not in ep[-1]:
        fails.append('edit: the editor did not open (layedit=1) or stay open through a turn: %d default, %d landscape, %d portrait lines' % (len(dflt), len(el), len(ep)))
        return n
    d0, e, p = dflt[-1], el[-1], ep[-1]
    s = e['SAFE']
    sw, sh = s[2] - s[0], s[3] - s[1]
    for c, o in ((e, 'landscape'), (p, 'portrait')):
        n += 1
        if not all(in_safe(c[b], c['SAFE']) for b in ('DONE', 'RESET', 'CANCEL')):
            fails.append('edit: the %s bar is outside the safe area' % o)
    t0 = e['TOUCH']
    hx, hy, ox, oy = e['HANDLE']
    h1 = (t0[3] - t0[1]) + 45
    w1 = h1 * 4 / 3
    c1 = (ox - w1 / 2 if hx < ox else ox + w1 / 2, oy - h1 / 2 if hy < oy else oy + h1 / 2)   # (the centre once sized: the far corner kept)
    tgt = (s[0] + 0.24 * sw, s[1] + 0.7 * sh)
    dtg = (s[0] + 0.86 * sw, s[1] + 0.74 * sh)
    fc = mid(face(e))
    ftg = (tgt[0] + w1 / 2, tgt[1] - h1 / 2)   # (A / B / X / Y centred on the touch screen's upper right corner)
    dx, dy, dc = e['dpad']
    keys = ['drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (hx, hy, hx + (-60 if hx < ox else 60), hy + (-45 if hy < oy else 45), a0 + 20, a0 + 40),
            'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (c1[0], c1[1], tgt[0], tgt[1], a0 + 50, a0 + 80),
            'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (dx, dy, dtg[0], dtg[1], a0 + 90, a0 + 110),
            'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (fc[0], fc[1], ftg[0], ftg[1], a0 + 120, a0 + 140)]
    a1 = a0 + 200
    pc = mid(p['TOUCH'])   # (portrait: its own editor; stacked there (2026-12-03): a drag on the touch screen does not move it)
    a2 = a1 + 100
    pkeys = ['drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (pc[0], pc[1], pc[0], pc[1] - 120, a2 + 30, a2 + 50)]
    cfg = base + ['f%d:layedit=1' % a0, 'f%d:window=%dx%d' % (a2, wh, ww), 'f%d:layedit=1' % (a2 + 20), 'f%d:window=%dx%d' % (a2 + 100, ww, wh),
                  'f%d:quit=1' % (a2 + 140)]
    # (the bar stays put unless an item drops under it: a first run without the taps on Done says where it is after the drags)
    cs = ctls(run(out, 'edit1b', ww, wh, ins, 'off', cfg[:-2] + ['f%d:quit=1' % (a2 + 70)], ' '.join(keys + pkeys)))
    bl = [c for c in cs if c['MODE'][0] == 1 and c['SAFE'][2] > c['SAFE'][3]]
    bp = [c for c in cs if c['MODE'][0] == 1 and c['SAFE'][2] < c['SAFE'][3]]
    n += 1
    if not bl or not bp:
        fails.append('edit: the editor not open after the drags (%d landscape, %d portrait lines)' % (len(bl), len(bp)))
        return n
    keys += ['tap:%.2f,%.2f@f%d' % (mid(bl[-1]['DONE']) + (a0 + 160,))]
    keys += pkeys + ['tap:%.2f,%.2f@f%d' % (mid(bp[-1]['DONE']) + (a2 + 70,))]
    res = run(out, 'edit1', ww, wh, ins, 'off', cfg, ' '.join(keys), keep_ini=True)
    cs = ctls(res)
    land = [c for c in cs if c['SAFE'][2] > c['SAFE'][3]]
    done = [c for c in land if c['MODE'][0] == 0 and c['MODE'][2] != 0]
    n += 1
    if not done:
        fails.append('edit: no landscape layout with places after Done (MODE %s)' % [c['MODE'] for c in land[-3:]])
        return n
    f = done[0]
    t1 = f['TOUCH']
    checks = [('touch screen sized by its corner dot (height %.1f, asked %.1f)' % (t1[3] - t1[1], h1), abs((t1[3] - t1[1]) - h1) <= 2),
              ('touch screen at %.1f,%.1f (asked %.1f,%.1f)' % (mid(t1) + tgt), near(mid(t1), tgt, 2)),
              ('D-pad at %.1f,%.1f (asked %.1f,%.1f)' % (tuple(f['dpad'][:2]) + dtg), near(f['dpad'][:2], dtg, 1)),
              ('A / B / X / Y at %.1f,%.1f (asked %.1f,%.1f)' % (mid(face(f)) + ftg), near(mid(face(f)), ftg, 1)),
              ('places %d (not screen, D-pad, face: 7)' % f['MODE'][2], int(f['MODE'][2]) == 7),
              ('touch screen in the safe area', in_safe(t1, f['SAFE'])),
              ('the face group over the touch screen (the test needs it)', meets(face(f), t1))]
    for what, ok in checks:
        n += 1
        if not ok:
            fails.append('edit: ' + what)
    exact43(t1, fails, 'edit')
    for m in togs(f):
        n += 1
        if meets(f[m], t1):
            fails.append('edit: %s under the moved touch screen' % m)
    # the probes: the D-pad's left arm at its new place; a point of a face button's circle on the touch screen is the stylus's, a point
    # of the same circle beside it the button's
    tc = mid(t1)
    on = off = None
    for nm in ('Y', 'X', 'B', 'A'):
        r = f[nm]
        c, rad = mid(r), (r[2] - r[0]) / 2
        dd = math.hypot(tc[0] - c[0], tc[1] - c[1]) or 1.0
        ux, uy = (tc[0] - c[0]) / dd, (tc[1] - c[1]) / dd
        pi, po = (c[0] + ux * 0.5 * rad, c[1] + uy * 0.5 * rad), (c[0] - ux * 0.5 * rad, c[1] - uy * 0.5 * rad)
        if t1[0] + 1 < pi[0] < t1[2] - 1 and t1[1] + 1 < pi[1] < t1[3] - 1 and not (t1[0] - 1 <= po[0] <= t1[2] + 1 and t1[1] - 1 <= po[1] <= t1[3] + 1):
            on, off = (nm, pi), (nm, po)
            break
    n += 1
    if on is None:
        fails.append('edit: no face button lies half over the moved touch screen (the test needs one): %s' % t1)
        return n
    keys2 = keys[:5] + ['tap:%.2f,%.2f@f%d' % (f['dpad'][0] - f['dpad'][2], f['dpad'][1], a1), 'tap:%.2f,%.2f@f%d' % (on[1] + (a1 + 20,)),
                        'tap:%.2f,%.2f@f%d' % (mid(t1) + (a1 + 40,)), 'tap:%.2f,%.2f@f%d' % (off[1] + (a1 + 60,))]
    res2 = run(out, 'edit1p', ww, wh, ins, 'off', base + ['f%d:layedit=1' % a0, 'f%d:quit=1' % (a1 + 90)], ' '.join(keys2))
    kl = [(int(t[1]), int(t[2])) for t in res2 if len(t) == 3 and t[0] == 'keys']
    tp = [(int(t[1]), int(t[4]), int(t[5])) for t in res2 if len(t) == 6 and t[0] == 'tp' and t[3] == '1']
    def got(v0, v1):
        return {m for v, m in kl if v0 <= v <= v1 and m}, [(x, y) for v, x, y in tp if v0 <= v <= v1]
    k, t = got(a1, a1 + 12)
    n += 1
    if k != {1 << BIT['LEFT']} or t:
        fails.append('edit: a tap on the moved D-pad\'s left arm gave keys %s, touch %s (not LEFT)' % (sorted(k), t))
    k, t = got(a1 + 20, a1 + 32)
    n += 1
    if k or not t:
        fails.append('edit: a tap on %s where it lies over the touch screen gave keys %s, touch %s (the touch screen wins)' % (on[0], sorted(k), t))
    k, t = got(a1 + 40, a1 + 52)
    n += 1
    if k or not t or not near(t[0], (128, 96), 2):
        fails.append('edit: a tap on the moved touch screen\'s centre gave keys %s, touch %s (not 128,96)' % (sorted(k), t))
    k, t = got(a1 + 60, a1 + 72)
    n += 1
    if k != {1 << BIT[off[0]]} or t:
        fails.append('edit: a tap on %s beside the touch screen gave keys %s, touch %s (not %s)' % (off[0], sorted(k), t, off[0]))
    # the turns: portrait has its own (stacked: the touch screen stays), landscape comes back as it was left
    por = [c for c in cs if c['SAFE'][2] < c['SAFE'][3] and c['MODE'][0] == 0]
    back = land[-1]
    n += 3
    if not por or por[-1]['eff'] != 0 or not near(mid(por[-1]['TOUCH']), pc, 0.5):
        fails.append('edit: portrait (stacked) touch screen %s, layout %s, not left at %s' % (por[-1]['TOUCH'] if por else None,
                                                                                         por[-1]['eff'] if por else None, pc))
    if not near(back['TOUCH'], t1, 0.01) or not near(back['dpad'], f['dpad'], 0.01) or not near(back['A'], f['A'], 0.01):
        fails.append('edit: after two turns landscape is %s / %s, was %s / %s' % (back['TOUCH'], back['dpad'], t1, f['dpad']))
    ini = open(os.path.join(out, 'edit1.ini')).read() if os.path.exists(os.path.join(out, 'edit1.ini')) else ''
    pl = [l for l in ini.split('\n') if l.startswith('TouchPlace')]
    if not any(l.startswith('TouchPlaceLandscapePip=') and 'screen:' in l and 'dpad:' in l and 'face:' in l for l in pl) or \
            any(l.startswith('TouchPlacePortrait') and 'screen:' in l for l in pl):
        fails.append('edit: the ini keeps %s' % pl)
    keep = '\n'.join(pl) + '\n'
    # a restart: the same places from the ini
    res = run(out, 'edit2', ww, wh, ins, 'off', base + ['f%d:quit=1' % (T0 + 30)], '', ini='FrameRate=60\n' + keep)
    c = ctls(res)[-1]
    n += 1
    if not near(c['TOUCH'], t1, 0.6) or not near(c['dpad'], f['dpad'], 0.6) or not near(c['A'], f['A'], 0.6):
        fails.append('edit: after a restart %s / %s, was %s / %s' % (c['TOUCH'], c['dpad'], t1, f['dpad']))
    # another phone (667 x 375, no insets) and the tiny one: the same shares, clamped into the safe area, the touch screen 4:3
    for (pn2, w2, h2, ins2) in (PHONES[1], PHONES[3]):
        res = run(out, 'edit3-' + pn2, w2, h2, ins2, 'off', base + ['f%d:quit=1' % (T0 + 30)], '', ini='FrameRate=60\n' + keep)
        c = ctls(res)[-1]
        sf = c['SAFE']
        n += 4
        for nm in ('TOUCH', 'A', 'B', 'X', 'Y', 'L', 'R', 'MENU', 'FF', 'LAYOUT'):
            if not in_safe(c[nm], sf):
                fails.append('edit: on %s %s %s is outside the safe area %s' % (pn2, nm, c[nm], sf))
        dx2, dy2, dc2 = c['dpad']
        if not in_safe([dx2 - 1.5 * dc2, dy2 - 1.5 * dc2, dx2 + 1.5 * dc2, dy2 + 1.5 * dc2], sf):
            fails.append('edit: on %s the D-pad %s is outside the safe area' % (pn2, c['dpad']))
        for m in togs(c):
            if meets(c[m], c['TOUCH']):
                fails.append('edit: on %s %s under the touch screen' % (pn2, m))
        exact43(c['TOUCH'], fails, 'edit ' + pn2)
    # places that do not fit: the corners (the touch screen at its largest) and a pile in the middle, on the big and the tiny phone: the
    # controls inside the safe area, the touch screen centred on the safe area's corner as placed (2026-12-03: partly off the display,
    # at least half of it on; on Android and with BWPORT_TOUCH_EDGE=0 in the safe area's corner), no control on another, the menu,
    # fast-forward and layout buttons off the touch screen
    odd = 'TouchPlaceLandscapePip=screen:10000,10000,10000 dpad:5000,5000 face:5000,5000 l:5000,5000 r:0,0 select:10000,0 start:10000,0 ' \
          'menu:5000,5000 ff:0,10000 layout:5000,5000\n'
    for (pn2, w2, h2, ins2) in (PHONES[2], PHONES[3]):
        c = ctls(run(out, 'edit5-' + pn2, w2, h2, ins2, 'off', base + ['f%d:quit=1' % (T0 + 30)], '', ini='FrameRate=60\n' + odd))[-1]
        sf = c['SAFE']
        dx2, dy2, dc2 = c['dpad']
        rs = {'DPAD': [dx2 - 1.5 * dc2, dy2 - 1.5 * dc2, dx2 + 1.5 * dc2, dy2 + 1.5 * dc2], 'FACE': face(c)}
        rs.update({m: c[m] for m in ('L', 'R', 'SELECT', 'START') + TOGS if m in c})
        n += 3
        bad = [m for m in rs if not in_safe(rs[m], sf)]
        n += 1
        if bad:
            fails.append('edit: on %s places that do not fit leave %s outside the safe area %s' % (pn2, bad, sf))
        t, w2, h2 = c['TOUCH'], (w2 if w2 > h2 else h2), (h2 if w2 > h2 else w2)
        # (part edge's edge_mode: the iPhone may lie past the display's edges but the island's, the tiny Android phone in its safe area)
        phone, on = edge_mode(ins2, None)
        bb, past = edge_bounds(phone, on, True, False, sf, w2, h2), edge_past(phone, on, True, False)
        cn = place_half(t, sf[2], sf[3], bb, past)
        if not near(t, cn, 2.0):   # (the 4:3 snap: up to 2 pixels a side)
            fails.append('edit: on %s the touch screen placed on the safe area\'s corner is at %s, not %s' % (pn2, t, ['%.1f' % v for v in cn]))
        ov = [(a, b) for i, a in enumerate(rs) for b in list(rs)[i + 1:] if meets(rs[a], rs[b])]
        ov += [(m, 'TOUCH') for m in TOGS if m in rs and meets(rs[m], c['TOUCH'])]
        if ov:
            fails.append('edit: on %s places in a pile leave %s on each other' % (pn2, ov))
        exact43(c['TOUCH'], fails, 'edit5 ' + pn2)
    # Cancel undoes a drag; Reset + Done gives the layout's own places (and the ini forgets them); a long press on the layout button
    # opens the editor without cycling the layout
    ly = mid(d0['LAYOUT'])
    keys = ['drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (f['dpad'][0], f['dpad'][1], f['dpad'][0] - 200, f['dpad'][1] - 80, a0 + 10, a0 + 30)]
    cs = [c for c in ctls(run(out, 'edit4b', ww, wh, ins, 'off', base + ['f%d:layedit=1' % a0, 'f%d:quit=1' % (a0 + 50)], ' '.join(keys),
                              ini='FrameRate=60\n' + keep)) if c['MODE'][0] == 1]
    n += 1
    if not cs:
        fails.append('edit: the editor did not open over the places kept')
        return n
    b0, b1 = cs[0], cs[-1]   # (the bar as it opens over the places; after the drag; after Reset it is as the layout's own: e)
    res = run(out, 'edit4', ww, wh, ins, 'off', base + ['f%d:layedit=1' % a0, 'f%d:layedit=1' % (a0 + 80), 'f%d:quit=1' % (a0 + 620)],
              ' '.join(keys + ['tap:%.2f,%.2f@f%d' % (mid(b1['CANCEL']) + (a0 + 50,)), 'tap:%.2f,%.2f@f%d' % (mid(b0['RESET']) + (a0 + 110,)),
                               'tap:%.2f,%.2f@f%d' % (mid(e['DONE']) + (a0 + 130,)), 'hold:%.2f,%.2f@f%d-f%d' % (ly[0], ly[1], a0 + 170, a0 + 530),
                               'tap:%.2f,%.2f@f%d' % (mid(e['CANCEL']) + (a0 + 570,))]),
              ini='FrameRate=60\n' + keep, keep_ini=True, env={'BWPORT_FRAMERATE': '120'})   # (the long press is 0.5 s of the clock: 360 frames at most 120 a second)
    cs = ctls(res)
    while cs and cs[0]['eff'] != 4:
        cs = cs[1:]
    modes = []
    for c in cs:
        if not modes or modes[-1] != c['MODE'][0]:
            modes.append(c['MODE'][0])
    after = [c for c in cs if c['MODE'][0] == 0]
    n += 4
    if modes != [0, 1, 0, 1, 0, 1, 0]:
        fails.append('edit: editor open/closed %s (not 0 1 0 1 0 1 0: Cancel, layedit, Done, a long press, Cancel)' % modes)
    lb = [t for t in res if t and t[0] == 'laybtn']
    if lb or any(c['eff'] != 4 for c in cs):
        fails.append('edit: the long press cycled the layout (%s, layouts %s)' % (lb, sorted({c['eff'] for c in cs})))
    if after and not near(after[0]['dpad'], f['dpad'], 0.6):
        fails.append('edit: Cancel left the D-pad at %s, not %s' % (after[0]['dpad'], f['dpad']))
    last = after[-1] if after else None
    if last is None or any(not near(last[k], d0[k], 0.01) for k in ('TOUCH', 'A', 'L', 'MENU', 'LAYOUT', 'dpad')) or last['MODE'][2] != 0:
        fails.append('edit: after Reset + Done the layout is not its own (%s vs %s)' % (last['TOUCH'] if last else None, d0['TOUCH']))
    ini = open(os.path.join(out, 'edit4.ini')).read() if os.path.exists(os.path.join(out, 'edit4.ini')) else ''
    n += 1
    if 'TouchPlaceLandscapePip' in ini or 'TouchPlacePortraitPip' in ini:
        fails.append('edit: after Reset the ini keeps %s' % [l for l in ini.split('\n') if l.startswith('TouchPlace')])
    return n


def part_hide(out, fails):
    """a controller connected (BWPORT_VPAD attach) with "hidetouch" on: the pad's controls are gone (cell 0, MODE hidden) and the
    screens take their room in every layout, both orientations (2026-12; BWPORT_TOUCH_HIDEGROW=0 = before: no larger); the menu,
    layout and fast-forward buttons stay, inside the safe area, off the touch screen and each other"""
    n, rows = 0, []
    sets = [(p, w) for p in (PHONES[2], PHONES[1], PHONES[3]) for w in ('off',)] + [(PHONES[2], '16:9')]
    items = [((pn, ww0, wh0, ins), wide, land) for (pn, ww0, wh0, ins), wide in sets for land in (True, False)] + [None]

    def one(it, fails):
        if it is None:   # (the player's places, at the same time: BWPORT_TOUCH_EDIT=0 ignores them)
            return hide_places(out, fails) if os.environ.get('BWPORT_TOUCH_EDIT', '1') not in ('', '0') else 0
        ((pn, ww0, wh0, ins), wide, land), n, rows = it, 0, rowsk[items.index(it)]
        ww, wh = (ww0, wh0) if land else (wh0, ww0)
        tag = '%s %s %s' % (pn, 'landscape' if land else 'portrait', wide)
        got = {}
        for vp in (False, True):
            res = run(out, 'hide-%s-%d-%d' % (pn, land, vp), ww, wh, ins, wide, steps(STEP_L), '', env={'BWPORT_VPAD': 'f30:attach'} if vp else {})
            got[vp] = {}
            for t in res:
                if t and t[0] == 'controls':
                    c = ctl(t)
                    tm, bm = mid(c['top']), mid(c['TOUCH'])   # (the swap: which screen comes first, reading across then down)
                    got[vp][(c['eff'], (round(tm[1]), tm[0]) < (round(bm[1]), bm[0]) if c['TOUCH'][2] > c['TOUCH'][0] else 0)] = c
        for key, c in got[True].items():
            b = got[False].get(key)
            if b is None:
                continue
            n += 1
            if c['MODE'][1] != 1 or c['dpad'][2] != 0:
                fails.append('hide %s layout %d: the controls not hidden (MODE %s, cell %.1f)' % (tag, key[0], c['MODE'], c['dpad'][2]))
                continue
            area = lambda r: max(r[2] - r[0], 0) * max(r[3] - r[1], 0)
            ab, ac = area(b['top']) + area(b['TOUCH']), area(c['top']) + area(c['TOUCH'])
            rows.append('%s\t%d\t%d\t%.0f\t%.0f\t%.0f\t%.0f\t%.2f' % (tag, key[0], key[1], b['top'][2] - b['top'][0], c['top'][2] - c['top'][0],
                                                           b['TOUCH'][2] - b['TOUCH'][0], c['TOUCH'][2] - c['TOUCH'][0], ac / ab if ab else 0))
            sf = c['SAFE']
            # (the room the controls had: upright the screens fill the width or leave at most the toggles' row under them; sideways
            # big top fills the height or keeps only 80-point zones)
            full_w = c['top'][2] - c['top'][0] >= ww - 1 - (ww - sf[2]) - sf[0] or c['top'][2] - c['top'][0] >= ww - 1
            low = max(c['top'][3], c['TOUCH'][3])
            if ac < ab - 1:
                fails.append('hide %s layout %d: the screens shrank (%.0f -> %.0f)' % (tag, key[0], ab, ac))
            if not land and not full_w and sf[3] - low > 62:
                fails.append('hide %s layout %d: %.0f points left under the screens (top %s)' % (tag, key[0], sf[3] - low, c['top']))
            if land and key[0] in (1, 2) and ac < ab * 1.05 and c['top'][3] - c['top'][1] < sf[3] - sf[1] - 1:
                fails.append('hide %s %s: the screens %.0f -> %.0f, not larger' % (tag, 'big top' if key[0] == 2 else 'side by side', ab, ac))
            tg = [c[m] for m in ('MENU', 'LAYOUT', 'FF', 'HIDE') if m in c]
            for i, r in enumerate(tg):
                if not in_safe(r, sf):
                    fails.append('hide %s layout %d: a toggle %s outside the safe area' % (tag, key[0], r))
                if c['TOUCH'][2] > c['TOUCH'][0] and meets(r, c['TOUCH']):
                    fails.append('hide %s layout %d: a toggle %s on the touch screen' % (tag, key[0], r))
                for r2 in tg[i + 1:]:
                    if meets(r, r2):
                        fails.append('hide %s layout %d: toggles %s and %s overlap' % (tag, key[0], r, r2))
            if c['TOUCH'][2] > c['TOUCH'][0]:
                exact43(c['TOUCH'], fails, 'hide %s layout %d' % (tag, key[0]))
        return n
    rowsk = [[] for _ in items]
    n += fan(items, one, fails)
    rows = [r for rs in rowsk for r in rs]
    with open(os.path.join(out, 'hide.tsv'), 'w') as f:   # (the screens' widths without and with the controller, and their area's ratio)
        f.write('phone\tlayout\tfirst\ttop_w\ttop_w_hidden\ttouch_w\ttouch_w_hidden\tarea_x\n' + '\n'.join(rows) + '\n')
    if not rows:
        fails.append('hide: no layout seen both with and without the controller')
    return n


def hide_places(out, fails):
    """2026-12: hidetouch with the player's places (a touch screen at its largest in the middle, the D-pad, the menu, layout and
    fast-forward buttons piled on it): the hid layout keeps the menu, layout and fast-forward buttons where it puts them without places
    (the places were made for the controls' layout) and off the touch screen; big top's grown top screen never lies over the touch
    screen (the touch screen's place is dropped there; picture in picture keeps it)"""
    n = 0
    pl = 'screen:5000,5000,10000 dpad:5000,5000 menu:5000,5000 ff:5000,5000 layout:5000,5000'
    cfg = ['f%d:layout=pip' % T0, 'f%d:layoutp=pip' % T0, 'f%d:layout=big' % (T0 + 20)] + (['f%d:layout=side' % (T0 + 40)] if SIDE else []) + \
        ['f%d:quit=1' % (T0 + 60)]
    # (landscape: upright has no layout with the touch screen's place since 2026-12-03, picture in picture and big top are stacked there)
    items = [(p, True) for p in (PHONES[2], PHONES[3])]

    def one(it, fails):
        ((pn, ww0, wh0, ins), land), n = it, 0
        ww, wh = (ww0, wh0) if land else (wh0, ww0)
        o = 'Landscape' if land else 'Portrait'
        got = {}
        for k, ini in (('own', ''), ('placed', 'TouchPlace%sPip=%s\nTouchPlace%sBig=%s\nTouchPlace%sSide=%s\n' % (o, pl, o, pl, o, pl))):
            got[k] = {c['eff']: c for c in ctls(run(out, 'hidep-%s-%d-%s' % (pn, land, k), ww, wh, ins, 'off', cfg, '',
                                                    env={'BWPORT_VPAD': 'f30:attach'}, ini='FrameRate=60\n' + ini))
                      if c['MODE'][1] == 1}
        for eff in (((1, 2, 4) if SIDE else (2, 4)) if land else (4,)):
            c, b = got['placed'].get(eff), got['own'].get(eff)
            head = 'hide %s %s with places layout %d' % (pn, o.lower(), eff)
            n += 1
            if c is None or b is None:
                fails.append('%s: no hid layout (%s)' % (head, sorted(got['placed'])))
                continue
            if c['MODE'][2] == 0:
                fails.append('%s: the places not read (MODE %s)' % (head, c['MODE']))
            room_checks(c, head, fails)
            if eff in (1, 2) and meets(c['top'], c['TOUCH']):
                fails.append('%s: the top screen %s over the touch screen %s' % (head, c['top'], c['TOUCH']))
            if eff in (1, 2) and not all(near(c[m], b[m], 0.5) for m in ('MENU', 'LAYOUT', 'FF')):
                fails.append('%s: the buttons moved from the hid layout\'s own %s to %s' % (head, [b[m] for m in ('MENU', 'LAYOUT', 'FF')],
                                                                                     [c[m] for m in ('MENU', 'LAYOUT', 'FF')]))
            if eff == 4 and near(c['TOUCH'], b['TOUCH'], 1):
                fails.append('%s: the touch screen\'s place not kept (%s)' % (head, c['TOUCH']))
        return n
    n += fan(items, one, fails)
    return n


def part_side(out, fails):
    """2026-12: side by side on the phones, landscape (part touch steps it with the other layouts: sizes, taps to DS pixels, the controls
    off the touch screen and each other, the layout button's loop; part hide its controller grow; part edge its touch screen partly off,
    snapped and flush). Here its editor on the 956 x 440 and the 568 x 320 phones: unswapped the touch screen is an item (its corner
    dot shrinks it, the far corner kept; a drag moves it) and the D-pad moves; Done saves TouchPlaceLandscapeSide and nothing else, a
    relaunch reads it, a tap on the moved touch screen gives the DS pixel under it; swapped keeps its own places (2026-12-03): the
    touch screen and the D-pad where the layout puts them swapped, and its editor moves the touch screen (a corner dot), Done saving
    TouchPlaceLandscapeSideSwapped alone, both read at a relaunch; upright there is no side by side (stacked). On all four phones, both
    swaps and Off, 16:9, 21:9 and Full (low): the D-pad and the diamond low, by the screens' lower corners (2026-12-03; they were at
    the window's middle, over the top screen's middle where the player is): B's foot on the zones' bottom (8 above the safe area's;
    above SELECT and START where those lie at the zones' bottoms), the D-pad level with the diamond, both off the touch screen and in
    the safe area. Broken variants: BWPORT_TOUCH_SIDE=0 (stacked sideways: fails here and in part touch), BWPORT_TOUCH_SIDE_MID=1
    (low), BWPORT_TOUCH_SIDE_ONEPLACE=1 (one place for both swaps: the swapped checks)"""
    n = 0

    def low(it, fails):
        (pn, ww, wh, ins), n = it, 0
        cfg, k = ['f%d:layout=side' % T0], 0
        for w in ('off', '16:9', '21:9', 'full'):
            for s in (0, 1):
                cfg += ['f%d:wide=%s' % (T0 + 10 * k, w), 'f%d:swap=%d' % (T0 + 10 * k, s)]
                k += 1
        cs = [c for c in ctls(run(out, 'sidelow-' + pn, ww, wh, ins, 'off', cfg + ['f%d:quit=1' % (T0 + 10 * k + 10)], ''))
              if c['eff'] == 1 and c['MODE'][0] == 0 and c['MODE'][1] == 0 and c['SAFE'][2] > c['SAFE'][3]]
        seen = {(c['wt'], c['TOUCH'][0] < c['top'][0]) for c in cs}
        n += 1
        if len({s for (_, s) in seen}) < 2 or len({w for (w, _) in seen}) < 2:   # (Full is 256 in side by side; small caps 21:9 at 16:9)
            fails.append('side low %s: both swaps and two top widths not all seen (%s)' % (pn, sorted(seen)))
        rows = []
        for c in cs:
            sf, (dx, dy, dc) = c['SAFE'], c['dpad']
            fx, fy = mid(face(c))
            foot, bot = c['B'][3], sf[3] - 8
            # (SELECT and START at the zones' bottoms, no row between the zones for them: the diamond's foot 8 above them)
            want = bot - 42 if any(abs(c[m][3] - bot) <= 0.5 for m in ('SELECT', 'START')) else bot
            sh = {m: s for m, s in shapes(c).items() if m in ('DPAD-', 'DPAD|', 'A', 'B', 'X', 'Y')}
            n += 3
            if abs(foot - want) > 0.5 or abs(dy - fy) > 0.5:
                fails.append('side low %s wt %d swap %d: B\'s foot at %.1f, not %.1f; the D-pad at y %.1f, the diamond at %.1f' % (
                    pn, c['wt'], c['TOUCH'][0] < c['top'][0], foot, want, dy, fy))
            if any(collide(s, ('r',) + tuple(c['TOUCH'])) for s in sh.values()):
                fails.append('side low %s wt %d: a pad on the touch screen %s' % (pn, c['wt'], c['TOUCH']))
            if not in_safe([dx - 1.5 * dc, dy - 1.5 * dc, dx + 1.5 * dc, dy + 1.5 * dc], sf) or not in_safe(face(c), sf):
                fails.append('side low %s wt %d: a pad outside the safe area %s' % (pn, c['wt'], sf))
            rows.append('%s\t%dx%d\t%d\t%d\t%s\t%s\t%.1f,%.1f,%.1f\t%s' % (pn, ww, wh, c['wt'], c['TOUCH'][0] < c['top'][0],
                        ','.join('%.0f' % v for v in c['top']), ','.join('%.0f' % v for v in c['TOUCH']), dx, dy, dc,
                        ','.join('%.0f' % v for v in face(c))))
        with _lock:
            SIDEPADS.extend(sorted(set(rows)))
        return n
    n += fan(PHONES, low, fails)

    def one(it, fails):
        (pn, ww, wh, ins), n = it, 0
        tag = 'side %s' % pn
        a0 = T0 + 30
        base = ['f%d:layout=side' % T0, 'f%d:swap=0' % T0]
        # the layout's own (and swapped, and upright), then the editor
        # (an ini's ScreenLayoutPortrait=horizontal: read as stacked)
        cs = ctls(run(out, 'side0-' + pn, ww, wh, ins, 'off', base + ['f%d:swap=1' % (T0 + 10), 'f%d:window=%dx%d' % (T0 + 20, wh, ww),
                                                                      'f%d:window=%dx%d' % (T0 + 30, ww, wh), 'f%d:swap=0' % (T0 + 40),
                                                                      'f%d:layedit=1' % (T0 + 50), 'f%d:quit=1' % (T0 + 70)], '',
                      ini='FrameRate=60\nScreenLayoutPortrait=horizontal\n'))
        own = [c for c in cs if c['MODE'][0] == 0 and c['eff'] == 1 and c['SAFE'][2] > c['SAFE'][3]]
        ed = [c for c in cs if c['MODE'][0] == 1 and c['eff'] == 1]
        up = [c for c in cs if c['SAFE'][2] < c['SAFE'][3]]
        n += 3
        if len(own) < 2 or not ed or 'HANDLE' not in ed[-1]:
            fails.append('%s: no side by side sideways, or its editor has no corner dot (%d layouts, %d editor lines, effs %s)' % (
                tag, len(own), len(ed), sorted({c['eff'] for c in cs})))
            return n
        if not up or any(c['eff'] != 0 for c in up):
            fails.append('%s: upright is not stacked (%s)' % (tag, sorted({c['eff'] for c in up})))
        sw0 = [c for c in own if c['TOUCH'][0] < c['top'][0]]   # (swapped: the touch screen on the left)
        if not sw0:
            fails.append('%s: no swapped layout (the touch screen left of the top screen)' % tag)
            return n
        tsw = sw0[-1]['TOUCH']
        e = ed[-1]
        t0, s = e['TOUCH'], e['SAFE']
        hx, hy, ox, oy = e['HANDLE']
        h1 = (t0[3] - t0[1]) - 30   # (the 568 x 320 phone's is 126 high: 96, TouchMinH, is the least)
        w1 = h1 * 4 / 3
        c1 = (ox - w1 / 2 if hx < ox else ox + w1 / 2, oy - h1 / 2 if hy < oy else oy + h1 / 2)
        tgt = (c1[0] - 40, c1[1] - 25)
        dx, dy, dc = e['dpad']
        dtg = (dx + 20, dy - 30)
        cfg = base + ['f%d:layedit=1' % a0]
        keys = ['drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (hx, hy, hx + (40 if hx < ox else -40), hy + (30 if hy < oy else -30), a0 + 20, a0 + 40),
                'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (c1[0], c1[1], tgt[0], tgt[1], a0 + 50, a0 + 80),
                'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (dx, dy, dtg[0], dtg[1], a0 + 90, a0 + 110)]
        cs = ctls(run(out, 'side1b-' + pn, ww, wh, ins, 'off', cfg + ['f%d:quit=1' % (a0 + 140)], ' '.join(keys)))
        bl = [c for c in cs if c['MODE'][0] == 1]
        n += 1
        if not bl:
            fails.append('%s: the editor not open after the drags' % tag)
            return n
        keys += ['tap:%.2f,%.2f@f%d' % (mid(bl[-1]['DONE']) + (a0 + 130,))]
        res = run(out, 'side1-' + pn, ww, wh, ins, 'off', cfg + ['f%d:quit=1' % (a0 + 170)], ' '.join(keys), keep_ini=True)
        done = [c for c in ctls(res) if c['MODE'][0] == 0 and c['MODE'][2] != 0 and c['eff'] == 1]
        ini = open(os.path.join(out, 'side1-%s.ini' % pn)).read() if os.path.exists(os.path.join(out, 'side1-%s.ini' % pn)) else ''
        pl = [l for l in ini.split('\n') if l.startswith('TouchPlace')]
        n += 1
        if not done or len(pl) != 1 or not pl[0].startswith('TouchPlaceLandscapeSide=') or 'screen:' not in pl[0] or 'dpad:' not in pl[0]:
            fails.append('%s: Done did not keep the places as TouchPlaceLandscapeSide alone (%d placed layouts; %s)' % (tag, len(done), pl))
            return n
        f = done[0]
        t1 = f['TOUCH']
        for what, ok in (('touch screen shrunk by its corner dot (height %.1f, asked %.1f)' % (t1[3] - t1[1], h1), abs((t1[3] - t1[1]) - h1) <= 2),
                         ('touch screen at %.1f,%.1f (asked %.1f,%.1f)' % (mid(t1) + tgt), near(mid(t1), tgt, 2)),
                         ('D-pad at %.1f,%.1f (asked %.1f,%.1f)' % (tuple(f['dpad'][:2]) + dtg), near(f['dpad'][:2], dtg, 1))):
            n += 1
            if not ok:
                fails.append('%s: %s' % (tag, what))
        exact43(t1, fails, tag)
        # a relaunch reads them; taps on the moved touch screen give the DS pixel under them; swapped keeps the layout's own place
        a1 = T0 + 30
        pts = [(fx, fy, round(t1[0] + fx * (t1[2] - t1[0]), 2), round(t1[1] + fy * (t1[3] - t1[1]), 2)) for (fx, fy) in PTS]
        keys = ['hold:%.2f,%.2f@f%d-f%d' % (x, y, a1 + 8 * i, a1 + 8 * i + 4) for i, (_, _, x, y) in enumerate(pts)]
        res = run(out, 'side2-' + pn, ww, wh, ins, 'off', base + ['f%d:swap=1' % (a1 + 60), 'f%d:quit=1' % (a1 + 80)], ' '.join(keys),
                  ini='FrameRate=60\n' + pl[0] + '\n')
        rc = [c for c in ctls(res) if c['eff'] == 1]
        n += 2
        if not rc or not near(rc[0]['TOUCH'], t1, 0.5) or not near(rc[0]['dpad'][:2], f['dpad'][:2], 0.5):
            fails.append('%s: after a relaunch the places are %s, not %s' % (tag, rc[0]['TOUCH'] if rc else None, t1))
        # (swapped has its own places, none here: the layout's own touch screen and D-pad, not the unswapped ones)
        if not rc or not near(rc[-1]['TOUCH'], tsw, 0.5) or not near(rc[-1]['dpad'][:2], sw0[-1]['dpad'][:2], 0.5):
            fails.append('%s: swapped, the touch screen %s and the D-pad %s are not the layout\'s own %s, %s' % (
                tag, rc[-1]['TOUCH'] if rc else None, rc[-1]['dpad'] if rc else None, tsw, sw0[-1]['dpad']))
        tp = [(int(t[1]), int(t[4]), int(t[5])) for t in res if len(t) == 6 and t[0] == 'tp' and t[3] == '1']
        sx, sy = 256.0 / (t1[2] - t1[0]), 192.0 / (t1[3] - t1[1])
        for i, (fx, fy, x, y) in enumerate(pts):
            n += 1
            got = [(gx, gy) for (v, gx, gy) in tp if a1 + 8 * i <= v <= a1 + 8 * i + 6]
            ex = (int((x - t1[0]) * sx), int((y - t1[1]) * sy))
            if not got or abs(got[0][0] - ex[0]) > 1 or abs(got[0][1] - ex[1]) > 1:
                fails.append('%s: a tap at (%.2f, %.2f) on the moved touch screen gave %s, not %s' % (tag, fx, fy, got[:1], ex))
        # swapped (2026-12-03): its own places. Its editor has the corner dot and a drag moves the touch screen; Done keeps
        # TouchPlaceLandscapeSideSwapped and leaves the unswapped line as it was; a relaunch reads both
        m = mid(tsw)
        tg3 = (m[0], m[1] - 30)
        cfg3 = ['f%d:layout=side' % T0, 'f%d:swap=1' % T0, 'f%d:layedit=1' % a0]
        keys3 = ['drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (m + tg3 + (a0 + 20, a0 + 40))]
        ini3 = 'FrameRate=60\n' + pl[0] + '\n'
        cs = ctls(run(out, 'side3b-' + pn, ww, wh, ins, 'off', cfg3 + ['f%d:quit=1' % (a0 + 70)], ' '.join(keys3), ini=ini3))
        ed = [c for c in cs if c['MODE'][0] == 1 and c['eff'] == 1]
        n += 1
        if not ed or 'HANDLE' not in ed[-1] or not near(mid(ed[-1]['TOUCH']), tg3, 2):
            fails.append('%s: swapped, the editor has no corner dot or did not move the touch screen to %s (%s)' % (
                tag, tg3, [c['TOUCH'] for c in ed[-2:]]))
            return n
        keys3 += ['tap:%.2f,%.2f@f%d' % (mid(ed[-1]['DONE']) + (a0 + 60,))]
        res = run(out, 'side3-' + pn, ww, wh, ins, 'off', cfg3 + ['f%d:quit=1' % (a0 + 90)], ' '.join(keys3), ini=ini3, keep_ini=True)
        d3 = [c for c in ctls(res) if c['MODE'][0] == 0 and c['MODE'][2] != 0 and c['eff'] == 1]
        ini = open(os.path.join(out, 'side3-%s.ini' % pn)).read() if os.path.exists(os.path.join(out, 'side3-%s.ini' % pn)) else ''
        p3 = sorted(l for l in ini.split('\n') if l.startswith('TouchPlace'))
        n += 1
        if not d3 or len(p3) != 2 or p3[0] != pl[0] or not p3[1].startswith('TouchPlaceLandscapeSideSwapped=screen:'):
            fails.append('%s: swapped, Done did not keep TouchPlaceLandscapeSideSwapped beside the unswapped line (%s)' % (tag, p3))
            return n
        t3 = d3[-1]['TOUCH']
        rc = [c for c in ctls(run(out, 'side4-' + pn, ww, wh, ins, 'off', base + ['f%d:swap=1' % (T0 + 30), 'f%d:quit=1' % (T0 + 50)], '',
                                  ini='FrameRate=60\n' + '\n'.join(p3) + '\n')) if c['eff'] == 1 and c['MODE'][0] == 0]
        n += 1
        if not rc or not near(rc[0]['TOUCH'], t1, 0.5) or not near(rc[-1]['TOUCH'], t3, 0.5):
            fails.append('%s: after a relaunch unswapped %s (want %s), swapped %s (want %s)' % (
                tag, rc[0]['TOUCH'] if rc else None, t1, rc[-1]['TOUCH'] if rc else None, t3))
        return n
    n += fan([PHONES[2], PHONES[3]], one, fails)
    return n


def part_corner(out, fails):
    """2026-12: picture in picture's hide button (sim_touch.cpp L.hide, CornerHideBottom; docs/widescreen.md). It is that layout's alone
    (part touch: off the other controls, the touch screen and the overlay's place, by the touch screen's lower left corner). A tap hides
    the touch screen (TOUCHLOG "bottom F 1"; none in the controls line and the view; taps on its place reach no DS pixel and no button;
    the top screen and every control stay put), a second tap shows it again (the same place, taps land), a third hides it and the state
    is saved (CornerHideBottom=on): a relaunch starts hidden, big top keeps its touch screen meanwhile, cfgscript cornerhide=0 shows it.
    The editor shows the hidden touch screen and moves the button (hide: in TouchPlaceLandscapePip, read at a relaunch). The desktop's
    corner (cfgscript cornerhide=, as F4) has no touch screen while hidden. A narrow window (380 x 370: the zones reach the touch
    screen, the diamond above it) does it all too, and a scan of landscape windows (scan: 320 to 520 wide in 10s, every height from 300
    under the width, then to 1400 x 900 in 50s; cfgscript window=) finds the button in the safe area, off the touch screen, the other
    controls as drawn and the buttons' hit areas at each (2026-12-03: the first fallback, above the touch screen, met B there). The
    desktop's hotkeys (keys, cfgscript key=: F4, F2, F3, F1 and Tab with Alt, Ctrl or the Cmd / Windows key) do nothing, F4 and F3
    alone act (2026-12-03: Alt+F4 on Windows toggled the corner and saved it on the way out; F11, the GUI key and Space take the same
    test in sim_main.cpp: F11 would make the run's window fullscreen). Broken variants: BWPORT_TOUCH_HIDEBTN=0 (no button), the build
    before 2026-12-03 (scan; keys: with cfgscript key= but without the modifiers' test)"""
    edit = os.environ.get('BWPORT_TOUCH_EDIT', '1') not in ('', '0')
    items = [(p, 'tap') for p in (PHONES[2], PHONES[3], PHONES[1], ('split', 457, 387, '0,0,0,0'), ('narrow', 380, 370, '0,0,0,0'))] + \
        [(PHONES[2], 'edit')] * edit + [(('desk', 0, 0, None), 'desk'), (('desk', 0, 0, None), 'keys'), (('scan', 400, 370, '0,0,0,0'), 'scan')]

    def one(it, fails):
        ((pn, ww, wh, ins), kind), n = it, 0
        tag = 'corner %s' % pn
        if kind == 'desk':
            cfg = ['f%d:layout=pip' % T0, 'f%d:cornerhide=1' % (T0 + 20), 'f%d:cornerhide=0' % (T0 + 40), 'f%d:quit=1' % (T0 + 60)]
            res = run(out, 'corner-desk', 0, 0, None, 'off', cfg, '', ini='FrameRate=60\n')
            rs = [(int(t[1]), [float(x) for x in t[17:21]]) for t in res if t and t[0] == 'layout' and len(t) >= 21]
            seq = [r[2] > r[0] for (l, r) in rs if l == 4]
            seq = [v for i, v in enumerate(seq) if i == 0 or v != seq[i - 1]]
            n += 1
            if seq[-3:] != [True, False, True]:
                fails.append('corner desktop: the touch screen shown / hidden / shown by cornerhide=1, 0: %s' % seq)
            return n
        if kind == 'keys':
            cfg, f = ['f%d:layout=pip' % T0], T0 + 10
            for k in ('F4', 'F2', 'F3', 'F1', 'Tab'):
                for m in ('alt+', 'ctrl+', 'gui+'):
                    cfg.append('f%d:key=%s%s' % (f, m, k))
                    f += 4
            cfg += ['f%d:key=F4' % (f + 6), 'f%d:key=F3' % (f + 16), 'f%d:quit=1' % (f + 36)]
            # (at 60: mac_run.sh's BWPORT_FRAMERATE=unlimited would take Tab's first press back to 60, the file's)
            res = run(out, 'corner-keys', 0, 0, None, 'off', cfg, '', env={'BWPORT_FRAMERATE': '60'}, ini='FrameRate=60\n', keep_ini=True)
            st = [(int(t[1]), int(t[3]), float(t[19]) > float(t[17])) for t in res if t and t[0] == 'layout' and len(t) >= 21]
            st = [v for i, v in enumerate(st) if i == 0 or v != st[i - 1]]
            st = st[next((i for i, v in enumerate(st) if v == (4, 0, True)), len(st)):]
            ini = open(os.path.join(out, 'corner-keys.ini')).read() if os.path.exists(os.path.join(out, 'corner-keys.ini')) else ''
            val = lambda key: (re.findall(r'^%s=(.*)$' % key, ini, re.M) or [''])[-1].strip().lower()
            n += 2
            if st != [(4, 0, True), (4, 0, False), (4, 1, False)]:
                fails.append('corner keys: (layout, swap, touch screen shown) went %s, not the corner shown, F4 hidden, F3 swapped '
                             '(Alt, Ctrl or Cmd with F4, F2 or F3 acted, or F4 / F3 alone did not)' % st)
            if val('FrameRate') != '60' or val('ShowInputPanel') not in ('true', 'on', 'yes', '1') or val('CornerHideBottom') != 'on':
                fails.append('corner keys: saved FrameRate=%s ShowInputPanel=%s CornerHideBottom=%s (Tab or F1 with a modifier acted)' % (
                    val('FrameRate'), val('ShowInputPanel'), val('CornerHideBottom')))
            return n
        if kind == 'scan':
            sizes = [(w, h) for w in range(320, 530, 10) for h in range(300, w, 10)] + \
                [(w, h) for w in range(550, 1401, 50) for h in range(300, min(w, 901), 50)]
            cfg = ['f%d:layout=pip' % T0] + ['f%d:window=%dx%d' % (T0 + 10 + 3 * i, w, h) for i, (w, h) in enumerate(sizes)]
            cs = [c for c in ctls(run(out, 'corner-scan', ww, wh, ins, 'off', cfg + ['f%d:quit=1' % (T0 + 20 + 3 * len(sizes))], ''))
                  if c['eff'] == 4 and c['MODE'][0] == 0 and c['SAFE'][2] > c['SAFE'][3]]
            seen, bad = set(), []
            for c in cs:
                w = tuple(int(round(v)) for v in c['SAFE'][2:])
                seen.add(w)
                h = c.get('HIDE', [0, 0, 0, 0])
                if h[2] <= h[0]:
                    bad.append('%dx%d no button' % w)
                    continue
                sh = shapes(c)
                hit = [m for m, s in sh.items() if m != 'HIDE' and collide(('r',) + tuple(h), s)]
                hit += ['margin ' + x for x in toggles_in_margins(c) if x.startswith('HIDE/')]
                if meets(h, c['TOUCH']):
                    hit.append('touch screen')
                if not in_safe(h, c['SAFE']):
                    hit.append('outside the safe area')
                if hit:
                    bad.append('%dx%d %s' % (w + (' '.join(hit),)))
            n += len(seen) + 1
            if len(seen) < 0.9 * len(sizes):
                fails.append('corner scan: %d of %d window sizes seen' % (len(seen), len(sizes)))
            if bad:
                fails.append('corner scan: the hide button meets something in %d sizes: %s' % (len(bad), '; '.join(bad[:6])))
            return n
        c0 = [c for c in ctls(run(out, 'corner0-' + pn, ww, wh, ins, 'off', ['f%d:layout=pip' % T0, 'f%d:quit=1' % (T0 + 20)], ''))
              if c['eff'] == 4]
        n += 1
        if not c0 or 'HIDE' not in c0[-1] or c0[-1]['HIDE'][2] <= c0[-1]['HIDE'][0]:
            fails.append('%s: no hide button in picture in picture' % tag)
            return n
        c = c0[-1]
        h, t = c['HIDE'], c['TOUCH']
        hm, tm = mid(h), mid(t)
        if kind == 'edit':
            a0 = T0 + 30
            cl = c['CLEAR']
            tgt = ((cl[0] + cl[2]) / 2, (cl[1] + cl[3]) / 2)
            cfg = ['f%d:layout=pip' % T0, 'f%d:layedit=1' % a0]
            keys = ['drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (hm + tgt + (a0 + 20, a0 + 40))]
            hini = 'FrameRate=60\nCornerHideBottom=on\n'
            cs = ctls(run(out, 'corner-e0', ww, wh, ins, 'off', cfg + ['f%d:quit=1' % (a0 + 70)], ' '.join(keys), ini=hini))
            ed = [x for x in cs if x['MODE'][0] == 1]
            n += 2
            if not ed or not near(ed[0]['TOUCH'], t, 0.5):
                fails.append('%s: the editor does not show the hidden touch screen at its place (%s, not %s)' % (tag, ed[0]['TOUCH'] if ed else None, t))
                return n
            if not near(mid(ed[-1]['HIDE']), tgt, 1):
                fails.append('%s: the editor did not move the hide button to %s (%s)' % (tag, tgt, ed[-1]['HIDE']))
            keys += ['tap:%.2f,%.2f@f%d' % (mid(ed[-1]['DONE']) + (a0 + 60,))]
            res = run(out, 'corner-e1', ww, wh, ins, 'off', cfg + ['f%d:quit=1' % (a0 + 90)], ' '.join(keys), ini=hini, keep_ini=True)
            ini = open(os.path.join(out, 'corner-e1.ini')).read() if os.path.exists(os.path.join(out, 'corner-e1.ini')) else ''
            pl = [l for l in ini.split('\n') if l.startswith('TouchPlaceLandscapePip=') and 'hide:' in l]
            n += 2
            if not pl or 'CornerHideBottom=on' not in ini:
                fails.append('%s: Done did not save the hide button\'s place, or forgot the hidden state (%s)' % (tag, [l for l in ini.split('\n') if 'Pip' in l or 'Corner' in l]))
                return n
            cs = [x for x in ctls(run(out, 'corner-e2', ww, wh, ins, 'off', ['f%d:quit=1' % (T0 + 20)], '', layout='pip',
                                      ini=hini + pl[0] + '\n')) if x['eff'] == 4]
            if not cs or not near(mid(cs[-1]['HIDE']), tgt, 1) or cs[-1]['TOUCH'][2] > cs[-1]['TOUCH'][0]:
                fails.append('%s: after a relaunch the hide button is at %s (asked %s), the touch screen %s (hidden)' % (
                    tag, cs[-1]['HIDE'] if cs else None, tgt, cs[-1]['TOUCH'] if cs else None))
            return n
        a0, a1, a2 = T0 + 30, T0 + 110, T0 + 150
        pts = [tm, (t[0] + 2, t[1] + 2), (t[2] - 2, t[3] - 2), (t[0] + 2, t[3] - 2), (t[2] - 2, t[1] + 2)]
        keys = ['tap:%.2f,%.2f@f%d' % (hm + (a0,))]
        keys += ['hold:%.2f,%.2f@f%d-f%d' % (x, y, a0 + 20 + 8 * i, a0 + 24 + 8 * i) for i, (x, y) in enumerate(pts)]
        keys += ['tap:%.2f,%.2f@f%d' % (hm + (a1,)), 'hold:%.2f,%.2f@f%d-f%d' % (tm + (a1 + 20, a1 + 24)), 'tap:%.2f,%.2f@f%d' % (hm + (a2,))]
        res = run(out, 'corner1-' + pn, ww, wh, ins, 'off', ['f%d:layout=pip' % T0, 'f%d:quit=1' % (a2 + 30)], ' '.join(keys), keep_ini=True)
        bt = [(int(x[1]), int(x[2])) for x in res if len(x) == 3 and x[0] == 'bottom']
        tp = [int(x[1]) for x in res if len(x) == 6 and x[0] == 'tp' and x[3] == '1']
        kl = [int(x[1]) for x in res if len(x) == 3 and x[0] == 'keys' and x[2] != '0']
        sh = shown(res) or []
        n += 5
        st = [v for (_, v) in bt]
        if st[-4:] != [0, 1, 0, 1] or not all(a0 <= f <= a0 + 6 for (f, v) in bt[-3:-2]):
            fails.append('%s: the button\'s taps at f%d, f%d, f%d gave bottom %s, not shown, hidden, shown, hidden' % (tag, a0, a1, a2, bt))
        hit = [f for f in tp + kl if a0 + 18 <= f < a1]
        if hit:
            fails.append('%s: taps on the hidden touch screen\'s place reached the DS (touch or buttons at f%s)' % (tag, hit[:4]))
        if not [f for f in tp if a1 + 20 <= f <= a1 + 26]:
            fails.append('%s: shown again, a tap on the touch screen gave no touch' % tag)
        # (each frame's last: its layout line comes before its controls line)
        hid = list({e[0]: e for e in sh if a0 < e[0] < a1 and e[3] is not None and e[1][0] == 4}.values())
        if not hid or any(e[2][2] > e[2][0] or e[3]['TOUCH'][2] > e[3]['TOUCH'][0] for e in hid):
            fails.append('%s: hidden, the touch screen is still in the view or the controls (%s)' % (tag, [(e[2], e[3]['TOUCH']) for e in hid[:2]]))
        same = lambda a, b: all(near(a[k], b[k], 0.01) for k in ('top', 'dpad', 'A', 'B', 'X', 'Y', 'L', 'R', 'START', 'SELECT') + TOGS if k in b)
        if not hid or not all(same(e[3], c) for e in hid):
            fails.append('%s: hidden, the top screen or a control moved' % tag)
        ini = open(os.path.join(out, 'corner1-%s.ini' % pn)).read() if os.path.exists(os.path.join(out, 'corner1-%s.ini' % pn)) else ''
        n += 1
        if 'CornerHideBottom=on' not in ini or 'ScreenLayout=pip' not in ini:
            fails.append('%s: the hidden state not saved (%s)' % (tag, [l for l in ini.split('\n') if 'Corner' in l or 'ScreenLayout' in l]))
            return n
        # a relaunch: hidden from the start; big top has its touch screen; cornerhide=0 shows the corner's again
        keys = ['hold:%.2f,%.2f@f%d-f%d' % (tm + (T0 + 10, T0 + 14))]
        res = run(out, 'corner2-' + pn, ww, wh, ins, 'off', ['f%d:layout=big' % (T0 + 30), 'f%d:layout=pip' % (T0 + 50),
                                                             'f%d:cornerhide=0' % (T0 + 70), 'f%d:quit=1' % (T0 + 90)], ' '.join(keys),
                  layout='pip', ini='FrameRate=60\nCornerHideBottom=on\n')
        sh = shown(res) or []
        tp = [int(x[1]) for x in res if len(x) == 6 and x[0] == 'tp' and x[3] == '1']
        n += 3
        first = list({e[0]: e for e in sh if e[0] < T0 + 30}.values())
        if [f for f in tp if T0 + 10 <= f <= T0 + 16] or not first or not all(e[1][0] == 4 and e[3] is not None and e[3]['TOUCH'][2] <= e[3]['TOUCH'][0]
                                                                               for e in first):
            fails.append('%s: after a relaunch the touch screen is not hidden' % tag)
        if not any(e[1][0] == 2 and e[3] is not None and e[3]['TOUCH'][2] > e[3]['TOUCH'][0] for e in sh):
            fails.append('%s: big top lost its touch screen while the corner\'s is hidden' % tag)
        last = [e for e in sh if e[1][0] == 4 and e[3] is not None and e[0] >= T0 + 70]
        if not last or not near(last[-1][3]['TOUCH'], t, 0.5):
            fails.append('%s: cornerhide=0 did not show the touch screen at its place (%s)' % (tag, last[-1][3]['TOUCH'] if last else None))
        return n
    return fan(items, one, fails)


ROOMW = [('tiny', 568, 320, ('0,0,48,0', '0,0,0,48')), ('split', 457, 387, '0,0,0,0'), ('fourthree', 800, 600, '0,0,0,0'),
         ('tablet', 1024, 768, '0,24,0,20'), ('promax16', 956, 440, None)]


def room_checks(c, head, fails, margins=False):
    """the menu, layout and fast-forward buttons inside the safe area, off the touch screen and each other (margins: and off the game
    buttons' hit areas), the touch screen 4:3"""
    sf, t = c['SAFE'], c['TOUCH']
    tg = togs(c)
    bad = [m for m in tg + ['TOUCH'] if not in_safe(c[m], sf)]
    bad += ['%s on the touch screen' % m for m in tg if meets(c[m], t)]
    bad += ['%s/%s' % (a, b) for i, a in enumerate(tg) for b in tg[i + 1:] if meets(c[a], c[b])]
    bad += ['no %s' % m for m in ('MENU', 'LAYOUT') if m not in tg]
    if margins:
        bad += toggles_in_margins(c)
    if bad:
        fails.append('%s: %s (touch %s)' % (head, bad, ['%.0f' % v for v in t]))
    exact43(t, fails, head)


def part_room(out, fails):
    """2026-12: the menu, layout and fast-forward buttons stay reachable whatever the player's places, in every window down to the
    smallest (the tiny phone, an Android split screen, near-4:3 windows, a tablet): a touch screen at its largest in the middle (it split
    the strip beside it: they lay under it, and it takes a tap first), and everything piled on it. They lie inside the safe area, off the
    touch screen and each other (the touch screen gives way: smaller). On the 956 x 440 phone, also off the buttons' hit areas, and a
    menu dropped in a 30-point gap between the touch screen and the D-pad (it went back and forth and ended under the touch screen) and a
    touch screen placed just right of the menu's middle (the menu moved onto SELECT) take their taps: the menu opens, the layout cycles"""
    n = 0
    big = 'screen:5000,5000,10000'
    pile = big + ' ' + ' '.join('%s:5000,5000' % m for m in ('dpad', 'face', 'l', 'r', 'select', 'start', 'menu', 'ff', 'layout'))
    # (landscape: upright has no layout with the touch screen's place since 2026-12-03, picture in picture and big top are stacked there)
    items = [(p, True) for p in ROOMW]

    def one(it, fails):
        ((pn, w0, h0, ins), land), n = it, 0
        ww, wh = (w0, h0) if land else (h0, w0)
        o = 'Landscape' if land else 'Portrait'
        for pl, pk in ((big, 'touch'), (pile, 'pile')):
            ini = 'FrameRate=60\nTouchPlace%sPip=%s\nTouchPlace%sBig=%s\n' % (o, pl, o, pl)
            cfg = ['f%d:layout=pip' % T0, 'f%d:layoutp=pip' % T0, 'f%d:layout=big' % (T0 + 20), 'f%d:quit=1' % (T0 + 40)]
            seen = set()
            for c in ctls(run(out, 'room-%s-%d-%s' % (pn, land, pk), ww, wh, ins, 'off', cfg, '', ini=ini)):
                if c['MODE'][2] == 0 or c['eff'] not in (2, 4):
                    continue
                seen.add(c['eff'])
                n += 1
                room_checks(c, 'room %s %s %s layout %d' % (pn, o.lower(), pk, c['eff']), fails, pn == 'promax16' and pk == 'touch')
            n += 1
            if seen != ({2, 4} if land else {4}):
                fails.append('room %s %s %s: layouts with places seen %s' % (pn, o.lower(), pk, sorted(seen)))
        return n
    n += fan(items, one, fails)
    pn, ww, wh, ins = PHONES[2]
    base = ['f%d:layout=pip' % T0, 'f%d:layoutp=pip' % T0]
    d0 = [c for c in ctls(run(out, 'room-d0', ww, wh, ins, 'off', base + ['f%d:quit=1' % (T0 + 20)], '')) if c['eff'] == 4]
    n += 1
    if not d0:
        fails.append('room: no picture in picture layout')
        return n
    s, m = d0[-1]['SAFE'], d0[-1]['MENU']
    sw, sh = s[2] - s[0], s[3] - s[1]
    # (the gap: the touch screen x 100-400 (225 high), the D-pad's left edge at 430, the menu between; the edge: the touch screen 200
    # high with its left edge 10 points left of the menu's middle, its top at the menu's)
    gx = mid(m)[0] - 10
    edge = 'screen:%d,%d,%d' % ((gx + 133.3 - s[0]) / sw * 10000, (m[1] + 100 - s[1]) / sh * 10000, 200 / sh * 10000)
    for name, pl in (('gap', 'screen:%d,4770,%d dpad:%d,5000 menu:%d,5000' % ((250 - s[0]) / sw * 10000, 225 / sh * 10000,
                                                                              (511 - s[0]) / sw * 10000, (415 - s[0]) / sw * 10000)),
                     ('edge', edge)):
        ini = 'FrameRate=60\nTouchPlaceLandscapePip=%s\n' % pl
        cs = [c for c in ctls(run(out, 'room-' + name, ww, wh, ins, 'off', base + ['f%d:quit=1' % (T0 + 20)], '', ini=ini)) if c['eff'] == 4]
        n += 2
        if not cs:
            fails.append('room %s: no layout' % name)
            continue
        c = cs[-1]
        room_checks(c, 'room ' + name, fails, True)
        mc, lc = mid(c['MENU']), mid(c['LAYOUT'])
        res = run(out, 'room-%s-taps' % name, ww, wh, ins, 'off', base + ['f%d:quit=1' % (T0 + 70)],
                  'tap:%.2f,%.2f@f%d tap:%.2f,%.2f@f%d' % (mc[0], mc[1], T0 + 20, lc[0], lc[1], T0 + 45), ini=ini)
        mn = [t for t in res if t and t[0] == 'menu' and int(t[1]) >= T0 + 15]
        lb = [t for t in res if t and t[0] == 'laybtn']
        if not mn or not lb:
            fails.append('room %s: a tap on the menu (%.0f,%.0f) opened %d menus, one on the layout button (%.0f,%.0f) cycled %d times' %
                         (name, mc[0], mc[1], len(mn), lc[0], lc[1], len(lb)))
    return n


ANDROIDW = [('android', 800, 360, '0,0,0,0'), ('android2', 915, 412, '0,0,0,0'), ('split', 457, 387, '0,0,0,0')]


def margin_probe(c, t, n):
    """a point of toggle t's rectangle deepest inside button n's hit area and in no other control's, or None"""
    a = hit_areas(c)
    x0, y0, x1, y1 = c[t]
    best, bd = None, 0.0
    for i in range(int((x1 - x0) * 2)):
        for j in range(int((y1 - y0) * 2)):
            x, y = x0 + 0.5 + i * 0.5, y0 + 0.5 + j * 0.5
            if x >= x1 - 0.5 or y >= y1 - 0.5 or not inside(a[n], x, y):
                continue
            if any(inside(a[m], x, y) for m in a if m not in (n, t)) or c['TOUCH'][0] <= x < c['TOUCH'][2] and c['TOUCH'][1] <= y < c['TOUCH'][3]:
                continue
            h = a[n]
            d = min(x - h[1], h[3] - x, y - h[2], h[4] - y) if h[0] == 'r' else h[3] - math.hypot(x - h[1], y - h[2])
            if d > bd:
                best, bd = (x, y), d
    return best


def default_margins(out, fails):
    """the layouts as they come (nothing placed) in Android's windows (20:9 phones of 800 x 360 and 915 x 412 points, a 457 x 387 split
    screen) and near-4:3 ones (the four phones: part_touch): where a game button's hit area reaches onto the menu, layout or
    fast-forward button (the split screen: R's onto fast-forward, L's onto the layout button, START's onto the menu), a tap there
    still goes to the game's button, as before 2026-12 (HitTest asks those buttons first only with the player's places)"""
    wins = [w + (WIDES,) for w in ANDROIDW] + [w + (('off',),) for w in ROOMW if w[0] in ('fourthree', 'tablet')]
    items = [(pn, ww, wh, ins, wide) for (pn, w0, h0, ins, wides) in wins for (ww, wh) in ((w0, h0), (h0, w0)) for wide in wides]

    def one(it, fails):
        (pn, ww, wh, ins, wide), n = it, 0
        lay = layouts(run(out, 'defm', ww, wh, ins, wide, steps(STEP_L), ''))
        keys, probes = [], []
        for k, (l, s) in enumerate(CONF):
            r, c = lay.get((LAYNUM[l], s), (None, None))
            n += 1
            if c is None:
                fails.append('margins %s %dx%d %s %s swap %d: no controls line' % (pn, ww, wh, wide, l, s))
                continue
            for tn in toggles_in_margins(c):
                t, b = tn.split('/')
                p = margin_probe(c, t, b)
                if p:
                    probes.append([k, len([q for q in probes if q[0] == k]), t, b, p, '%s %dx%d %s %s swap %d' % (pn, ww, wh, wide, l, s)])
        if not probes:
            return n
        step = max([STEP_L] + [12 + GAP * (q[1] + 1) + 12 for q in probes])   # (as long as the taps need: was 360 frames)
        for q in probes:
            q[1] = T0 + step * q[0] + 12 + GAP * q[1]
            keys.append('hold:%.2f,%.2f@f%d-f%d' % (q[4][0], q[4][1], q[1], q[1] + 4))
        res = run(out, 'defm-taps', ww, wh, ins, wide, steps(step), ' '.join(keys))
        kl = [(int(t[1]), int(t[2])) for t in res if len(t) == 3 and t[0] == 'keys']
        tg = [int(t[1]) for t in res if t and t[0] in ('menu', 'ff', 'laybtn') and len(t) > 1]
        for (k, fr, t, b, p, head) in probes:
            n += 1
            masks = [m for (v, m) in kl if fr <= v <= fr + 6 and m]
            took = [v for v in tg if fr <= v <= fr + 6]
            if masks != [1 << BIT[b]] or took:
                fails.append('margins %s: a tap on %s in %s\'s hit area (%.1f, %.1f): pad bits %s, %s' %
                             (head, t, b, p[0], p[1], ['%03x' % m for m in masks], 'taken by %s' % t if took else 'no toggle'))
        return n
    return fan(items, one, fails)


def part_drag(out, fails):
    """2026-12: a drag in the layout editor that ends other than by its own lift leaves the editor working (it swallowed every touch,
    Done and Cancel with it): the app's trip to the background (cfgscript appbg: SDL's app events, as iOS and Android send them), the
    settings asked for (menu=1) and a turn, each in the middle of a drag; after each the next drag moves its item, and Done on the bar
    (placed again in the turned window) closes the editor and keeps the places. While the editor is up the game gets no key (a keyboard
    press, BWPORT_VPAD key0) and does after it; the layout button cycles only for a tap that lifts on it (slid off: nothing)"""
    pn, ww, wh, ins = PHONES[2]
    n = 1
    base = ['f%d:layout=pip' % T0, 'f%d:layoutp=pip' % T0]
    a0 = T0 + 30
    cs = ctls(run(out, 'drag0', ww, wh, ins, 'off', base + ['f%d:layedit=1' % a0, 'f%d:quit=1' % (a0 + 20)], ''))
    d0 = [c for c in cs if c['MODE'][0] == 0 and c['eff'] == 4]
    ed = [c for c in cs if c['MODE'][0] == 1]
    if not d0 or not ed:
        fails.append('drag: the editor did not open')
        return n
    e = ed[-1]
    dx, dy, dc = e['dpad']
    fc, tc, ly = mid(face(e)), mid(e['TOUCH']), mid(d0[-1]['LAYOUT'])
    keys = ['drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (ly[0], ly[1], ly[0], ly[1] + 150, T0 + 6, T0 + 16),
            'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (dx, dy, dx - 120, dy - 60, a0 + 10, a0 + 50),
            'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (fc[0], fc[1], fc[0] - 150, fc[1] + 20, a0 + 70, a0 + 110),
            'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (tc[0], tc[1], tc[0] - 100, tc[1] - 40, a0 + 130, a0 + 170)]
    cfg = base + ['f%d:layedit=1' % a0, 'f%d:appbg=1' % (a0 + 30), 'f%d:menu=1' % (a0 + 90), 'f%d:window=%dx%d' % (a0 + 150, wh, ww)]
    vp = {'BWPORT_VPAD': 'f%d:key0 f%d:key16 f%d:key0 f%d:key16' % (a0 + 40, a0 + 50, a0 + 250, a0 + 260)}
    cs = ctls(run(out, 'drag1b', ww, wh, ins, 'off', cfg + ['f%d:quit=1' % (a0 + 200)], ' '.join(keys), env=vp))
    el = [c for c in cs if c['MODE'][0] == 1 and c['SAFE'][2] > c['SAFE'][3]]
    ep = [c for c in cs if c['MODE'][0] == 1 and c['SAFE'][2] < c['SAFE'][3]]
    n += 4
    if not el or not ep:
        fails.append('drag: the editor closed by itself (%d landscape, %d portrait lines)' % (len(el), len(ep)))
        return n
    last = el[-1]
    if cs[-1]['MODE'][0] != 1:
        fails.append('drag: the editor closed by itself (MODE %s at the end)' % cs[-1]['MODE'])
    if near(last['dpad'], e['dpad'], 1):
        fails.append('drag: the D-pad did not move (%s)' % last['dpad'])
    if near(face(last), face(e), 1):
        fails.append('drag: after a trip to the background the next drag did not move A / B / X / Y (%s)' % face(last))
    if near(last['TOUCH'], e['TOUCH'], 1):
        fails.append('drag: after the settings the next drag did not move the touch screen (%s)' % last['TOUCH'])
    p = ep[-1]
    if not all(in_safe(p[b], p['SAFE']) for b in ('DONE', 'RESET', 'CANCEL')):
        fails.append('drag: after a turn in a drag the bar is outside the safe area (%s, safe %s)' % (p['DONE'], p['SAFE']))
    res = run(out, 'drag1', ww, wh, ins, 'off', cfg + ['f%d:quit=1' % (a0 + 290)],
              ' '.join(keys + ['tap:%.2f,%.2f@f%d' % (mid(p['DONE']) + (a0 + 190,))]), env=vp, keep_ini=True)
    cs = ctls(res)
    n += 4
    if not cs or cs[-1]['MODE'][0] != 0 or cs[-1]['SAFE'][2] > cs[-1]['SAFE'][3]:   # (drag1b: still open at the end)
        fails.append('drag: Done after the interrupted drags did not close the editor (MODE %s)' % [c['MODE'] for c in cs[-3:]])
    ini = open(os.path.join(out, 'drag1.ini')).read() if os.path.exists(os.path.join(out, 'drag1.ini')) else ''
    if not any(l.startswith('TouchPlaceLandscapePip=') and 'dpad:' in l and 'face:' in l and 'screen:' in l for l in ini.split('\n')):
        fails.append('drag: the ini keeps %s' % [l for l in ini.split('\n') if l.startswith('TouchPlace')])
    pads = [(int(t[1]), int(t[2])) for t in res if len(t) == 3 and t[0] == 'pad']
    if any(not v & 1 for f, v in pads if a0 + 30 <= f <= a0 + 180):
        fails.append('drag: a key pressed while the editor was up reached the game (%s)' % [(f, '%x' % v) for f, v in pads if f <= a0 + 200])
    if not any(not v & 1 for f, v in pads if f >= a0 + 230):
        fails.append('drag: the key pressed after Done did not reach the game (%s)' % [(f, '%x' % v) for f, v in pads[-4:]])
    lb = [t for t in res if t and t[0] == 'laybtn']
    if lb:
        fails.append('drag: a finger slid off the layout button cycled the layout (%s)' % lb)
    return n


def part_give(out, fails):
    """2026-12 (the layout editor's second review): the menu, layout and fast-forward buttons stay put while a game control is dragged
    over them (they hopped out of its way at each move and went back at the drop); the dropped control gives way at its drop (A / B / X
    / Y dropped on the menu); a drag cut by a turn, alone or with a trip to the background, is dropped in the orientation it was dragged
    in and gives way there (the D-pad left on the placed A / B / X / Y: back in landscape, they moved off it instead); a long press that
    slid off the layout button opens nothing (it opened the editor 0.5 s after the touch, wherever the finger was)"""
    pn, ww, wh, ins = PHONES[2]
    n = 1
    base = ['f%d:layout=pip' % T0, 'f%d:layoutp=pip' % T0]
    a0 = T0 + 30
    cs = ctls(run(out, 'give0', ww, wh, ins, 'off', base + ['f%d:layedit=1' % a0, 'f%d:quit=1' % (a0 + 20)], ''))
    d0 = [c for c in cs if c['MODE'][0] == 0 and c['eff'] == 4]
    ed = [c for c in cs if c['MODE'][0] == 1]
    if not d0 or not ed:
        fails.append('give: the editor did not open')
        return n
    e = ed[-1]
    fc, mc = mid(face(e)), mid(e['MENU'])
    # the hover: A / B / X / Y dragged onto the menu and dropped there
    cs = ctls(run(out, 'give-hover', ww, wh, ins, 'off', base + ['f%d:layedit=1' % a0, 'f%d:quit=1' % (a0 + 110)],
                  'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (fc[0], fc[1], mc[0], mc[1], a0 + 10, a0 + 70)))
    ed = [c for c in cs if c['MODE'][0] == 1]
    n += 3
    moved = sorted({t for c in ed for t in togs(e) if not near(c[t], e[t], 0.5)})
    if moved:
        fails.append('give: %s moved while A / B / X / Y were dragged over the menu (%s)' % (moved, [c['MENU'] for c in ed[:3]]))
    if not ed or near(face(ed[-1]), face(e), 1):
        fails.append('give: A / B / X / Y did not move (%s)' % (face(ed[-1]) if ed else None))
    elif toggles_in_margins(ed[-1]):
        fails.append('give: A / B / X / Y dropped on the menu did not give way (%s)' % toggles_in_margins(ed[-1]))
    # a drag cut by a turn: A / B / X / Y placed (moved left), then the D-pad dragged onto them; the turn (and with it a trip to the
    # background) comes 2 frames before the lift; then back to landscape
    dx, dy, dc = e['dpad']
    f1 = [fc[0] - 40, fc[1]]
    for name, extra in (('turn', []), ('turnbg', ['f%d:appbg=1' % (a0 + 108)])):
        cfg = base + ['f%d:layedit=1' % a0, 'f%d:window=%dx%d' % (a0 + 108, wh, ww), 'f%d:window=%dx%d' % (a0 + 140, ww, wh),
                      'f%d:quit=1' % (a0 + 170)] + extra
        keys = ['drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (fc[0], fc[1], f1[0], f1[1], a0 + 10, a0 + 30),
                'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (dx, dy, f1[0], f1[1], a0 + 50, a0 + 110)]
        cs = ctls(run(out, 'give-' + name, ww, wh, ins, 'off', cfg, ' '.join(keys)))
        land = [c for c in cs if c['MODE'][0] == 1 and c['SAFE'][2] > c['SAFE'][3]]
        before = [c for c in land if near(c['dpad'], e['dpad'], 0.5) and not near(face(c), face(e), 1)]
        n += 3
        if not before or not any(c['SAFE'][2] < c['SAFE'][3] for c in cs):
            fails.append('give %s: A / B / X / Y placed %d times, %d portrait lines' % (name, len(before), sum(c['SAFE'][2] < c['SAFE'][3] for c in cs)))
            continue
        last = land[-1]
        a = hit_areas(last, True)   # (as drawn: the pile keeps them 8 points apart)
        if near(last['dpad'], e['dpad'], 1):
            fails.append('give %s: the D-pad did not move (%s)' % (name, last['dpad']))
        if not near(face(last), face(before[-1]), 0.5):
            fails.append('give %s: A / B / X / Y gave way to the D-pad cut by the turn (%s, were %s)' % (name, face(last), face(before[-1])))
        if any(collide(a['DPAD'], a[b]) for b in ROUND):
            fails.append('give %s: the D-pad cut by the turn lies on A / B / X / Y (%s)' % (name, last['dpad']))
    # the long press slid off: from 2 points inside the layout button's edge, 300 points toward the middle over 400 frames (at most 120
    # a second: off the button and its 6-point margin within 11 frames, held off it for 3 s)
    lb = d0[-1]['LAYOUT']
    sx = lb[0] + 2 if mid(lb)[0] > ww / 2 else lb[2] - 2
    ex = sx - 300 if sx > ww / 2 else sx + 300
    res = run(out, 'give-long', ww, wh, ins, 'off', base + ['f%d:quit=1' % (T0 + 450)],
              'drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (sx, mid(lb)[1], ex, mid(lb)[1], T0 + 20, T0 + 420), env={'BWPORT_FRAMERATE': '120'})
    n += 1
    opened = [c for c in ctls(res) if c['MODE'][0] == 1]
    cyc = [t for t in res if t and t[0] == 'laybtn']
    if opened or cyc:
        fails.append('give: a long press slid off the layout button opened the editor (%d lines) or cycled the layout (%s)' % (len(opened), cyc))
    return n


EDGES = [('right', 1, 0.5), ('bottom', 0.5, 1), ('left', 0, 0.5), ('top', 0.5, 0), ('bottom left', 0, 1), ('top left', 0, 0),
         ('top right', 1, 0), ('bottom right', 1, 1)]   # (the bottom right last: its corner dot is dragged next)
GAME = ('A', 'B', 'X', 'Y', 'L', 'R', 'SELECT', 'START')
SNAP = 10.0   # (sim_touch.cpp SnapPts: an edge of the dragged touch screen this near its bounds' edge, inside or past, goes flush)


def edge_mode(ins, env):
    """(an iPhone, past the safe area): the test window is an iPhone when it has no BWPORT_TOUCH_INSETS; the touch screen goes past the
    safe area there (the side its top is on known), elsewhere (an Android phone, the desktop) only with the run's BWPORT_TOUCH_EDGE=1,
    nowhere with its BWPORT_TOUCH_EDGE=0 (the test's own BWPORT_TOUCH_EDGE=0, the A/B, is not expected: it fails)"""
    e = (env or {}).get('BWPORT_TOUCH_EDGE', '')
    return ins is None, e != '0' and (ins is None or e != '')


def edge_bounds(phone, on, land, left, sf, ww, wh):
    """where the player's touch screen may lie (sim_touch.cpp ScreenBounds): the display, but for the safe area's inset on the side the
    iPhone's top is on (the island: landscape the left, turned over (orient=landscapeleft) the right; upright the top); the safe area
    where it may not go past it"""
    if not on:
        return list(sf)
    side = (('right' if left else 'left') if land else 'top') if phone else None
    return [sf[0] if side == 'left' else 0, sf[1] if side == 'top' else 0, sf[2] if side == 'right' else ww, wh]


def edge_past(phone, on, land, left):
    """the sides the player's touch screen may lie past by up to half its size (sim_touch.cpp PastSides; bit 0 left, 1 top, 2 right,
    3 bottom): where it may go past the safe area all but the island's (an iPhone: landscape the left, turned over the right; upright
    the top), else none"""
    if not on:
        return 0
    return 15 & ~((((4 if left else 1) if land else 2) if phone else 0))


def edge_limits(r, b, past):
    """where r may lie (sim_layout.c SimLayout_PlaceHalf): in b, past the sides in past by up to half its width / height"""
    w, h = r[2] - r[0], r[3] - r[1]
    return [b[0] - (w / 2 if past & 1 else 0), b[1] - (h / 2 if past & 2 else 0), b[2] + (w / 2 if past & 4 else 0), b[3] + (h / 2 if past & 8 else 0)]


def place_half(r, cx, cy, b, past):
    """sim_layout.c SimLayout_PlaceHalf: r's size centred at (cx, cy), moved the least into its limits (edge_limits)"""
    w, h = r[2] - r[0], r[3] - r[1]
    lim = edge_limits(r, b, past)
    x0, y0 = min(max(cx - w / 2, lim[0]), lim[2] - w), min(max(cy - h / 2, lim[1]), lim[3] - h)
    return [x0, y0, x0 + w, y0 + h]


def snap_edges(r, b, d=SNAP, held=0, hold=0):
    """sim_layout.c SimLayout_SnapEdges: an edge within d of b's (inside or past it) onto it, the nearer where both are; one in held
    (snapped already) within hold (2026-12-04): (rect, mask)"""
    l, t, rt, bt = abs(r[0] - b[0]), abs(r[1] - b[1]), abs(r[2] - b[2]), abs(r[3] - b[3])
    g = max(hold, d)
    ql, qt, qr, qb = (v <= (g if held & k else d) for v, k in ((l, 1), (t, 2), (rt, 4), (bt, 8)))
    mx = 1 if ql and (not qr or l <= rt) else 4 if qr else 0
    my = 2 if qt and (not qb or t <= bt) else 8 if qb else 0
    dx = b[0] - r[0] if mx == 1 else b[2] - r[2] if mx == 4 else 0
    dy = b[1] - r[1] if my == 2 else b[3] - r[3] if my == 8 else 0
    return [r[0] + dx, r[1] + dy, r[2] + dx, r[3] + dy], mx | my


def edge_lines(cs, head, ww, wh, fails, b, past, px=None):
    """every layout line of the edge part: the touch screen 4n x 3n in its limits (b, the display but the island's side or the safe
    area, and past the sides in past by up to half its size: at least half its width and half its height on the display), the controls
    inside the safe area, the menu, layout and fast-forward buttons off the touch screen. px: the snap grid (BWPORT_TOUCH_PIXELS): the
    screen's edges on its whole pixels"""
    n = 0
    for c in cs:
        t, sf = c['TOUCH'], c['SAFE']
        if t[2] <= t[0]:
            continue
        n += 1
        dx, dy, dc = c['dpad']
        rs = {m: c[m] for m in GAME + TOGS if m in c and c[m][2] > c[m][0]}
        if dc > 0:
            rs['DPAD'] = [dx - 1.5 * dc, dy - 1.5 * dc, dx + 1.5 * dc, dy + 1.5 * dc]
        bad = [m for m, r in rs.items() if not in_safe(r, sf)]
        bad += ['%s on the touch screen' % m for m in TOGS if m in rs and meets(rs[m], t)]
        if not in_safe(t, edge_limits(t, b, past)):
            bad.append('the touch screen outside its limits (bounds %s, past %d)' % (b, past))
        vw, vh = min(t[2], ww) - max(t[0], 0), min(t[3], wh) - max(t[1], 0)
        if vw < (t[2] - t[0]) / 2 - 0.02 or vh < (t[3] - t[1]) / 2 - 0.02:
            bad.append('less than half of the touch screen on the display (%.1f x %.1f visible)' % (vw, vh))
        if bad:
            fails.append('%s: %s (touch %s, safe %s, MODE %s)' % (head, bad, t, sf, c['MODE']))
        if px is None:
            exact43(t, fails, head)
        else:
            px_checks(head, c['top'], t, px, fails)
    return n


def ds_at(t, x, y):
    """the DS pixel a finger at (x, y) gives on the touch screen t (sim_layout.c SimLayout_TouchClamp, sim_main.cpp's finger: the rectangle as drawn, whatever
    part of it is off the display; a finger at the window's right or bottom edge exactly is taken a float step inside)"""
    return (min(255, max(0, int((min(x, t[2] - 1e-4) - t[0]) * 256 / (t[2] - t[0])))),
            min(191, max(0, int((min(y, t[3] - 1e-4) - t[1]) * 192 / (t[3] - t[1])))))


def part_edge(out, fails):
    """2026-12-03 (sim_touch.cpp PastSides, SnapPts): the touch screen the player drags in the editor may lie partly off the display,
    at least half its width and half its height on it, but never past the island's side (there the safe area's inset is its edge), and
    on Android (the tiny phone, BWPORT_TOUCH_EDGE unset) never past the safe area; dragged within 10 points of its bounds' edge (inside
    or past it) it snaps flush with it, with both in a corner (no stop off the rounded corners any more), and asks a haptic tick
    (TOUCHLOG "snap V MASK TICK"; Haptics=off: no tick). Landscape picture in picture and big top on the iPhones and the tiny phone with
    Android's switch on, the iPhones turned over (BWPORT_TOUCH_ORIENT=landscapeleft: the island on the right) and a 2.88 snap grid: the
    editor opens (cfgscript layedit=1), and for each edge and corner of the display in turn a finger drags the touch screen past it
    (ending 0.5 points from the display's edge, grabbing it by the point farthest from it: it stops half on), then to 6 points from its
    bounds' edge (inside, or past it on every other one): it snaps flush there; Done (layedit=0) after each. Then the touch screen
    lies where the editor's model puts it, a finger 0.3 points inside the display's edges over its visible part (and at the window's
    right or bottom edge exactly) gives the DS pixel under it (the rectangle as drawn, also where part of it is off the display). At
    the bottom right corner its corner dot then grows it (its corner kept), and the D-pad is dragged to the display's lower left
    corner (it stays in the safe area). The iPhones in landscape picture in picture then turn over (cfgscript orient=) and back: the
    touch screen moves out of the island's new side's inset, and back. Every layout line (edge_lines). And places read from the ini
    (edge_loads). Broken variants: the module docstring's (BWPORT_TOUCH_PAST=0: wholly on the display, off the rounded corners, no
    snapping, as before). A small touch screen whose part on the display would lie all under the game's controls (half past a
    corner under the D-pad or L) goes a quarter, an eighth of its size past or to the edge instead: the next drag needs a point
    to take it by"""
    only = os.environ.get('BWPORT_TEST_PHONES', '')
    ph = [p for p in PHONES if not only or p[0] in only.split(',')]
    # (the tiny Android phone: every edge with Android's switch on, the display then the bounds; the default (in the safe area) at the
    # bottom right corner alone: under its controls the touch screen has no free point to drag it by)
    # (2026-12: side by side's touch screen too, partly off and snapped as big top's)
    items = [(p, lay, False, {'BWPORT_TOUCH_EDGE': '1'} if p[0] == 'tiny' else None, EDGES, '') for p in ph
             for lay in ('pip', 'big') + (('side',) if SIDE else ())]
    items += [(p, 'pip', True, {'BWPORT_TOUCH_ORIENT': 'landscapeleft'}, EDGES, '') for p in ph if p[3] is None]
    items += [(p, 'pip', False, {'BWPORT_TOUCH_EDGE': '1', 'BWPORT_TOUCH_PIXELS': '2.88'}, EDGES, '') for p in ph if p[0] == 'tiny']
    items += [(p, 'pip', False, None, EDGES[-1:], '') for p in ph if p[0] == 'tiny']
    items += [(p, 'pip', False, None, EDGES[-1:], 'Haptics=off\n') for p in ph if p[0] == 'promax16']
    C = 80

    def one(it, fails):
        (pn, ww, wh, ins), lay, left, env, edges, hini = it
        px = float(env['BWPORT_TOUCH_PIXELS']) if env and 'BWPORT_TOUCH_PIXELS' in env else None
        tag = 'edge %s %s%s%s%s%s' % (pn, lay, ' turned' if left else '', ' grid %g' % px if px else '',
                                      ' switch' if env and env.get('BWPORT_TOUCH_EDGE') == '1' else '', ' haptics off' if hini else '')
        phone, on = edge_mode(ins, env)
        base = ['f%d:layout=%s' % (T0, lay)]
        a0 = T0 + 30
        ini = 'FrameRate=60\n' + hini
        cs = ctls(run(out, 'edge0', ww, wh, ins, 'off', base + ['f%d:layedit=1' % a0, 'f%d:quit=1' % (a0 + 20)], '', env=env, ini=ini))
        ed = [c for c in cs if c['MODE'][0] == 1]
        if not ed or ed[-1]['TOUCH'][2] <= ed[-1]['TOUCH'][0]:
            fails.append('%s: the editor did not open with a touch screen' % tag)
            return 1
        e = ed[-1]
        sf = e['SAFE']
        b = edge_bounds(phone, on, True, left, sf, ww, wh)
        past = edge_past(phone, on, True, left)
        # (the far edges on the snap grid's last whole pixel inside them)
        bx1, by1 = (math.floor(b[2] * px + 1e-3) / px, math.floor(b[3] * px + 1e-3) / px) if px else (b[2], b[3])
        dx, dy, dc = e['dpad']
        # (as the editor takes a finger: the bar's buttons, then the items, A / B / X / Y as one, each with 6 points around it)
        avoid = [e[m] for m in ('L', 'R', 'SELECT', 'START', 'DONE', 'RESET', 'CANCEL') if m in e and e[m][2] > e[m][0]] + [face(e)]
        if dc > 0:
            avoid.append([dx - 1.5 * dc, dy - 1.5 * dc, dx + 1.5 * dc, dy + 1.5 * dc])

        def grab(r, fx, fy, far):
            """a point on the touch screen r (on the display) off the game's controls and the bar (a finger there drags the screen) and
            30 points off its corner dot (the corner toward the safe area's middle; within a point of it, the pixel rounding picks
            the corner: both kept off); far: the one farthest from the edge (fx, fy) it is dragged to, else the one nearest its middle"""
            dx_ = r[0] + r[2] - sf[0] - sf[2]
            dy_ = r[1] + r[3] - sf[1] - sf[3]
            hxs = [r[0]] if dx_ > 2 else [r[2]] if dx_ < -2 else [r[0], r[2]]
            hys = [r[1]] if dy_ > 2 else [r[3]] if dy_ < -2 else [r[1], r[3]]
            pts = [(r[0] + (r[2] - r[0]) * gx / 10, r[1] + (r[3] - r[1]) * gy / 10) for gx in range(1, 10) for gy in range(1, 10)]
            ok = [(x, y) for x, y in pts if 1 < x < ww - 1 and 1 < y < wh - 1 and min(math.hypot(x - hx, y - hy) for hx in hxs for hy in hys) > 30 and
                  not any(a[0] - 10 <= x <= a[2] + 10 and a[1] - 10 <= y <= a[3] + 10 for a in avoid)]
            m = mid(r)
            key = (lambda p: ((fx - 0.5) * (p[0] - m[0]) + (fy - 0.5) * (p[1] - m[1]), math.hypot(p[0] - m[0], p[1] - m[1]))) if far \
                else (lambda p: math.hypot(p[0] - m[0], p[1] - m[1]))
            return min(ok, key=key) if ok else None
        r = list(e['TOUCH'])
        w, h = r[2] - r[0], r[3] - r[1]
        cfg, keys, plan, want = list(base), [], [], []
        k = 0
        for j, (name, fx, fy) in enumerate(edges):
            for kind in ('past', 'snap'):
                s0 = a0 + k * C
                g = grab(r, fx, fy, kind == 'past')
                if g is None:
                    fails.append('%s %s %s: no free point on the touch screen %s to drag it by' % (tag, name, kind, r))
                    return 1
                if kind == 'past':   # (the finger to 0.5 points from the display's edge; the middle axis: centred)
                    ex = 0.5 if fx == 0 else ww - 0.5 if fx == 1 else g[0] + (ww - w) / 2 - r[0]
                    ey = 0.5 if fy == 0 else wh - 0.5 if fy == 1 else g[1] + (wh - h) / 2 - r[1]
                    # (where the part left on the display lies all under the game's controls (a small touch screen half past a corner,
                    # under the D-pad or L), the next drag finds nothing to take it by: then it goes a quarter, an eighth of its size past,
                    # or to the edge)
                    # (2026-12-04: never 9 to 16 points past: an edge snapped on the way (or at the start) is held up to 15 points
                    # past, SnapHold, so where it ends there would hang on the path the frames sample)
                    for q in (None, 0.25, 0.125, 0.0):
                        if q is not None:
                            qw, qh = (max(w * q, 1.5 * SNAP + 2), max(h * q, 1.5 * SNAP + 2)) if q > 0 else (0, 0)
                            ex = g[0] + (b[0] - qw - r[0] if fx == 0 else b[2] + qw - r[2] if fx == 1 else (ww - w) / 2 - r[0])
                            ey = g[1] + (b[1] - qh - r[1] if fy == 0 else b[3] + qh - r[3] if fy == 1 else (wh - h) / 2 - r[1])
                        ex, ey = min(max(ex, 0.5), ww - 0.5), min(max(ey, 0.5), wh - 0.5)
                        mv = [r[0] + ex - g[0], r[1] + ey - g[1], r[2] + ex - g[0], r[3] + ey - g[1]]
                        if grab(place_half(mv, mid(mv)[0], mid(mv)[1], b, past), fx, fy, False) is not None:
                            break
                else:                # (6 points from the bounds' edge: inside, or on every other edge past it where it may lie past)
                    o = 6 if j % 2 else -6
                    tx = b[0] + (-o if past & 1 else 6) if fx == 0 else b[2] - w + (o if past & 4 else -6) if fx == 1 else (ww - w) / 2
                    ty = b[1] + (-o if past & 2 else 6) if fy == 0 else b[3] - h + (o if past & 8 else -6) if fy == 1 else (wh - h) / 2
                    ex, ey = g[0] + tx - r[0], g[1] + ty - r[1]
                # (the finger stays on the display: a window takes no point outside it)
                ex, ey = min(max(ex, 0.5), ww - 0.5), min(max(ey, 0.5), wh - 0.5)
                mv = [r[0] + ex - g[0], r[1] + ey - g[1], r[2] + ex - g[0], r[3] + ey - g[1]]
                start = snap_edges(r, b, 0.01)[1]
                # (2026-12-04: the drag as the frames sample it, the finger's 20 steps (keys_script.c), an edge snapped on the way
                # held up to 1.5 times the snap's distance (SnapHold); none until the finger is 4 points off where it went down)
                held, fx_, fy_ = start, ex - g[0], ey - g[1]
                for i in [i for i in range(1, 21) if math.hypot(fx_ * i / 20, fy_ * i / 20) >= 4]:
                    mi = [r[0] + fx_ * i / 20, r[1] + fy_ * i / 20, r[2] + fx_ * i / 20, r[3] + fy_ * i / 20]
                    ri, held = snap_edges(place_half(mi, mid(mi)[0], mid(mi)[1], b, past), b, SNAP, held, 1.5 * SNAP)
                r, mask = ri, held
                # (flush on the snap grid: the far edges on its last whole pixel)
                if px:
                    r = [r[0], r[1], r[2], r[3]]
                    if mask & 4:
                        r = [bx1 - w, r[1], bx1, r[3]]
                    if mask & 8:
                        r = [r[0], by1 - h, r[2], by1]
                want.append((name, kind, r, mask, s0, start))
                cfg += ['f%d:layedit=1' % s0, 'f%d:layedit=0' % (s0 + 36)]
                keys.append('drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (g[0], g[1], ex, ey, s0 + 10, s0 + 30))
                # (taps 0.3 points inside the display's edges it reaches (flush, or partly past), at the middle of its visible part, and
                # in the corner; on the right or bottom edge also at the window's edge exactly, as SDL may pass it)
                vx, vy = (max(r[0], 0) + min(r[2], ww)) / 2, (max(r[1], 0) + min(r[3], wh)) / 2
                xs = [max(r[0], 0) + 0.3] if fx == 0 else [min(r[2], ww) - 0.3] + ([ww] if r[2] >= ww - 1e-6 else []) if fx == 1 else []
                ys = [max(r[1], 0) + 0.3] if fy == 0 else [min(r[3], wh) - 0.3] + ([wh] if r[3] >= wh - 1e-6 else []) if fy == 1 else []
                pts = [(x, vy) for x in xs] + [(vx, y) for y in ys] + ([(xs[0], ys[0])] if xs and ys else [])
                for i, (x, y) in enumerate(pts):
                    fr = s0 + 44 + GAP * i
                    keys.append('hold:%.2f,%.2f@f%d-f%d' % (x, y, fr, fr + 4))
                    plan.append((k, name + ' ' + kind, fr, x, y))
                k += 1
        # the corner dot (top left at the bottom right corner) dragged 60 x 45 points out: larger, its bottom right corner kept
        s0 = a0 + k * C
        cfg += ['f%d:layedit=1' % s0, 'f%d:layedit=0' % (s0 + 36)]
        keys.append('drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (r[0], r[1], r[0] - 60, r[1] - 45, s0 + 10, s0 + 30))
        # the D-pad to the display's lower left corner
        s1 = s0 + C
        cfg += ['f%d:layedit=1' % s1, 'f%d:layedit=0' % (s1 + 36)]
        keys.append('drag:%.2f,%.2f,%.2f,%.2f@f%d-f%d' % (dx, dy, 0.5, wh - 0.5, s1 + 10, s1 + 30))
        # the iPhone turned over and back (the size and the insets kept): the island to the right, where the touch screen lies
        turn = phone and on and lay == 'pip' and not left and not hini
        s2 = s1 + C
        cfg += ['f%d:orient=landscapeleft' % s2, 'f%d:orient=landscape' % (s2 + 24), 'f%d:quit=1' % (s2 + 48)] if turn else ['f%d:quit=1' % s2]
        rname = 'edge-%s-%s%s%s%d%s' % (pn, lay, '-left' if left else '', '-grid' if px else '', len(edges), '-hoff' if hini else '')
        res = run(out, rname, ww, wh, ins, 'off', cfg, ' '.join(keys), env=env, ini=ini, keep_ini=True)
        cs = ctls(res)
        # (each Done's layout: the first line with the editor shut after one with it up)
        di = [i for i, c in enumerate(cs) if c['MODE'][0] == 0 and i > 0 and cs[i - 1]['MODE'][0] == 1]
        done = [cs[i] for i in di]
        n = 1
        if len(done) != len(want) + 2:
            fails.append('%s: %d layouts after Done, not %d (MODE %s)' % (tag, len(done), len(want) + 2, [c['MODE'][0] for c in cs]))
            return n + edge_lines(cs, tag, ww, wh, fails, b, past, px)
        n += edge_lines(cs[:di[-1] + 1], tag, ww, wh, fails, b, past, px)
        snaps = [(int(t[1]), int(t[2]), int(t[3]), int(t[4]) if len(t) > 4 else 0) for t in res if len(t) >= 4 and t[0] == 'snap']
        for q, (name, kind, r, mask, s0, start) in enumerate(want):
            t = done[q]['TOUCH']
            n += 1
            # (flush: on the bounds' edge exactly; else where the model puts it, the 4:3 snap (4n x 3n pixels: up to 2 a side) and the
            # size the touch screen gives the menu, layout and fast-forward buttons room with (the tiny phone's big top: 120 or 124
            # wide, by where it lies) apart; edge_lines checks the limits exactly)
            bad = [i for i in range(4) if abs(t[i] - r[i]) > (0.01 if mask & (1 << i) else 4.5)]
            if bad:
                fails.append('%s %s %s: the touch screen %s is not at %s (flush %d with its bounds %s, past %d)'
                             % (tag, name, kind, t, ['%.2f' % v for v in r], mask, b, past))
            if kind == 'snap':
                # (a snap to an edge it was not on asks the haptic tick: Haptics on, the default; a second one within 60 ms of the
                # last tick (a corner's two edges a frame apart) has none, SnapTick)
                new = mask & ~start
                got = [s for s in snaps if s0 + 9 <= s[0] <= s0 + 33]
                n += 1
                if new and ((sum(1 << i for i in range(4) if any(s[1] >> i & 1 for s in got)) & new) != new or
                            (any(s[2] for s in got) if hini else (not got[0][2] or any(not s[2] and s[3] >= 60 for s in got)))):
                    fails.append('%s %s: snapped to %d, the snap lines say %s (tick %d wanted)' % (tag, name, new, got, 0 if hini else 1))
        t0, t1 = done[len(want) - 1]['TOUCH'], done[len(want)]['TOUCH']
        n += 1
        if t1[3] - t1[1] <= t0[3] - t0[1] + 0.5 or abs(t1[2] - t0[2]) > 0.01 or abs(t1[3] - t0[3]) > 0.01:
            fails.append('%s: the corner dot at the bottom right gave %s (before %s): not larger with its bottom right corner kept' % (tag, t1, t0))
        dp = done[-1]['dpad']
        n += 1
        if near(dp, e['dpad'], 1) or not in_safe([dp[0] - 1.5 * dp[2], dp[1] - 1.5 * dp[2], dp[0] + 1.5 * dp[2], dp[1] + 1.5 * dp[2]], done[-1]['SAFE']):
            fails.append('%s: the D-pad dragged to the display\'s corner is at %s (safe %s)' % (tag, dp, done[-1]['SAFE']))
        if turn:
            # (turned over: laid out again, the island now on the right: the touch screen at the safe area's right edge; turned back: as
            # it was)
            bt, pt = edge_bounds(phone, on, True, True, sf, ww, wh), edge_past(phone, on, True, True)
            rest, last = cs[di[-1] + 1:], done[-1]['TOUCH']
            n += 2
            if len(rest) < 2:
                fails.append('%s: turned over and back, %d new layouts, not 2 (the touch screen %s)' % (tag, len(rest), last))
            else:
                n += edge_lines(rest[:1], tag + ' turned over', ww, wh, fails, bt, pt) + edge_lines(rest[1:], tag + ' turned back', ww, wh, fails, b, past)
                if abs(rest[0]['TOUCH'][2] - bt[2]) > 0.01:
                    fails.append('%s: turned over, the touch screen %s is not at the island\'s inset %s' % (tag, rest[0]['TOUCH'], bt))
                if not near(rest[-1]['TOUCH'], last, 0.01):
                    fails.append('%s: turned back, the touch screen %s is not where it was %s' % (tag, rest[-1]['TOUCH'], last))
        if len(edges) > 1:
            # (2026-12-04) the places the last Done saved (sim_config.ini), read at a relaunch: the screen's carries its flush edges
            # (SimPlace.flush, its fourth number: the bottom right corner's, 12), and it lies where it was
            sv = os.path.join(out, rname + '.ini')
            pls = ''.join(l for l in open(sv) if l.startswith('TouchPlace')) if os.path.exists(sv) else ''
            key = 'TouchPlaceLandscape%s=' % {'pip': 'Pip', 'big': 'Big', 'side': 'Side'}[lay]
            scr = [w for l in pls.splitlines() if l.startswith(key) for w in l[len(key):].split() if w.startswith('screen:')]
            nums = scr[0][7:].split(',') if scr else []
            n += 2
            if len(nums) != 4 or nums[3] != '12':
                fails.append('%s: the saved place %s has not the bottom right corner\'s flush edges (,12)' % (tag, scr))
            rc = [c for c in ctls(run(out, rname + '-re', ww, wh, ins, 'off', ['f%d:layout=%s' % (T0, lay), 'f%d:quit=1' % (T0 + 20)], '',
                                      env=env, ini=ini + pls)) if c['eff'] == LAYNUM[lay]]
            if not rc or not near(rc[-1]['TOUCH'], done[-1]['TOUCH'], 0.01):
                fails.append('%s: relaunched, the touch screen %s is not where it was saved %s' % (tag, rc[-1]['TOUCH'] if rc else None, done[-1]['TOUCH']))
        tp = [(int(t[1]), int(t[4]), int(t[5])) for t in res if len(t) == 6 and t[0] == 'tp' and t[3] == '1']
        for (q, name, fr, x, y) in plan:
            n += 1
            t = done[q]['TOUCH']
            exp = ds_at(t, x, y)
            got = [(gx, gy) for (v, gx, gy) in tp if fr <= v <= fr + 6]
            head = '%s %s: a finger at (%.1f, %.1f) on the touch screen %s' % (tag, name, x, y, t)
            if not got:
                fails.append(head + ': no touch')
            elif abs(got[0][0] - exp[0]) > 1 or abs(got[0][1] - exp[1]) > 1:
                fails.append('%s: DS pixel %s, not %s' % (head, got[0], exp))
        return n
    return fan(items, one, fails) + edge_loads(out, fails) + edge_hold(out, fails) + edge_relaunch(out, fails)


def edge_loads(out, fails):
    """places from the ini: they load as they are, one 18 points off the display's corner and one within the snap's 10 points of the
    edges (5 points off: snapping is the drag's); the builds before 2026-12-03 saved a screen dragged into a corner at its clamped
    centre (the stop 0.29 r off the rounded corners, 18 points on the 956 x 440 Pro Max, was the layout's alone), so their corner place
    (gap 0: that centre's share, rounded) loads flush with both edges (fails with BWPORT_TOUCH_PAST=0); one far past the corner
    (screen:20000,20000) lies half on the display; the tiny Android phone keeps it in the safe area"""
    n = 0
    items = []
    for (pn, ww, wh, ins) in (PHONES[2], PHONES[3]):
        for gap in (18.0, 5.0, 0.0, None):
            items.append((pn, ww, wh, ins, gap))

    def one(it, fails):
        pn, ww, wh, ins, gap = it
        phone, on = edge_mode(ins, None)
        # (the safe area as the test window has it: part edge's runs read it; here from a first layout)
        c0 = ctls(run(out, 'eload0', ww, wh, ins, 'off', ['f%d:layout=pip' % T0, 'f%d:quit=1' % (T0 + 20)], ''))[-1]
        sf = c0['SAFE']
        sw, sh = sf[2] - sf[0], sf[3] - sf[1]
        hgt = 0.4 * sh
        w = hgt * 4 / 3
        if gap is None:
            pl = 'screen:20000,20000,%d' % (hgt / sh * 10000)
        else:
            cx, cy = ww - gap - w / 2, wh - gap - hgt / 2
            pl = 'screen:%d,%d,%d' % (round((cx - sf[0]) / sw * 10000), round((cy - sf[1]) / sh * 10000), round(hgt / sh * 10000))
        cs = [c for c in ctls(run(out, 'eload', ww, wh, ins, 'off', ['f%d:layout=pip' % T0, 'f%d:quit=1' % (T0 + 20)], '',
                                  ini='FrameRate=60\nTouchPlaceLandscapePip=%s\n' % pl)) if c['eff'] == 4]
        if not cs:
            fails.append('edge load %s %s: no layout' % (pn, gap))
            return 1
        t = cs[-1]['TOUCH']
        b, past = edge_bounds(phone, on, True, False, sf, ww, wh), edge_past(phone, on, True, False)
        p = [float(v) / 10000 for v in pl.split(':')[1].split(',')]
        r = place_half([0, 0, t[2] - t[0], t[3] - t[1]], sf[0] + p[0] * sw, sf[1] + p[1] * sh, b, past)
        n = 1 + edge_lines(cs[-1:], 'edge load %s %s' % (pn, gap), ww, wh, fails, b, past)
        if not near(t, r, 2.0):   # (the 4:3 snap: up to 2 pixels a side)
            fails.append('edge load %s %s: the touch screen %s is not at its place %s (bounds %s, past %d)' % (pn, gap, t, ['%.1f' % v for v in r], b, past))
        if gap == 0.0 and (abs(t[2] - b[2]) > 0.01 or abs(t[3] - b[3]) > 0.01):
            fails.append('edge load %s: the corner place of the builds before %s is not flush with %s' % (pn, t, b))
        return n
    return n + fan(items, one, fails)


def edge_hold(out, fails):
    """2026-12-04 (sim_layout.c SimLayout_SnapEdges' hold; sim_touch.cpp SnapHold, SnapTick): the iPhones in landscape picture in
    picture, the editor open, the touch screen placed mid-height 40 points from the display's right edge. Each drag in an editor of
    its own (Done after it). 1: a finger brings its right edge 8.5 points off, trembles there (11.5, 8.5, 11.5, 8.5, 13.5, 11.5) and
    lifts at 13: one snap, one tick, flush after the lift (held up to 15 points: 1.5 times the snap's 10). 2: from flush, it drags it
    13.5 and then 20 points off: let go, no snap, 20 off. 3: it swings it between 30 and 4 points off, a leg a frame: a snap each time
    it comes in, but a haptic tick no closer than 60 ms to the last one (TOUCHLOG "snap V MASK TICK MS"), so some snaps have none.
    Broken variants: BWPORT_TOUCH_SNAPHOLD=1 (no hold and no limit: 1 and 3 fail); SnapTick without its 60 ms limit (3)"""
    items = [p for p in PHONES if p[3] is None]

    def one(it, fails):
        pn, ww, wh, ins = it
        phone, on = edge_mode(ins, None)
        tag = 'edge hold %s' % pn
        a0 = T0 + 30
        c0 = ctls(run(out, 'ehold0', ww, wh, ins, 'off', ['f%d:layout=pip' % T0, 'f%d:quit=1' % (T0 + 20)], ''))[-1]
        sf = c0['SAFE']
        sw, sh = sf[2] - sf[0], sf[3] - sf[1]
        b = edge_bounds(phone, on, True, False, sf, ww, wh)
        hgt = 0.4 * sh
        w = hgt * 4 / 3
        pl = 'screen:%d,%d,%d' % (round((b[2] - 40 - w / 2 - sf[0]) / sw * 10000), 5000, round(hgt / sh * 10000))
        ini = 'FrameRate=60\nTouchPlaceLandscapePip=%s\n' % pl
        base = ['f%d:layout=pip' % T0]
        cs = ctls(run(out, 'ehold1', ww, wh, ins, 'off', base + ['f%d:layedit=1' % a0, 'f%d:quit=1' % (a0 + 20)], '', ini=ini))
        ed = [c for c in cs if c['MODE'][0] == 1]
        if not ed or ed[-1]['TOUCH'][2] <= ed[-1]['TOUCH'][0]:
            fails.append('%s: the editor did not open with a touch screen' % tag)
            return 1
        e = ed[-1]
        r = e['TOUCH']
        d0 = b[2] - r[2]
        dx, dy, dc = e['dpad']
        avoid = [e[m] for m in ('L', 'R', 'SELECT', 'START', 'DONE', 'RESET', 'CANCEL') + TOGS if m in e and e[m][2] > e[m][0]] + [face(e)]
        if dc > 0:
            avoid.append([dx - 1.5 * dc, dy - 1.5 * dc, dx + 1.5 * dc, dy + 1.5 * dc])
        # (a point on it off the controls, 30 points off its left corners (the corner dot), that stays on the display at 4 points off)
        reach = b[2] - 4 - r[2]
        pts = [(r[0] + (r[2] - r[0]) * gx / 10, r[1] + (r[3] - r[1]) * gy / 10) for gx in range(1, 10) for gy in range(2, 9)]
        ok = [(x, y) for x, y in pts if 1 < x + min(0, b[2] - 30 - r[2]) and x + reach < ww - 1 and
              min(math.hypot(x - r[0], y - hy) for hy in (r[1], r[3])) > 30 and
              not any(a[0] - 10 <= x <= a[2] + 10 and a[1] - 10 <= y <= a[3] + 10 for a in avoid)]
        if not ok:
            fails.append('%s: no free point on the touch screen %s to drag it by' % (tag, r))
            return 1
        g = min(ok, key=lambda p: math.hypot(p[0] - mid(r)[0], p[1] - mid(r)[1]))

        def fx(dist, x0):   # (the finger's x for the right edge dist points off, the drag begun with the edge x0 points off)
            return g[0] + (b[2] - dist) - (b[2] - x0)
        C = 80
        legs = [(d0, [8.5, 11.5, 8.5, 11.5, 8.5, 13.5, 11.5, 13.0], 2), (0.0, [13.5, 20.0], 8), (20.0, [30, 4] * 6 + [30], 1)]
        cfg, keys, spans = list(base), [], []
        for k, (start, path, per) in enumerate(legs):
            s0 = a0 + k * C
            xs = [g[0]] + [fx(p, start) for p in path]
            f1 = s0 + 10 + per * len(path)
            cfg += ['f%d:layedit=1' % s0, 'f%d:layedit=0' % (f1 + 8)]
            keys.append('drag:%s@f%d-f%d' % (','.join('%.2f,%.2f' % (x, g[1]) for x in xs), s0 + 10, f1))
            spans.append((s0 + 9, f1 + 2))
        cfg.append('f%d:quit=1' % (a0 + len(legs) * C))
        res = run(out, 'ehold-%s' % pn, ww, wh, ins, 'off', cfg, ' '.join(keys), ini=ini)
        cs = ctls(res)
        done = [cs[i] for i in range(1, len(cs)) if cs[i]['MODE'][0] == 0 and cs[i - 1]['MODE'][0] == 1]
        snaps = [(int(t[1]), int(t[2]), int(t[3]), int(t[4])) for t in res if len(t) >= 5 and t[0] == 'snap']
        n = 1
        if len(done) != len(legs):
            fails.append('%s: %d layouts after Done, not %d' % (tag, len(done), len(legs)))
            return n
        got = [[s for s in snaps if f0 <= s[0] <= f1] for (f0, f1) in spans]
        t1, t2 = done[0]['TOUCH'], done[1]['TOUCH']
        n += 6
        if [s[1:3] for s in got[0]] != [(4, 1)]:
            fails.append('%s: trembling at 8.5 to 13.5 points off the right edge snapped %s, not once with a tick' % (tag, got[0]))
        if abs(t1[2] - b[2]) > 0.01:
            fails.append('%s: lifted 13 points off after a snap, the right edge %.2f is not held flush at %.2f' % (tag, t1[2], b[2]))
        if got[1]:
            fails.append('%s: dragged from flush to 20 points off, snaps %s' % (tag, got[1]))
        if abs((b[2] - t2[2]) - 20) > 4.5:   # (the 4:3 snap: up to 2 pixels a side; held, it would be 0)
            fails.append('%s: dragged from flush to 20 points off, the right edge is %.2f off' % (tag, b[2] - t2[2]))
        ticks = [s for s in got[2] if s[2] == 1]
        if len(got[2]) < 4 or any(s[1] != 4 for s in got[2]):
            fails.append('%s: swung between 30 and 4 points off, snaps %s (6 to the right edge wanted)' % (tag, got[2]))
        if any(s[3] < 60 for s in ticks) or not ticks or len(ticks) == len(got[2]):
            fails.append('%s: swung between 30 and 4 points off, ticks %s of snaps %s: none within 60 ms of the last, and some snaps without' % (tag, ticks, got[2]))
        return n
    return fan(items, one, fails)


def edge_relaunch(out, fails):
    """2026-12-04 (sim_touch.cpp PlaceTouch, SimPlace.flush): a touch screen saved flush with the display's right edge in big top comes
    back flush after a relaunch at every size (the place is its centre's share of the safe area per 10000, up to 0.04 points off; big
    top's 4:3 snap keeps its left edge, so a strip 1 to 3 pixels wide showed): the iPhones in landscape big top, touch screens from 96
    points high to 0.6 of the safe area's height, mid-height, the right edge on the display's; the place as the editor writes it now
    (its flush edges, ",4") and as the builds before wrote it (the centre's share alone: an edge within the shares' rounding counts as
    flush). Broken variant: BWPORT_TOUCH_FLUSH=0 (the share alone, as before)"""
    phones = [p for p in PHONES if p[3] is None]
    safes = {}

    def probe(p, fails):
        pn, ww, wh, ins = p
        safes[pn] = ctls(run(out, 'erel0', ww, wh, ins, 'off', ['f%d:layout=big' % T0, 'f%d:quit=1' % (T0 + 20)], ''))[-1]['SAFE']
        return 0
    fan(phones, probe, fails)
    items = [(p, k, flag) for p in phones if p[0] in safes for k in range(12) for flag in (True, False)]

    def one(it, fails):
        (pn, ww, wh, ins), k, flag = it
        phone, on = edge_mode(ins, None)
        sf = safes[pn]
        sw, sh = sf[2] - sf[0], sf[3] - sf[1]
        b = edge_bounds(phone, on, True, False, sf, ww, wh)
        hgt = 96 + (0.6 * sh - 96) * k / 11
        z = round(hgt / sh * 10000)
        w = z / 10000 * sh * 4 / 3
        pl = 'screen:%d,5000,%d%s' % (round((b[2] - w / 2 - sf[0]) / sw * 10000), z, ',4' if flag else '')
        tag = 'edge relaunch %s %s' % (pn, pl)
        cs = [c for c in ctls(run(out, 'erel', ww, wh, ins, 'off', ['f%d:layout=big' % T0, 'f%d:quit=1' % (T0 + 20)], '',
                                  ini='FrameRate=60\nTouchPlaceLandscapeBig=%s\n' % pl)) if c['eff'] == 2]
        if not cs:
            fails.append('%s: no big top layout' % tag)
            return 1
        t = cs[-1]['TOUCH']
        if abs(t[2] - b[2]) > 0.01:
            fails.append('%s: the touch screen %s is %.2f points off the right edge %.2f' % (tag, t, b[2] - t[2], b[2]))
        return 1
    return fan(items, one, fails)


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else '/tmp/mac_touch_wide_test'
    parts = (sys.argv[2] if len(sys.argv) > 2 else 'touch,pixels,dpad,held,orient,migrate,wide,fit,edit,room,margins,drag,give,hide,edge,side,corner').split(',')
    os.makedirs(out, exist_ok=True)
    fails, sizes, checks = [], [], 0
    edit = PLACE and os.environ.get('BWPORT_TOUCH_EDIT', '1') not in ('', '0')
    # (name, what runs it, whether it runs, its priority: 0 the parts whose runs follow one another, so they are never left to the end)
    table = [('touch', lambda f: part_touch(out, f, sizes), True, 1), ('dpad', lambda f: part_dpad(out, f), True, 0),
             ('pixels', lambda f: part_pixels(out, f), True, 1), ('held', lambda f: part_held(out, f), PLACE, 0),
             ('orient', lambda f: part_orient(out, f), PLACE, 0), ('migrate', lambda f: part_migrate(out, f), PLACE, 1),
             ('wide', lambda f: part_wide(out, f), True, 0),
             ('fit', lambda f: part_fit(out, f), True, 0), ('edit', lambda f: part_edit(out, f), edit, 0),
             ('room', lambda f: part_room(out, f), edit, 0), ('margins', lambda f: default_margins(out, f), True, 1),
             ('drag', lambda f: part_drag(out, f), edit, 0), ('give', lambda f: part_give(out, f), edit, 0),
             ('hide', lambda f: part_hide(out, f), PLACE, 1), ('edge', lambda f: part_edge(out, f), edit, 0),
             ('side', lambda f: part_side(out, f), edit and SIDE, 0), ('corner', lambda f: part_corner(out, f), PLACE, 0)]
    todo = [(k, t) for k, t in enumerate(table) if t[0] in parts and t[2]]
    t0 = time.time()

    def one(kt):
        k, (name, fn, _, prio) = kt
        _local.prio = (prio, k)
        f, t = [], time.time()
        n = fn(f)
        return n, f, '%s %d checks %d failed %.0f s' % (name, n, len(f), time.time() - t)
    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, len(todo))) as ex:
        res = list(ex.map(one, todo))
    for (n, f, line) in res:
        checks += n
        fails += f
        print(line)
    with open(os.path.join(out, 'runs.tsv'), 'w') as f:   # (each run: its folder, name, seconds, last frame logged)
        f.write('dir\tname\tseconds\tframes\n' + '\n'.join(sorted(TIMES)) + '\n')
    print('%d runs, %d at a time, %.0f s' % (len(TIMES), JOBS, time.time() - t0))
    if SIDEPADS:
        with open(os.path.join(out, 'side_pads.tsv'), 'w') as f:
            f.write('phone\twindow\ttop_w\tswapped\ttop\ttouch\tdpad_x,y,cell\tdiamond\n' + '\n'.join(SIDEPADS) + '\n')
    if 'touch' in parts:
        with open(os.path.join(out, 'sizes.tsv'), 'w') as f:
            f.write('phone\tw\th\twide\tlayout\tswap\ttop_w\ttop_h\ttouch_w\ttouch_h\tdpad_cell\n' + '\n'.join(sizes) + '\n')
    with open(os.path.join(out, 'fails.txt'), 'w') as f:
        f.write('\n'.join(fails) + '\n')
    for m in fails[:12]:
        print('FAIL ' + m)
    print('mac_touch_wide_test: %d checks, %d failed: %s (all in %s/fails.txt)' % (checks, len(fails), 'FAIL' if fails else 'PASS', out))
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
