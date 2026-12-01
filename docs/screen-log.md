# The SCREEN log line: where the game is, without a screenshot

Every game of the port (Black, White, Black 2, White 2, Platinum, HeartGold, SoulSilver) prints one line to the run's log
(`log.txt`, stderr) at each V-blank where the game's place changed, and none otherwise (the V-blank wait only compares a
40-byte struct):

    SCREEN f=4210 game=hg ovl=12,60 app=+0x253f170/2 map=281 battle=0 menu=+0x2e1a80:57

- `f` the game's V-blank count (the frame numbers of BWPORT_KEYS, `--frames`, the shots' names).
- `game` hg, ss, pt, b, w, b2, w2.
- `ovl` the loaded overlays (port/src/ovl.c's table; the overlay of an app, the battle's, the field's).
- `app` Gen 4 (Platinum, HeartGold, SoulSilver): the newest live OverlayManager's / ApplicationManager's main function as an
  image offset `+0xOFF`, `/N` the depth of the stack (pokeheartgold-zzzscreen.patch, pokeplatinum-zzzscreen.patch: `_New` and
  `_Delete` tell port/src/screen_log.c). The Pokeathlon team select, a course menu, the bag are applications. Gen 5 has no
  such hook (the process manager is the matching C, which the port does not change): `app=-`, `ovl` tells the app.
- `map` the field's map id (Gen 4: the zone / map header; Gen 5: the zone) of the last field frame; `-` before the first one.
- `battle` 1 while the game's battle overlay is loaded.
- `menu` Gen 4 HeartGold/SoulSilver: the field's task function (`+0xOFF`) and, while the script engine runs, `:script id`.

`python3 tools/screen_at.py LOG` prints the timeline, `LOG FRAME` the line in force at a frame and when it changes next,
`LOG --last` the last one (where a crash was); `--exe build/port/<dir>/bwport` (default: the newest) turns `+0xOFF` into names
with nm. `tools/hg_app_sweep.py` keeps each play's timeline in `plays/ID/screens.txt` and the last screen in
`sweep.tsv`'s `last_screen` (and in summary.txt for a row that is not ok): a crash row says which screen it was on.

Rule: find where the game is with the SCREEN lines and screen_at.py; read an image only to see a layout or a coordinate.

BWPORT_SCREEN=0 turns the line off (default on). At most 20000 lines a run. The hook is host-side (port/src/screen_log.c,
called from run_frames.c's PORT_ExitFrame; ovl.c counts overlay loads); libntr is not touched.
