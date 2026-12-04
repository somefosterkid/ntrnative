#!/usr/bin/env python3
"""touch_layout.py: a model of how libntr maps the window and the layout settings to the touch screen's rectangle and a click
to a DS touch point (sim_main.cpp's main loop: the 'Scale the viewport' block and 'The touch screen's rectangle', both in
float arithmetic; the click -> (tx, ty) line). The game does not run it: tools/touch_test.py compares it with the exe's own
BWPORT_TOUCHLOG 'layout' line in its real-game configs, so a libntr change that moves a rectangle fails there, and
tools/touch_layout_tests.py runs every layout setting through it in a second."""
import math
import struct


def f32(x):
    return struct.unpack('f', struct.pack('f', x))[0]


# the names are ScreenLayout= in sim_config.ini; the numbers are sim_layout.c's SimLayout_Units (the units tools/layout_tests.py checks)
LAYOUT_WH = {'vertical': (256.0, 384.0), 'horizontal': (512.0, 192.0), 'large': (768.0, 384.0), 'top': (256.0, 192.0), 'pip': (256.0, 192.0)}
PIP_SCALE = f32(0.4)   # sim_layout.h SIML_PIP_SCALE: picture in picture's touch screen per the top screen's scale


def effective(layout, W, H, bar_h):
    """sim_layout.c SimLayout_Effective: 'large' (big top + small bottom) needs a landscape area (wider than high, the window less
    the bar); a portrait or square window falls back to stacked ('vertical')"""
    if layout == 'large' and not (W > max(H - bar_h, 1)):
        return 'vertical'
    return layout


def view(layout, integer, W, H, bar_h, side_on):
    """(viewX, viewTop, viewW, viewH, factor, panelPxX, panelPxW): the screens' area (viewW without the side panel)"""
    layout = effective(layout, W, H, bar_h)
    lw, lh = LAYOUT_WH[layout]
    pw = f32(lh * f32(0.625)) if side_on else 0.0
    total = f32(lw + pw)
    area = max(H - bar_h, 1)
    factor = min(f32(W / total), f32(area / lh))
    if integer and factor >= 1.0:
        factor = float(math.floor(f32(factor + f32(0.0001))))
    vw = min(int(f32(factor * total) + 0.5), W)
    vh = min(int(f32(factor * lh) + 0.5), area)
    vx = (W - vw) // 2
    top = bar_h + (area - vh) // 2
    panel_x, panel_w = vx + vw, 0
    if pw > 0.0:
        scr_w = min(int(f32(factor * lw) + 0.5), vw)
        panel_x = vx + scr_w
        panel_w = vw - scr_w
        vw = scr_w
    return vx, top, vw, vh, factor, panel_x, panel_w


def snap(r):
    """each edge on the nearest whole window unit, as sim_main.cpp draws the screens and takes the touch (SimLayout_Snap; the
    desktop's drawable has a pixel per unit. 2026-12: a pixel centre on an edge took the other screen's row; BWPORT_QUADS_OLD=1:
    unsnapped)"""
    return tuple(float(math.floor(v + 0.5)) for v in r)


def keep_side(a0, a1, t0, t1):
    """sim_layout.c KeepSide: -1 the touch screen keeps its low edge, 1 its high edge, 0 it is centred"""
    if not t1 > t0:
        return 0
    if a0 >= t1:
        return -1
    if a1 <= t0:
        return 1
    d = (a0 + a1) - (t0 + t1)
    return 1 if d > 4 else -1 if d < -4 else 0


def snap43(touch, top):
    """sim_layout.c SimLayout_Snap43 at a pixel per unit: the touch screen 4n x 3n, the largest in its snapped rectangle, kept against
    the top screen"""
    if not (touch[2] > touch[0] and touch[3] > touch[1]):
        return touch
    p, q = snap(touch), snap(top)
    n = min(math.floor((p[2] - p[0]) / 4), math.floor((p[3] - p[1]) / 3))
    if n < 1:
        return p
    w, h = 4.0 * n, 3.0 * n
    kx, ky = keep_side(p[0], p[2], q[0], q[2]), keep_side(p[1], p[3], q[1], q[3])
    x0 = p[0] if kx < 0 else p[2] - w if kx > 0 else p[0] + math.floor((p[2] - p[0] - w) * 0.5)
    y0 = p[1] if ky < 0 else p[3] - h if ky > 0 else p[1] + math.floor((p[3] - p[1] - h) * 0.5)
    return (x0, y0, x0 + w, y0 + h)


def touch_rect(layout, swap, integer, W, H, bar_h, side_on):
    """(x0, y0, x1, y1) in window coordinates, y down; all zeros for 'top' (top screen only: no touch screen)"""
    return snap43(touch_rect_f(layout, swap, integer, W, H, bar_h, side_on), top_rect_f(layout, swap, integer, W, H, bar_h, side_on))


def top_rect_f(layout, swap, integer, W, H, bar_h, side_on):
    """the top screen's rectangle (sim_layout.c SimLayout_RectsW), for where the touch screen keeps its edge"""
    layout = effective(layout, W, H, bar_h)
    vx, vy, vw, vh = [float(v) for v in view(layout, integer, W, H, bar_h, side_on)[:4]]
    if layout in ('top', 'pip'):
        return (vx, vy, f32(vx + vw), f32(vy + vh))
    t = touch_rect_f(layout, swap, integer, W, H, bar_h, side_on)
    if layout == 'vertical':
        return (vx, t[3] if swap else vy, f32(vx + vw), f32(vy + vh) if swap else t[1])
    if layout == 'horizontal':
        return (t[2] if swap else vx, vy, f32(vx + vw) if swap else t[0], f32(vy + vh))
    return (t[2], f32(vy + f32(vh * 0.5)), f32(vx + vw), f32(vy + vh)) if swap else (vx, vy, t[0], f32(vy + vh))


def touch_rect_f(layout, swap, integer, W, H, bar_h, side_on):
    layout = effective(layout, W, H, bar_h)
    if layout == 'top':
        return (0.0, 0.0, 0.0, 0.0)
    vx, vy, vw, vh = [float(v) for v in view(layout, integer, W, H, bar_h, side_on)[:4]]
    if layout == 'pip':   # (the box is the top screen; the touch screen over its lower right corner)
        pw, ph = f32(f32(f32(256.0 * f32(vw / 256.0)) * PIP_SCALE)), f32(vh * PIP_SCALE)
        return (f32(f32(vx + vw) - pw), f32(f32(vy + vh) - ph), f32(vx + vw), f32(vy + vh))
    half_h, half_w = f32(vh * 0.5), f32(vw * 0.5)
    if layout == 'vertical':
        return (vx, vy if swap else f32(vy + half_h), f32(vx + vw), f32(vy + half_h) if swap else f32(vy + vh))
    if layout == 'horizontal':
        return (vx if swap else f32(vx + half_w), vy, f32(vx + half_w) if swap else f32(vx + vw), f32(vy + vh))
    third = f32(vw * f32(2.0 / 3.0))
    if swap:
        return (vx, vy, f32(vx + third), f32(vy + vh))
    return (f32(vx + third), f32(vy + half_h), f32(vx + vw), f32(vy + vh))


def click_point(rect, px, py):
    """the DS touch point (tx, ty) for a click at window pixel (px, py) (its centre), None outside the touch screen"""
    x0, y0, x1, y1 = rect
    mx, my = px + 0.5, py + 0.5
    if not (x0 <= mx < x1 and y0 <= my < y1):
        return None
    return min(255, int((mx - x0) * 256 / (x1 - x0))), min(191, int((my - y0) * 192 / (y1 - y0)))
