#!/usr/bin/env python3
"""hg_app_sweep.py: the HG/SS app sweep: deep UI paths from a field save with a party, not maps (docs/hgss.md "App sweep").
Crash finding only (a throwaway save and test cheats; never stored, never in a route chain).

    python3 tools/hg_app_sweep.py --plays all -j 6 --out /tmp/appsweep --heapcheck
    python3 tools/hg_app_sweep.py --plays dex,bag,pc-box --out DIR          # ids, or a group prefix: x-, pc-, mart, field-
    python3 tools/hg_app_sweep.py --list                                    # the plays, their save, warp and needs
    python3 tools/hg_app_sweep.py --summary --out DIR                       # only (re)write the summary files

A play is one run of tools/port_run.py on the HG/SS exe (hg_sweep's runner conventions: --no-build, the reload keys of
hg_sweep.RELOAD, BWPORT_KEYS frame keys, --hang 30, the coverage file of the -Dhgss_cov=true build) from a save of the library
(hg-r30c: Route 30 with a party), with BWPORT_HG_CHEAT (port/game/route_gen4.c Pr4_AppCheat: items, badges, a full party
with the field moves, 30 boxed Pokemon, the Pokegear cards) and BWPORT_HG_WARP (a map and tile, or -1: stay) so a play can stand
next to a PC, a clerk, a cuttable tree. Keys are a small language, see Seq: `x+60 stylus:46,78+400 a+100 b*8+40`: NAME[*HOLDFRAMES][+WAITFRAMES]
per key, frames of the game's V-blank count (never wall time); `wait+N` waits.
A play REACHED its screen when every `need` function (exact name, or PREFIX*) is in the run's executed set (the coverage
build) or, on a build without coverage, never (reached stays `?`: look at final.png / shots). Verdicts: ok (reached, END
V-blank passed), unreached (ran to END, a needed function never ran: the keys missed the screen), crash, hang (no frame for
30 s), heap (BWPORT_HEAPCHECK), timeout (the frame cap END + 6000: no wall watchdog, a slow run is never killed or a finding:
tools/sweep_wall.py), no-spawn.
Out dir: sweep.tsv, crash_groups.tsv (by top function), summary.txt, plays/<id>/ (run.txt, warp.txt, cov.txt.gz, final.png,
bt.txt + log.txt.gz for a crash / hang / heap).
"""
import argparse
import collections
import concurrent.futures
import gzip
import hashlib
import os
import queue
import re
import shutil
import subprocess
import sys
import threading
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hg_sweep as H   # the runner conventions, crash_info (gdb backtrace -> top / text / id), Symbols (coverage), spawn
import screen_at       # the exe's SCREEN lines (docs/screen-log.md): where each play ended
import sweep_wall      # no wall watchdog
import sweepcache      # cch1 11-27: a play that already ran on this exe returns its stored row (--no-cache plays it again)

REPO = H.REPO
START = 1600   # the first key's V-blank: the reload is over (hg_sweep.WALK_FROM)
CHEAT_ALL = 'items,badges,party,box,gear'
# the X menu's icons by stylus tap (hg_sweep apps_keys' rects: 4 down the left, 3 on the right)
ICON = {'dex': (46, 38), 'mon': (46, 78), 'bag': (46, 118), 'gear': (46, 158), 'card': (126, 38), 'save': (126, 78),
        'opt': (126, 118)}


def Seq(text, start=START):
    """'x+60 stylus:46,78+400 a b*8+40 wait+200' -> (BWPORT_KEYS items, the V-blank after the last key). Each token is
    NAME[*HOLD][+WAIT]: HOLD frames the key is held (default 4), WAIT frames to the next key (default 45). `wait` only waits;
    `icon:NAME` is the X menu's icon tap; `n*K` repeats are written out by `rep(...)` below."""
    f, out = start, []
    for tok in text.split():
        m = re.match(r'^(.*?)(?:\+(\d+))?$', tok)
        name, wait = m.group(1), int(m.group(2)) if m.group(2) else 45
        if name.startswith('sdrag:'):   # sdrag:X0,Y0,X1,Y1: the stylus dragged between two DS pixels over 24 frames, or `*N` frames (keys_script.c stylus:X0,Y0,X1,Y1@fA-fB)
            pos, _, dur = name[6:].partition('*')
            out.append('stylus:%s@f%d-f%d' % (pos, f, f + (int(dur) if dur else 24)))
        elif name != 'wait':
            if name.startswith('icon:'):
                name = 'stylus:%d,%d' % ICON[name[5:]]
            hold = ''
            if '*' in name and not name.startswith('stylus:'):
                name, h = name.split('*')
                hold = '*f' + h
            out.append(f'{name}{hold}@f{f}')
        f += wait
    return ' '.join(out), f


def rep(tok, n):
    return ' '.join([tok] * n)


class Play:
    def __init__(self, pid, name, keys, need=(), warp=None, face=None, save='hg-r30c', cheat=CHEAT_ALL, tail=300, game='heartgold', env=None, script=None,
                 reload=None, title_end=False):
        self.id, self.name, self.save, self.cheat, self.game, self.env = pid, name, save, cheat, game, env or {}
        self.title_end = title_end   # the play ends on the title screen (no field frame, no END marker): no crash is the pass
        self.reload = reload   # keys before START instead of hg_sweep.RELOAD (the title / main menu plays: no Continue)
        self.face = face   # 0 north, 1 south (default), 2 west, 3 east: the facing after the warp (BWPORT_HG_WARP_DIR)
        self.keys, end = Seq(keys)
        self.warp = warp   # (map, x, y) or None: no warp
        self.end = end + tail   # the exit V-blank
        self.need = list(need)
        self.script = script   # a script id the game starts itself (BWPORT_HG_SCRIPT, route_gen4.c Pr4_ScriptHook): 2010 = the Pokemon Center PC

    def reached(self, funcs):
        miss = []
        for n in self.need:
            ok = any(f.startswith(n[:-1]) for f in funcs) if n.endswith('*') else n in funcs
            if not ok:
                miss.append(n)
        return miss


# Plays that cannot work without a link session (Union Room crash analysis, 11-25): a verdict that is a failure (crash, hang, stub, heap, timeout,
# no-field) is reported as `needs-session`, kept out of crash_groups.tsv and listed with its reason in summary.txt. An `ok` row stays ok.
SESSION = {
    'link-union-room': 'Union Room: ScrCmd_262 runs sub_0205A904(4) on a NULL sCommServerClient; only the reception desk (ScrCmd_271, '
                       'sub_02034B0C) allocates it and the warp skips that. The desk itself is link-union (offline: no peer, no session)',
}
SESSION_FAIL = ('crash', 'hang', 'stub', 'timeout', 'no-field')   # not heap: a heap-check finding is memory corruption, a session cannot explain it
# Plays added to reach code no other play runs (pl1 11-27) and found a crash of the port on the way: a failure verdict is reported as
# `known-bug` (kept out of crash_groups.tsv, listed with its reason in summary.txt) until the crash is fixed; an `ok` row stays ok, so the
# play turns green by itself when the fix lands and its `need` functions then count. Evidence: the repro command in each reason.
KNOWN_BUG = {}   # rp37 11-28 (pin f684ddbe4): pa-later (ov96 rower AI) and pa-ev-power (arena item slots) no longer crash: pa-ev-power is ok to f18441, pa-later runs to f23800 (end) without reaching ov96_021F8448 (unreached)
# ec-violet (rp43 11-30): no known bug now: the f2386 crash was ov102_021E93E0 reading its task data (Ov102App_021E937C) at DS offsets 0x20/0x24 (zhostfix block rp43); ok to f5160 HG and SS.
SESSION.update(KNOWN_BUG)
def session_verdict(pid, verdict):
    if pid in SESSION and verdict in SESSION_FAIL + (('heap',) if pid in KNOWN_BUG else ()):
        return 'known-bug' if pid in KNOWN_BUG else 'needs-session'
    return verdict
def plays():
    P = []
    a = P.append
    MENU = 'x+80'
    # ---- the X menu's places (docs/hgss.md: the bottom screen's icons; keys' cursor does not follow, a stylus tap does)
    # the party after the cheat: slot 0 the save's starter, 1 Mew (Cut Surf Strength Flash), 2 Pikachu (Rock Smash Headbutt Fly
    # Waterfall), 3 Eevee (Defog Whirlpool Rock Climb Teleport), 4 Abra (Dig Sweet Scent), 5 Squirtle; the party menu's cursor:
    # right = slot 1, down = slot 2 ...; the context menu lists the field moves on the left, Summary / Switch / Item on the right
    a(Play('x-dex', 'Pokedex: list, entry, pages, cry', MENU + ' icon:dex+700 a+300 a+400 right+200 right+200 a+200 a+200 down+100 a+300 l+100 r+100 b+150 b+150 b+150 b+200', ['ov18_*']))
    a(Play('x-card', 'Trainer card: flip, badges', MENU + ' icon:card+700 a+300 a+300 a+300 b+200 b+200', ['TrainerCard_LaunchApp']))
    a(Play('x-mon-summary', 'Pokemon: summary pages 1-6, next mon', MENU + ' icon:mon+700 a+250 a+300 ' + rep('right+150', 6) + ' a+150 b+150 down+150 b+250 b+250 b+300', ['PokemonSummary_Main']))
    a(Play('x-mon-switch', 'Pokemon: switch order', MENU + ' icon:mon+700 a+250 down+60 a+300 right+100 a+400 b+250 b+300', []))
    a(Play('x-mon-item', 'Pokemon: item give / take', MENU + ' icon:mon+700 a+250 down+60 down+60 a+300 a+400 a+300 a+300 a+300 b+250 b+300', []))
    for i, (slot, mv) in enumerate([('right', 'cut'), ('right', 'surf'), ('right', 'strength'), ('right', 'flash'), ('down', 'rocksmash'), ('down', 'headbutt'),
                                     ('down', 'fly'), ('down', 'waterfall'), ('right+80 down', 'defog'), ('right+80 down', 'whirlpool'),
                                     ('right+80 down', 'rockclimb'), ('right+80 down', 'teleport'), ('down+60 down', 'dig'), ('down+60 down', 'sweetscent')]):
        k = i % 4 if i < 12 else i - 12
        a(Play('x-mon-' + mv, 'Pokemon: field move ' + mv + ' from the party menu', MENU + ' icon:mon+700 ' + slot + '+80 a+250 left+80 '
               + rep('down+60', k) + ' a+500 a+400 a+400 a+400 b+300 b+300 b+300', []))
    a(Play('x-bag-pockets', 'Bag: every pocket, the first item', MENU + ' icon:bag+700 ' + rep('a+250 b+200 right+200', 8) + ' b+250', ['BagApp_*']))
    a(Play('x-bag-toss', 'Bag: toss an item', MENU + ' icon:bag+700 a+250 down+60 down+60 a+250 up+60 a+250 a+250 a+250 b+250 b+250', ['BagApp_*']))
    a(Play('x-bag-key', 'Bag: key items, register', MENU + ' icon:bag+700 ' + rep('right+200', 7) + ' a+250 down+60 a+250 b+250 b+250', ['BagApp_*']))
    a(Play('x-gear', 'Pokegear: the cards', MENU + ' icon:gear+700 a+300 right+200 a+300 b+200 b+200 left+200 a+300 b+200 b+300', ['ov101_*']))
    a(Play('x-save', 'Save', MENU + ' icon:save+500 a+300 a+500 a+500 b+200', ['TouchSaveApp_*']))
    a(Play('x-opt', 'Options: every option', MENU + ' icon:opt+700 ' + rep('down+60 right+60 right+60', 7) + ' a+200 b+250 b+250', ['OptionsApp_*']))
    # ---- the PC (Cherrygrove Pokemon Center: the PC's tile 4,8, stand below it facing north), the clerk, the nurse
    # the game's own script opens the PC (BWPORT_HG_SCRIPT: script 2010, the Pokemon Center PC's script, started on the field after the
    # warp; route_gen4.c Pr4_ScriptHook): the boot message, the first menu item, the menu message, then the storage menu (a 2 x 3 grid:
    # deposit, withdraw, move Pokemon, move items, see ya): the first A at the menu picks the highlighted one
    PC = dict(warp=(69, 4, 9), face=0, script=2010)
    pcopen = 'wait+300 a+250 a+250 a+250 '
    dep, wd, mv, items = 'a+300 ', 'right+100 a+300 ', 'down+100 a+300 ', 'down+100 right+100 a+300 '
    a(Play('pc-open', 'PC box: open in deposit mode, leave', pcopen + dep + 'wait+700 b+300 a+300 wait+500', ['ov14_*'], **PC))
    a(Play('pc-boxes', 'PC box: scroll the boxes L / R', pcopen + wd + 'wait+700 r+200 r+200 l+200 l+200 l+200 b+300 a+300', ['ov14_*'], **PC))
    a(Play('pc-withdraw', 'PC box: withdraw a Pokemon to the party', pcopen + wd + 'wait+700 a+300 a+300 a+400 b+300 b+400', ['ov14_*'], **PC))
    a(Play('pc-deposit', 'PC box: deposit a party Pokemon', pcopen + dep + 'wait+700 a+300 a+300 a+400 b+300 b+400', ['ov14_*'], **PC))
    a(Play('pc-move', 'PC box: move a Pokemon between boxes', pcopen + mv + 'wait+700 a+300 right+100 a+300 a+400 b+300 b+400', ['ov14_*'], **PC))
    a(Play('pc-release', 'PC box: release, cancel', pcopen + wd + 'wait+700 a+300 down+60 down+60 down+60 a+300 b+300 b+300 b+400', ['ov14_*'], **PC))
    a(Play('pc-mark', 'PC box: mark a Pokemon', pcopen + wd + 'wait+700 a+300 down+60 down+60 a+300 down+60 a+300 b+300 b+300 b+400', ['ov14_*'], **PC))
    a(Play('pc-summary', 'PC box: summary of a boxed Pokemon', pcopen + wd + 'wait+700 a+300 down+60 a+400 right+150 b+300 b+300 b+400', ['ov14_*'], **PC))
    a(Play('pc-items', 'PC box: item give / take in the box (move items)', pcopen + items + 'wait+700 a+300 a+300 a+300 b+300 b+400', ['ov14_*'], **PC))
    a(Play('pc-wallpaper', 'PC box: the box menu, wallpaper', pcopen + wd + 'wait+700 up+100 a+300 down+60 a+300 a+300 a+300 b+300 b+400', ['ov14_*'], **PC))
    a(Play('pc-name', 'PC box: the box menu, box name', pcopen + wd + 'wait+700 up+100 a+300 down+60 down+60 a+500 a+300 b+300 b+400', ['ov14_*'], **PC))
    # the egg (the Violet Mart's aide gave it; hg-egg stands at 6,9 in the Mart): the cheat `egg` makes it hatch with the next step
    # (cycles 0, the day care's step counter at the end of a cycle); the walk, the script's text, the hatch app (overlay 95), the
    # nickname question (B = no) and back to the field
    a(Play('egg-hatch', 'Egg: one step from hatching, the hatch app, the nickname screen', 'wait+200 left*20+60 right*20+60 ' + rep('a+200', 14) + ' b+300 ' + rep('a+200', 4) + ' wait+300',
           ['ov95_*'], save='hg-egg', cheat='egg'))
    a(Play('pc-exit', 'PC box: exit, the menu again, see ya', pcopen + wd + 'wait+700 b+300 a+300 wait+400 down+100 right+100 down+100 a+300 wait+300', ['ov14_*'], **PC))
    a(Play('mart-buy', 'Mart: buy', 'wait+300 a+250 a+250 a+300 a+300 up+60 a+250 a+300 a+300 b+300 b+300', [], warp=(68, 4, 6), face=2))
    a(Play('mart-sell', 'Mart: sell', 'wait+300 a+250 a+250 down+60 a+300 a+300 up+60 a+250 a+300 a+300 b+300 b+300', [], warp=(68, 4, 6), face=2))
    a(Play('center-heal', 'Pokemon Center: heal', 'wait+300 ' + rep('a+150', 10) + ' wait+400', [], warp=(69, 8, 13), face=0))
    # ---- field moves and key items (the object's script asks the question: A at the tree, the rock, the boulder)
    a(Play('field-cut', 'Cut: the Route 30 tree', 'wait+200 ' + rep('a+250', 8), [], warp=(34, 559, 296), face=0))
    a(Play('field-rocksmash', 'Rock Smash: the Route 32 rock', 'wait+200 ' + rep('a+250', 8), [], warp=(36, 471, 440), face=0))
    a(Play('field-strength', 'Strength: the Dark Cave boulder', 'wait+200 ' + rep('a+250', 6) + ' up*16+40 up*16+40 up*16+40', [], warp=(176, 28, 21), face=0))
    a(Play('field-flash', 'Flash: the Dark Cave from the party menu', MENU + ' icon:mon+700 right+80 a+250 left+80 down+60 down+60 down+60 a+500 a+400 a+400', [], warp=(176, 28, 21), face=0))
    a(Play('field-bicycle', 'Bicycle: use the key item, ride, walk', MENU + ' icon:bag+700 ' + rep('right+200', 7) + ' a+250 a+300 a+300 wait+200 up*16+30 up*16+30 right*16+30 right*16+30', [], ))
    a(Play('field-registered', 'Registered key item: Y', MENU + ' icon:bag+700 ' + rep('right+200', 7) + ' a+250 down+60 a+250 b+250 b+250 b+250 y+250 a+300 a+300', []))
    P += plays2()
    P += plays3()
    P += plays4()
    P += plays5()
    return P


def plays2():
    """the second sweep (hgx1): the facilities the first 47 plays never open: the Battle Frontier's five reception desks, the Pokeathlon
    Dome, the Safari Zone and Bug-Catching Contest gates, the Pokemon Center's link receptions (colosseum / trade / union: no peer
    offline), the Union Room, the Global Terminal, Pal Park, the Game Corner.
    Two ways in, both the game's own: a BG event's script id (the desk's counter: BWPORT_HG_SCRIPT, the id read from the zone events of
    the ROM, tools/hg_sweep.rom_events; the player stands on the map's first warp tile) or A at a person from the tile next to them
    (x, z of the person from the same events; face 0 north 1 south 2 west 3 east). An A mash answers every question with its first
    choice; a facility whose party check fails prints its refusal and the play is `ok` (reached says whether the app opened)."""
    P = []
    a = P.append
    mash = lambda n, w=180: rep('a+%d' % w, n)
    # ---- the Battle Frontier: the desk's counter script (BG event, ids 10450-10455) and the clerk behind it
    FR = {'tower': (265, 15, 19, 10450, 15, 6), 'factory': (275, 1, 7, 10452, 21, 7), 'hall': (276, 25, 9, 10453, 7, 9),
          'castle': (277, 21, 9, 10454, 6, 9), 'arcade': (278, 1, 6, 10455, 14, 6)}
    for k, (m, sx, sz, sid, cx, cz) in FR.items():
        a(Play('fr-' + k, 'Battle ' + k.capitalize() + ': the desk script, answers by A', 'wait+300 ' + mash(30), [], warp=(m, sx, sz), face=0, script=sid))
        a(Play('fr-' + k + '-clerk', 'Battle ' + k.capitalize() + ': A at the clerk', 'wait+200 ' + mash(30), [], warp=(m, cx, cz), face=2 if k in ('hall', 'castle') else 0))
    # ---- the Pokeathlon Dome: the 1F reception counters, the 2F entrance clerks
    a(Play('pa-reception', 'Pokeathlon Dome: the 1F reception', 'wait+200 ' + mash(30), [], warp=(281, 23, 9), face=0))
    a(Play('pa-reception2', 'Pokeathlon Dome: the 1F second desk', 'wait+200 ' + mash(30), [], warp=(281, 11, 9), face=0))
    # the 1F reception's team select (rp18): a Pokemon icon must be DRAGGED to each of the 3 slots (the icons sit at DS (18|43|68, 45), the
    # slots at (212, 48|87|127)); the first touch after the screen opens is lost, so a tap on an empty spot comes first; then A answers
    # "Are these three OK?" and the course's first event starts (pa-speed: the desk's first menu item = Speed Course; the others: the
    # course list's d-pad moves, see below)
    DRAG = 'stylus:128,120+160 sdrag:18,45,212,48*40+200 sdrag:43,45,212,87*40+200 sdrag:68,45,212,127*40+200 a+300 wait+1500'
    a(Play('pa-speed', 'Pokeathlon: Speed Course, 3 icons dragged, the first event', 'wait+200 ' + rep('a+180', 8) + ' wait+600 ' + DRAG, [], warp=(281, 23, 9), face=0))
    # the desk's course list is a 2-column grid on the touch screen (Speed Power / Skill Stamina / Jump Exit): the d-pad moves the cursor
    # after the question text has finished (wait+300), A picks, A answers the yes/no
    for c, nm, mv in [('power', 'Power', 'right+40'), ('skill', 'Skill', 'down+40'), ('stamina', 'Stamina', 'down+40 right+40'), ('jump', 'Jump', 'down+40 down+40')]:
        a(Play('pa-' + c, 'Pokeathlon: %s Course, 3 icons dragged, the first event' % nm,
               'wait+200 a+170 wait+300 ' + mv + ' wait+30 a+170 a+170 ' + rep('a+180', 5) + ' wait+600 ' + DRAG, [], warp=(281, 23, 9), face=0))
    a(Play('pa-2f', 'Pokeathlon Dome: the 2F clerk', 'wait+200 ' + mash(30), [], warp=(282, 26, 13), face=0))
    # ---- Safari Zone (the entrance interior's clerk, then the walk in) and the Bug-Catching Contest (the gatehouse's clerk, the park)
    a(Play('safari-gate', 'Safari Zone: the clerk, pay, enter, walk', 'wait+200 ' + mash(20) + ' wait+300 ' + rep('up*16+30 right*16+30', 8), [], warp=(173, 10, 8), face=0))
    a(Play('safari-walk', 'Safari Zone: walk in the grass of area 1', 'wait+200 ' + rep('up*16+30 left*16+30 down*16+30 right*16+30', 8), [], warp=(343, 20, 20), face=0))
    a(Play('bug-gate', 'Bug-Catching Contest: the National Park gatehouse clerk', 'wait+200 ' + mash(24), [], warp=(104, 5, 5), face=0))
    a(Play('bug-park', 'Bug-Catching Contest: walk in the contest park', 'wait+200 ' + rep('up*16+30 left*16+30 down*16+30 right*16+30', 8), [], warp=(487, 40, 86), face=0))
    # ---- the link receptions of the Pokemon Center 2F (no peer: the connect fails), the Union Room, the Global Terminal, Pal Park
    for k, x in (('colosseum', 4), ('trade', 8), ('union', 12)):
        a(Play('link-' + k, 'Pokemon Center 2F: the ' + k + ' reception, offline', 'wait+200 ' + mash(30), [], warp=(408, x, 5), face=0))
    a(Play('link-union-room', 'Union Room: A at a person', 'wait+200 ' + mash(24), [], warp=(2, 3, 4), face=0))
    a(Play('link-terminal', 'Global Terminal: the globe', 'wait+300 ' + mash(20), [], warp=(207, 13, 18), face=0, script=2015))
    a(Play('link-terminal-enter', 'Global Terminal: the entrance script', 'wait+300 ' + mash(20), [], warp=(207, 13, 18), face=0, script=2046))
    a(Play('palpark', 'Pal Park: the clerk', 'wait+200 ' + mash(24), [], warp=(109, 28, 49), face=0))
    a(Play('trade-house', 'Violet City: the in-game trade', 'wait+200 ' + mash(24), [], warp=(162, 6, 6), face=0))
    a(Play('gamecorner', 'Goldenrod Game Corner: the counter, the machines', 'wait+200 ' + mash(24), [], warp=(536, 7, 8), face=0))
    # Not done: Pokewalker (overlay 112) is the title's main menu (main_menu.c, ov112_App_MainMenu_SelectOption_ConnectToPokewalker),
    # reached with `reload=` keys (Play.reload replaces hg_sweep.RELOAD) but the menu's timing is not measured: a first try
    # ('start@f200 a@f275' + downs, no warp) ended `no-field` (no field frame, so no END line): look at its shots first.
    return P


def plays3():
    """pl1 (11-27): plays for the typed PC C of hgss-port 151a7e5df (int19) that no earlier play ran. Each `need` list is the proof: on the coverage
    build `reached yes` says the function ran. Not reachable offline / not found yet (see docs/hgss.md "App sweep 3"): ov74_02228D20 (the Ranger link
    app: the main menu draws its button only from a wireless beacon), FadeFunc_02 (fade type 2: the Unown Report's sub screen, the accessory
    portrait), ov02_0224D488 (the Waterfall climb: needs the surf state), ov74_02235708 / ov74_022360B0 / ov74_02236128 (Mystery Gift's Wonder Card
    view and the save after a gift: the app crashes first), the 10 ov96 functions after the team reveal."""
    P = []
    a = P.append
    mash = lambda n, w=60: rep('a+%d' % w, n)
    # a played trainer battle: the first trainer south-west of the Route 30 corridor (the save is after the lab: the trainers are active), A at him from the tile south of him
    # (his party has more than one Pokemon: the AI's switch checks run every turn), then A through the whole battle: ov12_0225A07C is the trainer slide-in,
    # ov10_0221F7F0 one of the AI's switch rules. The test cheats of the sweep's runs win the battle.
    a(Play('trainer-r30', 'Route 30: A at a trainer, a whole battle played (trainer AI, trainer slide-in)', 'wait+100 ' + mash(100), ['ov12_0225A07C', 'ov10_0221F7F0'],
           save='hg-r30n', warp=(34, 552, 326), face=0))
    # the Pokeathlon team select by the d-pad instead of the stylus: the cursor navigation (sub_02095BF0) moves between the party and the slots
    PRE = 'wait+200 ' + rep('a+180', 8) + ' wait+600 '
    a(Play('pa-pad', 'Pokeathlon: Speed Course team select by the d-pad (cursor navigation)', PRE + 'right+80 left+80 down+80 up+80 right+60 right+60 a+200 down+60 a+200 left+60 a+200 wait+600',
           ['sub_02095BF0'], warp=(281, 23, 9), face=0))
    # the course's later stages: the first screen after the team drag (overlay 98) runs ~4600 frames, then its cleanup and the next stage start
    DRAG = 'stylus:128,120+160 sdrag:18,45,212,48*40+200 sdrag:43,45,212,87*40+200 sdrag:68,45,212,127*40+200 a+300 wait+1500'
    a(Play('pa-later', 'Pokeathlon: Speed Course past the first screen (later stages)', PRE + DRAG + ' ' + rep('a+70 stylus:128,96+40 stylus:225,183+40 left*20+20 right*20+20', 90),
           ['ov96_021F8448'], warp=(281, 23, 9), face=0))
    # the Safari Zone decoration app: the game's own global script 8800 (ScrCmd_717), started on a map of the Safari Zone. The A at frame 2008 (the script is
    # waiting for it from ~1900) opens the app 36 frames later: the sweep's coverage file is dumped every 256 frames by the field hook only, the dump at f2048
    # is the last one before the app's crash, so the timing is the proof for ov02_0224E828 / ov02_0224EB48 (SafariDecoration_CreateArgs).
    a(Play('safari-deco', 'Safari Zone: the decoration app (the args of the placement, the app)', 'wait+408 ' + rep('a+150', 3), ['ov02_0224E828', 'ov02_0224EB48'],
           warp=(343, 20, 20), face=0, script=8800, tail=100))
    # the title's main menu (reload= keys replace the sweep's Continue keys): Continue is the first button, Pokewalker, Mystery Gift (once the old researcher's
    # script has set it and the Pokedex is on), the Ranger link (only after a wireless beacon). The first D-pad press of the menu wakes the cursor,
    # so Pokewalker is two presses and Mystery Gift three. Back out and Continue to reach the field (the END marker is a field frame).
    BACK = ' b+200 b+200 b+200 up+100 up+100 up+100 up+100 a+300 wait+500'
    MENU = 'start@f200 a@f275 start@f350 a@f425 down@f580 down@f640 %s a@f%d'
    a(Play('menu-mgift', 'Title main menu: Mystery Gift', 'wait+400 ' + rep('a+100', 3) + ' down+100 a+100' + BACK, [], save='hg-r30n',
           reload=MENU % ('down@f700', 760), title_end=True))   # the app returns to the title at ~f2920 (no Wonder Card source offline): rp26
    a(Play('menu-pokewalker', 'Title main menu: Connect to Pokewalker', 'wait+400 ' + rep('a+100', 3) + BACK, [], save='hg-r30n', reload=MENU % ('', 700), title_end=True))   # ov112 runs ~2600 frames, then the game is back on the title (f3328): rp26
    return P


def plays4():
    """pl2 (11-28): Pokeathlon events of slots 3, 4 and 5 and the Battle Hall app (see docs/hgss.md "App sweep 4")."""
    P = []
    a = P.append
    DRAG = 'stylus:128,120+160 sdrag:18,45,212,48*40+200 sdrag:43,45,212,87*40+200 sdrag:68,45,212,127*40+200 a+300 wait+1500'
    # the desk's course list (d-pad moves, see plays2): the course picked, then the 3 icons dragged
    COURSE = {'speed': '', 'power': 'right+40', 'skill': 'down+40', 'stamina': 'down+40 right+40', 'jump': 'down+40 down+40'}
    # power: event 3 first (need: its lane sprites, then the stylus hit test once a tap lands); jump: event 5 first (its race tables), then event 4
    # (its frame sprites; the stylus drags of a unit to a goal are not written yet: ov96_0220DAA0 / ov96_0220D910)
    # rp34 (11-28): ov96_021F6524 / ov96_0220D910 run (5397 / 4 hits under gdb) but the -O2 coverage exe inlines them (no flag set): the jump need is the
    # two event-4 functions that stay out of line (ov96_0220DAA0 the goal hit test, ov96_0221075C the event's frame update)
    NEED = {'power': ['ov96_02209F8C'], 'jump': ['ov96_0220DAA0', 'ov96_0221075C']}
    # jump: event 5's taps until event 4 is up (~f15700, rp32), then every one of the 12 units of the board (4 columns x 3 lanes) is dragged from its
    # spot out of the field (lane 1 up, lane 2 left / right, lane 3 down: ov96_0220D8C4 sees an edge = goal, ov96_0220D910 resets the unit 90 frames later)
    EV5 = rep('a+70 stylus:128,96+40 stylus:225,183+40 left*20+20 right*20+20', 47)
    EV4 = ' '.join('sdrag:%d,%d,%d,%d*30+100' % (x, y, ex, ey) for x, y, ex, ey in (
        (39, 51, 39, 2), (109, 51, 109, 2), (155, 51, 155, 2), (209, 51, 209, 2),
        (39, 87, 2, 87), (109, 87, 2, 87), (155, 87, 253, 87), (209, 87, 253, 87),
        (39, 150, 39, 190), (109, 150, 109, 190), (155, 150, 155, 190), (209, 150, 209, 190))) + ' wait+300'
    for c in ('power', 'jump'):
        a(Play('pa-ev-' + c, 'Pokeathlon: %s Course, events explored' % c,
               'wait+200 a+170 wait+300 ' + COURSE[c] + ' wait+30 a+170 a+170 ' + rep('a+180', 5) + ' wait+600 ' + DRAG + ' ' +
               (EV5 + ' wait+40 ' + EV4 if c == 'jump' else rep('a+70 stylus:128,96+40 stylus:225,183+40 left*20+20 right*20+20', 60)),
               NEED[c], warp=(281, 23, 9), face=0))
    return P


def plays5():
    """pl3 (11-28): plays that open the overlays the offline-code class scan flags (raw DS offsets): EasyChat (ov102), the scratch-off cards (ov87),
    the Pokeathlon Dome's four B1F record displays (ov99), the Battle Frontier's facilities. The `ovl=` of the run's SCREEN lines is the proof (screens.txt)."""
    P = []
    a = P.append
    mash = lambda n, w=60: rep('a+%d' % w, n)
    # Violet City's Pokemon Center 1F: A at the instructor from the tile south of him (his script asks for easy-chat words twice: EasyChat_LaunchApp, ov102)
    a(Play('ec-violet', 'Violet Pokemon Center: the instructor, the easy chat app (ov102)', 'wait+200 ' + mash(14, 90) + ' wait+300 ' + 'a+120 down+60 a+120 right+60 a+120 start+120 ' + mash(10, 90),
           [], warp=(158, 12, 12), face=0))
    # the game's own std script 10490 (std_scratch_card): the scratch-off app (ov87), then the prize messages
    a(Play('scratch-card', 'Scratch-off cards: the std script (ov87)', 'wait+300 ' + mash(12, 90) + ' sdrag:60,60,200,60*40+100 sdrag:60,100,200,100*40+100 ' + mash(12, 90),
           [], warp=(69, 4, 9), face=0, script=10490))
    # the Pokeathlon Dome's B1F rooms: the BG event of a display (A from the tile south of it, facing north) opens one of ScrCmd_712's apps (ov99)
    # (room 3, ScrCmd_712 3, the statue's app: not reached yet, the Dome keeper's scene script takes the first A's and the walk north leaves the statue's tile)
    for i, (m, x, z) in enumerate([(284, 7, 9), (285, 7, 10), (286, 7, 12)]):
        a(Play('pa-room%d' % i, 'Pokeathlon Dome B1F room %d: the display app (ov99)' % i, 'wait+200 ' + mash(8, 90) + ' wait+300 ' + mash(8, 120) + ' b+100 b+100',
               [], warp=(m, x, z), face=0))
    # Surf (sf1 11-28, F:surf SIGSEGV ~8 frames onto the water: the reflection billboard manager's init read a NULL source billboard, ov01_021FDEAC / 021FDD94):
    # Route 35's pond from its west shore tile, facing the water; the cheat party's Mew has Surf, the badges are cheated. A answers the surf prompt, then 3 steps west on the water.
    a(Play('field-surf', 'Surf: the Route 35 pond (the reflection billboard manager, ov01_021FDEAC)', 'wait+200 ' + rep('a+250', 6) + ' left*16+40 left*16+40 left*16+40 wait+300',
           ['ov01_021FDD94'], warp=(39, 371, 292), face=2))
    # not reached yet: the scratch-off app needs battle points (the script's CheckBattlePoints; the sweep's cheats give none), the Battle Hall / Castle apps
    # (ov82 / ov83) need the challenge past the party select (the clerk's party menu opens, an A there opens the summary instead of picking: docs/hgss.md "App sweep 5")
    return P
PLAYS = None


def pick(spec):
    allp = plays()
    if spec == 'all':
        return allp
    out = []
    for part in spec.split(','):
        out += [p for p in allp if p.id == part or p.id.startswith(part)]
    return list(dict.fromkeys(out))


def shard(ps, spec):
    """Every N-th play from the I-th of the selection (`I/N`, 1-based); the whole selection without a spec."""
    if not spec:
        return ps
    m = re.fullmatch(r'(\d+)/(\d+)', spec)
    if not m or not 1 <= int(m.group(1)) <= int(m.group(2)):
        sys.exit(f'hg_app_sweep: --shard {spec}: want I/N with 1 <= I <= N')
    return ps[int(m.group(1)) - 1::int(m.group(2))]


HEAD = ['id', 'name', 'verdict', 'frame', 'top', 'bt_id', 'reached', 'missing', 'wall_s', 'last_screen']
_NAMES = {}


def screen_names(exe):
    """the exe's function names for the SCREEN lines' addresses (nm, once a run)"""
    if exe not in _NAMES:
        try:
            _NAMES[exe] = screen_at.Names.from_exe(exe)
        except OSError:
            _NAMES[exe] = None
    return _NAMES[exe]


HITS = []   # ids of the plays answered by the result cache
CACHEABLE = ('ok', 'unreached', 'crash', 'heap', 'stub')   # not hang / harness / no-field / timeout: those depend on the machine's load
RUNNER_FILES = ('hg_app_sweep.py', 'sweep_wall.py', 'hg_sweep.py', 'port_run.py', 'play_pin.py', 'screen_at.py')


def cache_key(a, p, env):
    """The result-cache key of one play: the exe's content (a coverage or heapcheck build is another exe), the play definition, the save's
    content, the game ROMs' size+mtime, every BWPORT_* of its environment (but the per-slot paths), the frame-skip / shots options and the
    runner code. None = do not cache."""
    es = sweepcache.file_sha(os.path.join(REPO, a.build, 'bwport'))
    if not es or getattr(a, "no_cache", False) or os.environ.get('BWPORT_SWEEP_NOCACHE'):
        return None
    tools = os.path.dirname(os.path.abspath(__file__))
    saves = os.environ.get('BWPORT_SAVES') or os.path.join(os.path.expanduser('~'), 'saves')
    roms = [(f, os.stat(os.path.join(REPO, 'orig', f)).st_size, os.stat(os.path.join(REPO, 'orig', f)).st_mtime_ns)
            for f in sorted(os.listdir(os.path.join(REPO, 'orig'))) if f.endswith('.nds')] if os.path.isdir(os.path.join(REPO, 'orig')) else []
    envk = {k: v for k, v in env.items() if k.startswith('BWPORT_') and k not in ('BWPORT_BUILD', 'BWPORT_HG_COV', 'BWPORT_HG_WARP_LOG')}
    return sweepcache.key('hg_app_sweep', es, vars(p), sweepcache.file_sha(os.path.join(saves, p.save + '.bin')), roms, envk, a.skip, a.shots,
                          [sweepcache.file_sha(os.path.join(tools, f)) for f in RUNNER_FILES])


def run_play(a, p, slot, syms):
    d = os.path.join(a.out, 'plays', p.id)
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d)
    run_dir = os.path.join(a.out, 'run', f'w{slot}')
    out_dir = os.path.join(run_dir, 'out')
    env = dict(os.environ, BWPORT_BUILD=a.build, BWPORT_HG_COV=os.path.join(run_dir, 'cov.bin'), PYTHONDONTWRITEBYTECODE='1',
               BWPORT_HG_WARP_LOG=os.path.join(d, 'warp.txt'), BWPORT_KEYS=(a.reload if p.reload is None else p.reload) + ' ' + p.keys)
    w = p.warp or (-1, 0, 0)
    env['BWPORT_HG_WARP'] = f'{w[0]}:{w[1]}:{w[2]}:{p.end}'
    if p.cheat:
        env['BWPORT_HG_CHEAT'] = p.cheat
    if p.face is not None:
        env['BWPORT_HG_WARP_DIR'] = str(p.face)
    if p.script is not None:
        env['BWPORT_HG_SCRIPT'] = f'{p.script}:{START}'
    env.update(p.env)
    cmd = ['python3', os.path.join(REPO, 'tools/port_run.py'), '--game', p.game, '--no-build', '--save', p.save,
           '--dir', run_dir, '--out', out_dir, '-t', sweep_wall.NO_WALL_CAP, '--frames', str(p.end + sweep_wall.END_SLACK),
           '--shots', str(a.shots), '--hang', '30', '--hang-stop',
           '--skip', str(a.skip)]
    ck = cache_key(a, p, env)
    meta = sweepcache.get(ck, d) if ck else None
    if meta:
        HITS.append(p.id)
        row = meta['row']
        row[2], row[8] = session_verdict(p.id, row[2]), '0'
        return row, meta['text']
    t0 = time.time()
    r = subprocess.run(['nice', '-n', '10'] + cmd, env=env, capture_output=True, text=True, cwd=REPO)
    wall = time.time() - t0
    open(os.path.join(d, 'run.txt'), 'w').write('\n'.join((r.stdout + r.stderr).splitlines()[-20:]) + '\n')
    line = (r.stdout.strip().splitlines() or ['?'])[-1]
    try:
        line = sweep_wall.verdict_line(r, out_dir)
    except OSError:
        pass
    try:
        log = open(os.path.join(out_dir, 'log.txt'), errors='replace').read()
    except OSError:
        log = r.stdout + r.stderr
    # where the game was: the SCREEN lines of the log (the timeline in plays/ID/screens.txt, the last one in the row: a crash row
    # says which screen it was on)
    screens = screen_at.parse(log)
    names = screen_names(os.path.join(REPO, a.build, 'bwport')) if screens else None
    if screens:
        open(os.path.join(d, 'screens.txt'), 'w').write('\n'.join(screen_at.show(s, names) for s in screens) + '\n')
    last_screen = screen_at.short(screens[-1], names) if screens else ''
    warp = open(os.path.join(d, 'warp.txt')).read() if os.path.exists(os.path.join(d, 'warp.txt')) else ''
    m = re.search(r'frame (\d+)', line)
    frame = m.group(1) if m else ''
    top = text = bid = ''
    if line.startswith('heapcheck:'):
        verdict = 'heap'
        mo = re.search(r'heap (?:overrun|misuse)( after \S+| \(ow\wer [^)]*\))', line)
        top = 'heap overrun' + (mo.group(1) if mo else '')
        text = line
        bid = hashlib.sha1(top.encode()).hexdigest()[:8]
    elif line.startswith('crash'):
        verdict = 'crash'
        top, text, bid = H.crash_info(log)
    elif line.startswith('hang'):
        verdict = 'hang'
        top, text, bid = sweep_wall.frozen_top(log)
    elif line.startswith('harness'):   # port_run itself died (sweep_wall.verdict_line): not a game finding
        verdict, top, text = 'harness', line[:100], line
    elif line.startswith('stub'):
        verdict = 'stub'
        top = line.split()[1]
        text = line
    elif re.search(r'^end \d+', warp, re.M):
        verdict = 'ok'
        frame = re.search(r'^end (\d+)', warp, re.M).group(1)
    elif not warp:
        verdict = 'ok' if p.title_end else 'no-field'
    else:
        verdict = 'timeout'
    funcs = syms.funcs(os.path.join(run_dir, 'cov.bin')) if syms else None
    if funcs is not None:
        with gzip.open(os.path.join(d, 'cov.txt.gz'), 'wt') as f:
            f.writelines(n + '\n' for n in sorted(funcs))
    miss = p.reached(funcs) if funcs is not None and p.need else []
    reached = '?' if funcs is None or not p.need else ('no' if miss else 'yes')
    if verdict == 'ok' and reached == 'no':
        verdict = 'unreached'
    if verdict in ('crash', 'hang', 'stub', 'heap'):
        with gzip.open(os.path.join(d, 'log.txt.gz'), 'wt') as f:
            f.write(log)
        open(os.path.join(d, 'bt.txt'), 'w').write(line + '\n' + text + '\n')
    for png in sorted(os.listdir(os.path.join(out_dir, 'shots'))) if os.path.isdir(os.path.join(out_dir, 'shots')) else []:
        os.makedirs(os.path.join(d, 'shots'), exist_ok=True)
        shutil.copy(os.path.join(out_dir, 'shots', png), os.path.join(d, 'shots', png))
    if os.path.exists(os.path.join(out_dir, 'final.png')):
        shutil.copy(os.path.join(out_dir, 'final.png'), os.path.join(d, 'final.png'))
    if os.path.exists(os.path.join(run_dir, 'cov.bin')):
        os.remove(os.path.join(run_dir, 'cov.bin'))
    shutil.rmtree(out_dir, ignore_errors=True)
    row = [p.id, p.name, verdict, frame, top, bid, reached, ','.join(miss), f'{wall:.0f}', last_screen]
    if ck and verdict in CACHEABLE:
        sweepcache.put(ck, d, {'row': row, 'text': text})
    row[2] = session_verdict(p.id, verdict)
    return row, text


def rescore(a):
    path = os.path.join(a.out, 'sweep.tsv')
    rows = [l.rstrip('\n').split('\t') for l in open(path)]
    byid = {p.id: p for p in plays()}
    for r in rows[1:]:
        cov = os.path.join(a.out, 'plays', r[0], 'cov.txt.gz')
        if r[0] not in byid or not os.path.exists(cov):
            continue
        funcs = set(gzip.open(cov, 'rt').read().split())
        miss = byid[r[0]].reached(funcs) if byid[r[0]].need else []
        r[6] = '?' if not byid[r[0]].need else ('no' if miss else 'yes')
        r[7] = ','.join(miss)
        if r[2] in ('ok', 'unreached'):
            r[2] = 'unreached' if miss else 'ok'
    open(path, 'w').write('\n'.join('\t'.join(r) for r in rows) + '\n')


def merge(a):
    """The shards' --out dirs into a.out: their sweep.tsv rows (sorted by play id; a play in two shards: the later dir's row)
    and plays/ID dirs, then the summary a one-piece run writes."""
    rows = {}
    for d in a.merge:
        p = os.path.join(d, 'sweep.tsv')
        if os.path.exists(p):
            for l in list(open(p))[1:]:
                if l.strip():
                    rows[l.split('\t')[0]] = l if l.endswith('\n') else l + '\n'
        pd = os.path.join(d, 'plays')
        if os.path.isdir(pd) and os.path.abspath(pd) != os.path.join(a.out, 'plays'):
            shutil.copytree(pd, os.path.join(a.out, 'plays'), dirs_exist_ok=True)
    with open(os.path.join(a.out, 'sweep.tsv'), 'w') as f:
        f.write('\t'.join(HEAD) + '\n')
        f.writelines(rows[k] for k in sorted(rows))
    summarize(a)


def summarize(a):
    path = os.path.join(a.out, 'sweep.tsv')
    rows = [l.rstrip('\n').split('\t') for l in open(path)][1:] if os.path.exists(path) else []
    changed = False
    for r in rows:   # rows an older run wrote: a failure of a SESSION play is not a crash group
        v = session_verdict(r[0], r[2])
        changed, r[2] = changed or v != r[2], v
    if changed:
        with open(path, 'w') as f:
            f.write('\t'.join(HEAD) + '\n' + ''.join('\t'.join(r) + '\n' for r in rows))
    verdicts = collections.Counter(r[2] for r in rows)
    groups = collections.OrderedDict()
    for r in rows:
        if r[2] in ('crash', 'hang', 'stub', 'heap'):
            g = groups.setdefault((r[2], r[4]), {'plays': [], 'bt': ''})
            g['plays'].append(r[0])
            if not g['bt']:
                try:
                    g['bt'] = open(os.path.join(a.out, 'plays', r[0], 'bt.txt')).read().split('\n')[1]
                except (OSError, IndexError):
                    pass
    order = sorted(groups.items(), key=lambda kv: -len(kv[1]['plays']))
    with open(os.path.join(a.out, 'crash_groups.tsv'), 'w') as f:
        f.write('top_function\tfirst_play\tcount\tbacktrace\tsave\tkind\tall_plays\n')
        for (kind, top), g in order:
            f.write(f'{top}\t{g["plays"][0]}\t{len(g["plays"])}\t{g["bt"]}\t{a.save or ""}\t{kind}\t{",".join(g["plays"])}\n')
    reached = collections.Counter(r[6] for r in rows)
    lines = [f'hg_app_sweep: {len(rows)} plays, ' + ', '.join(f'{k} {v}' for k, v in verdicts.most_common())
             + '; reached ' + ', '.join(f'{k} {v}' for k, v in reached.most_common()), '',
             'play  verdict  reached  frame  top   (missing needs)']
    for r in rows:
        lines.append(f'{r[0]:18} {r[2]:10} {r[6]:3} {r[3]:>6}  {r[4]}' + (f'   missing: {r[7]}' if r[7] else '')
                     + (f'   [{SESSION[r[0]]}]' if r[2] in ('needs-session', 'known-bug') else '')
                     + (f'   screen: {r[9]}' if len(r) > 9 and r[9] and r[2] not in ('ok',) else ''))
    lines += ['', 'count  kind   top function   (first play)']
    for (kind, top), g in order:
        lines.append(f'{len(g["plays"]):5}  {kind:5}  {top}   ({g["plays"][0]}; {",".join(g["plays"][:12])})')
    open(os.path.join(a.out, 'summary.txt'), 'w').write('\n'.join(lines) + '\n')
    print('\n'.join(lines[:60]))


def slot_jobs(env=None):
    """-j default: the slot's CPU share ($NTR_SLOT_JOBS, set for every job on a queue slot), else 4 (a bad value: 4)."""
    try:
        return max(1, int((os.environ if env is None else env).get('NTR_SLOT_JOBS', '')))
    except ValueError:
        return 4


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--plays', default='all', help='all | ids or id prefixes: dex,x-,pc-,field-')
    ap.add_argument('--out')
    ap.add_argument('-j', type=int, default=None, help='parallel plays (default: $NTR_SLOT_JOBS, else 4)')
    ap.add_argument('--save', default=None, help="override every play's save (default: each play's, hg-r30c)")
    ap.add_argument('--game', choices=('heartgold', 'soulsilver'), default='heartgold',
                    help="soulsilver: every play runs SoulSilver from the save's ss- twin (hg-r30c -> ss-r30c)")
    ap.add_argument('--build', default='build/port/linux-hgss-cov')
    ap.add_argument('--skip', type=int, default=4, help="port_run's --skip (frame skip; 1 for screen checks)")
    ap.add_argument('--shots', type=float, default=0, help='a screenshot every N wall seconds (plays/ID/shots/SSs_fFRAME.png)')
    sweep_wall.ignore_t(ap)
    ap.add_argument('--reload', default=H.RELOAD)
    ap.add_argument('--heapcheck', nargs='?', const='1', default=None, metavar='LEVEL', help='BWPORT_HEAPCHECK=LEVEL (default 1)')
    ap.add_argument('--keys', help="one ad-hoc play (--plays ignored): the key language, e.g. 'x+80 icon:dex+500 a+200'")
    ap.add_argument('--warp', help='the ad-hoc play warps to MAP:X:Y (with --keys)')
    ap.add_argument('--face', type=int, help='the ad-hoc play faces 0 north 1 south 2 west 3 east after the warp')
    ap.add_argument('--script', type=int, help='the ad-hoc play starts this script id of the game after the warp (2010 = the PC)')
    ap.add_argument('--cheat', default=CHEAT_ALL, help='BWPORT_HG_CHEAT words of the ad-hoc play (default %(default)s)')
    ap.add_argument('--redo', action='store_true')
    ap.add_argument('--no-cache', action='store_true', help='play every play even when the result cache (tools/sweepcache.py) has it for this exe')
    ap.add_argument('--shard', metavar='I/N', help='run only plays I, I+N, I+2N, ... (1-based) of the selection: split one sweep over N slots, then --merge')
    ap.add_argument('--merge', nargs='+', metavar='DIR', help="join the sweep.tsv rows and plays/ of these --out dirs (shards) into --out and write the summary (no run)")
    ap.add_argument('--list', action='store_true')
    ap.add_argument('--summary', action='store_true')
    ap.add_argument('--rescore', action='store_true', help="recompute reached / unreached of the rows in DIR/sweep.tsv from the saved plays/ID/cov.txt.gz with the current `need` lists (no run)")
    a = ap.parse_args()
    a.j = a.j or slot_jobs()
    if a.list:
        for p in plays():
            print(f'{p.id:18} save {p.save} warp {p.warp} end {p.end} need {p.need}  {p.name}')
        return
    if not a.out:
        sys.exit('hg_app_sweep: --out DIR')
    a.out = os.path.abspath(a.out)
    if a.heapcheck is not None:
        os.environ['BWPORT_HEAPCHECK'] = a.heapcheck
    os.makedirs(os.path.join(a.out, 'plays'), exist_ok=True)
    if a.merge:
        merge(a)
        return
    if a.rescore:
        rescore(a)
    if a.summary or a.rescore:
        summarize(a)
        return
    path = os.path.join(a.out, 'sweep.tsv')
    done = {}
    if os.path.exists(path):
        for l in list(open(path))[1:]:
            done[l.split('\t')[0]] = l
    if a.keys:
        w = tuple(int(x) for x in a.warp.split(':')) if a.warp else None
        todo = [Play('adhoc', 'ad hoc', a.keys, warp=w, face=a.face, cheat=a.cheat, script=a.script)]
        a.redo = True
    else:
        todo = [p for p in shard(pick(a.plays), a.shard) if a.redo or p.id not in done]
    if a.game == 'soulsilver':
        for p in todo:
            p.game, p.save = 'soulsilver', re.sub(r'^hg-', 'ss-', p.save)
    if a.save:
        for p in todo:
            p.save = a.save
    done = {k: v for k, v in done.items() if k not in {p.id for p in todo}}
    with open(path, 'w') as f:
        f.write('\t'.join(HEAD) + '\n')
        f.writelines(done[k] for k in sorted(done))
    exe = os.path.join(REPO, a.build, 'bwport')
    syms = H.Symbols(exe, a.out)
    if syms.base is None:
        print(f'hg_app_sweep: {a.build} has no coverage (meson -Dhgss_cov=true): reached stays ?')
        syms = None
    slots = queue.Queue()
    for i in range(a.j):   # a.j is set right after parse_args
        slots.put(i)
    lock = threading.Lock()
    t0 = time.time()
    n = [0]

    def job(p):
        slot = slots.get()
        try:
            row, text = run_play(a, p, slot, syms)
        finally:
            slots.put(slot)
        with lock:
            with open(path, 'a') as f:
                f.write('\t'.join(map(str, row)) + '\n')
            n[0] += 1
            print(f'[{n[0]}/{len(todo)} {time.time() - t0:.0f}s] {p.id}: {row[2]} {row[3]} {row[4]} reached {row[6]}'
                  + (f' missing {row[7]}' if row[7] else ''), flush=True)

    with concurrent.futures.ThreadPoolExecutor(a.j) as ex:
        list(ex.map(job, todo))
    if HITS:
        print(f'hg_app_sweep: {len(HITS)} of {len(todo)} plays came from the result cache (same exe, play, save, env, runner; --no-cache plays them)')
    summarize(a)


if __name__ == '__main__':
    main()
