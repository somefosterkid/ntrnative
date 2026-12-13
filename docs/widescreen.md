# Widescreen (design and first prototype, 2026-11-30)

The goal: use the whole horizontal resolution of the screen the game runs on, not only 16:9: phones
(~20:9), ultrawide monitors (21:9, 32:9) and the usual 16:9 / 16:10, switchable, off by default. This is NOT the
single-screen mode (one picture made of both screens, FullDex's idea: docs/plan.md "Phase 3: polish"); that comes later
and can reuse the pieces here.

The DS draws 256 x 192 per screen. "Widescreen" here = the TOP screen (engine A with its 3D layer, the field and battle
view) drawn Wt x 192 DS pixels with Wt > 256, the extra columns showing more of the 3D world; the bottom (touch) screen
stays 256 x 192, centred under it, and the touch mapping is unchanged.

## How others do it (short survey)

- DS widescreen cheat codes (Action Replay, PRAGMA's 16:9 / 21:9 / 32:9 codes; also the 3DS "widescreen" codes): patch
  the game's projection so the 3D is squeezed horizontally into 256 px, and the emulator stretches the screen back. The
  2D (HUD, text) ends up stretched, and the game's own culling still works at 4:3, so objects pop in at the sides.
- WideMelon (a melonDS fork): widens the 3D render target and the projection so compatible games show more geometry at
  the sides; the 2D layers and the touch screen stay native. The closest to this design.
- FullDex (github.com/mamesj/fulldex, GPLv3, melonDS core plus per-game layouts): rearranges both screens into one
  16:9 picture by reading the game's state. That is the single-screen mode, not this.

We own the renderer and the geometry engine, so we can do what the cheat codes cannot: keep the game's projection and
matrices exactly as they are and move the CLIP planes instead. The middle 256 columns are the DS's picture, the extra
columns are what the DS would have clipped away.

## The generic layer (libntr, vcore, port/gpu): no game code

1. Setting. `sim_config.ini Widescreen=off|full|16:9|16:10|21:9|<aspect>` (default off), `BWPORT_WIDESCREEN` the same
   (libntr sim_config.c ParseWidescreen). `SIM_WideTopWidth()` (sim_main.cpp) turns it into the top screen's width in DS
   pixels, even, 256..688: `full` takes the window's screens area (the vertical layout: top aspect = 2 x area width /
   height, from the last frame's layout); the aspect is capped at the game's limit (`SIM_SetWideMax`, see the table;
   `BWPORT_WIDESCREEN_MAX` overrides; default 32:9), and what the cap leaves of a wider window is pillarboxed by the
   layout (the picture is fitted keeping its aspect). Off: 256, every path below is skipped. Every layout takes it
   (`full`: `SimLayout_WideFor` sizes Wt for the layout's own area; side by side and big top draw the top quad wider).
   Per orientation (2026-12-03): on the phones (touch mode) an upright window takes `WidescreenPortrait=` (the settings'
   "widescreenp"; the same values) and a landscape one `Widescreen=` ("widescreen"); an ini without WidescreenPortrait starts
   it as Widescreen, and BWPORT_WIDESCREEN sets both. Which one counts is the last frame's window (`sWidePort`, as `full`'s
   area), so a turn changes the picture's width as a layout change does: the first layout after the turn has the picture
   drawn before it, at its width, in a box of that width, then the next frame the new width (no stretched frame: part wide).
   Upright `full` is 256 on a phone in both upright layouts (the room is narrower than 4:3; the upright menu's note says so).
   cfgscript `widep=` sets the upright one. Android's second display (DualScreen, a TV) showing the top screen: that
   display's own orientation counts (SIM_Dual_Landscape: its surface turned by the placement's rotation), so a landscape TV
   takes Widescreen whichever way the phone is held (2026-12-04; Full there still sizes from the phone's window area).
2. The 3D: clip x at |x| <= w * Wt / 256 instead of |x| <= w (vcore p14_polygon.c `vc_p14_clip_wide`, the x planes'
   distances times 256). Nothing else in the geometry changes: matrices, the projection, lighting, the y and z planes,
   depth, w-buffer, fog. A vertex inside the DS's view lands on exactly the DS's position; the wider polygons run on
   into the side columns. Positions at N x get + E N (E = (Wt - 256) / 2; p21 `vertex_pos`), the DS-grid walk (dots,
   lines) runs on a (256 + 2E)-wide grid, and the N x buffers are Wt N wide (p21 `VC_NFrame.e`). The 1x core (capture
   frames) keeps its 256 grid: the spans are clamped to it, so the DS's own picture and captures stay the DS's.
3. The game's box tests (`G3_BoxTest`, used for culling: Black's map chunks `FieldChunk_CheckBBox`, NitroSystem's
   model culling) see the same widened volume: libntr g3_handler.cpp `G3SIM_BoxTest` squeezes the box's clip x by
   256 / Wt when wide. Off: the test as before. (Position / vector tests return coordinates, not in/out: unchanged.)
4. The 2D: the DS's 256 columns are composed as now (every BG, OBJ, window, blend). The side columns of a line that has
   the 3D layer are the 3D pixel over the backdrop, through the same `vc_compose_line` with no BG and no OBJ there and
   the window mask of the nearest DS column (so a fade, a BLDY brightness or a window that covers the screen edge covers
   the sides too), then master brightness. A line without the 3D layer (2D-only top screens: bag, summary, Pokedex
   top, title) and every bottom-screen line: black sides (pillarbox). Engine A on the bottom screen (POWCNT1 swap):
   the bottom shows its middle 256, the top (engine B) is pillarboxed.
5. Presentation: the frame renderer's picture is (Wt N) x (384 N): the wide top over the bottom screen centred with
   black sides. libntr's layout (vertical) takes the picture's aspect as its layout width, so the window fits the wide
   picture; the touch rectangle is the middle 256 / Wt of the bottom half (sim_main.cpp, s_TouchPanelCoords).
6. Renderers: vcore (the N path, forced on when wide, `vcore_set_wide`) and port/gpu (GL and Metal, same code), below.

### port/gpu's wide path (2026-11-30)

gpu_bridge.c reads `SIM_WideTopWidth()` each frame: E = (Wt - 256) / 2; a change of E sets the core up again (as a
Resolution change). The pieces, each the identity at E = 0:
- Geometry: `vcore_set_wide_clip(s, E)` on the slot's state (p14's x planes widened as vcore's own wide path; vcore's
  frame of that state is untouched, the 1x capture frames stay the DS's).
- The 3D layer (`gpu_create_wide`, `gpu_prep_set_wide`): every target (W N wide, W = 256 + 2E) and the DS-resolution edge
  maps W wide; g02_spans walks the DS grid W wide with sx + E (vcore p21's plan_poly) and the N grid with + E N; the
  bins are ceil(W / 16) columns a band (`uTilesX`, was 16); the rear-plane bitmap is sampled at the DS's x (`x / N - E`,
  g06_clear.glsl); pass E's neighbour test bounds W. The fast 3D renderer (Renderer3D=fast) has no wide form: wide frames
  are drawn exact.
- Pass C (`g07_create_wide`, shaders/g07_compose.frag): the output is W N x 384 N. The uniform `uWide` (the old padding
  word of the block) holds E for the 3D layer (bits 0-15) and for the output (16-31; 0 for the display capture's source,
  which stays 256 N). The plan is 258 wide when wide: columns 256 and 257 are the left and right sides' plan, made from
  DS column 0 / 255's stage with no OBJ and no BG pixel (so the window mask, BLDCNT and master brightness of the edge
  column), black when the line has no 3D layer. A side pixel of engine A's top screen = that plan with the 3D layer's
  pixel at the same column (not scrolled by BG0HOFS, as vcore's); every other side pixel black (vcore's `wide_side` and
  `fill_row`). The 2D filters' program (Filter2D) takes the same sides.
- Frames vcore draws inside the GPU path (1x display captures, GL-error frames) are padded to W with black sides
  (`Pad1x`), so the layout does not jump; a captured bank shown at N x (g07cap_show) is left at its 1x picture in the
  middle when wide; BWPORT_GPU_CHECK is skipped when wide (its vcore picture is 256 wide).
- The MSL (port/gpu/msl) was regenerated with the tools gpu_msl.py names (glslang 16.6.0, SPIRV-Cross vulkan-sdk-1.4.363.0;
  both build or download on Linux, and `gen` on the old tree reproduces the committed MSL byte for byte).

### The side strips' holes: the fill (2026-12-02)

Where a row's 3D polygons stop inside a side strip (the world's edge, a finite backdrop panel), the rest of the strip showed the
clear colour (B2 / W2's lookout: a purple wedge). The fill gives that part of the row the row's own 3D pixels mirrored about
where the polygons stop (ping-pong when the hole is wider than what is beside it), under the 2D layers as the 3D was (BGs,
OBJs, blending and the window over it unchanged). `BWPORT_WIDE_FILL=mirror|black|off` (default mirror; black: opaque black;
`vcore_set_wide_fill`). The setting **Wide edges** (Mirror, Black, Off: the Screen page's common row below Landscape and Portrait,
the desktop's Display and metrics menu; `WideEdges=` in sim_config.ini, the settings' `wideedges` 1 / 2 / 0, cfgscript
`wideedges=`; docs/settings-layout.md) chooses it with no restart: sim_config.c holds it, and the bridges hand it to the
renderers on every frame (vcore_bridge.c, gpu_bridge.c's Gather), so a change shows from the next frame drawn, also standing still: the GPU bridge reuses a 3D picture only when pass F runs for it as
before (`R3Id` holds `gpu_fill_wanted`; a picture drawn with the fill Off has no bounds for pass C, so Off to Mirror or Black draws it
again; pass C's own key holds the fill mode and the 3D id). BWPORT_WIDE_FILL (set and not empty) wins over the file for the run (the
tests) and is not saved: a save writes the file's own value, or the app's when the setting changed during the run (sim_config.c
`EnvKept`, for every BWPORT_ override of a setting). `tools/wide_edges_test.py` checks it in the game, vcore and the GPU renderer
(Metal; BWPORT_GPU_API=gl for GL): the ini's three = the variable's three, all six changes standing still (each on the frame after the
switch, which reuses the 3D picture), the saved ini (the file's value kept under the variable, a change in the app saved), the
encounter effect's sides; tools/controls_config_test.py the ini's round trip and the save under a variable. The rule, the same on both renderers:
- Solid pixels: an opaque polygon was written there (vcore VC_F3_SOLID, port/gpu F_SOLID; a translucent write keeps the
  flag, so a haze over the clear colour still counts as a hole; with 4 samples a pixel, any solid sample). The hole reaches
  from the strip's outer end to the outermost solid run [x, t) that holds its own mirror image (t >= 2 a, a = x + N: the
  run's first DS pixel, a polygon edge that edge marking, antialiasing or fog blended with the clear colour, goes into the
  hole too). A shorter run nearer the outer end (a particle, a leaf, ground past a crack) is part of the hole and mirrored
  over: up to the outermost solid pixel (the first rule) mirrored such a speck back and forth over the whole hole and it
  blinked as it moved (2026-12-02, 21:9, 60-100 frame captures, pixels in the strips that show the clear colour for one
  frame: the lookout's walk-up 1443 against 787 with the fill off, now 132; Aspertia west 269 / 143, now 69; Route 20's
  leaves 51 / 40, now 38). No run holds its mirror (a crack in the DS's 256 cuts them short): up to the outermost solid
  pixel plus N. A gap between polygons nearer the DS (a speck of clear colour between two trees) stays as drawn: a run
  that stopped at the first gap drew stray rows over HeartGold / SoulSilver's New Bark trees at night. A known trace: such
  a gap in the mirrored run is mirrored into the hole too (the review's survey, the first rule: 62 of 10.4 k pixels in
  the strips at the lookout at 21:9, 8 at 16:9, 6 on Route 20; none at Black Route 1 at night or Floccesy).
- A row whose DS edge column (0 on the left, 255 on the right) is not solid keeps that side: the clear colour shown on
  purpose (a sky). A pixel whose clear colour is transparent (alpha 0) keeps the 2D behind it, as in the DS's 256.
- Only engine A's top-screen 3D layer; the DS's 256 columns, the bottom screen, frames with no 3D and Widescreen off are
  unchanged. The display capture's source has no sides (256 wide), so captures are unchanged; the encounter effects'
  SIM_SetWideMirror (4:3 capture frames) follows Wide edges too: Mirror shows the presenter's mirror of the DS's 256 in the sides,
  Black and Off show black sides (sim_main.cpp ScreenQuads: `SimLayout_QuadsR` / `SimLayout_WideQuadsM` mirror 2 draws the middle only).
- vcore: p21_scale.c `fill_hole` / `fill_side` in `wide_side`'s caller. port/gpu: pass F (shaders/g06_fill.frag, after
  pass P, only on a wide layer with the fill on and engine A's 3D on the top screen, else `gpu_fill_tex` is 0 and pass C
  fills nothing: one fragment per row of the 3D layer, a | b << 16 into a 1 x 192 N R32UI target, its scans four fetches a
  step; k = 2: sample 1's bit 30 of .x says some sample is solid), pass C's `c_3d_side` (g07_compose.frag; the `cFill` sampler, `cWideFill` = the
  mode; gpu_bridge.c hands pass F's texture to the compositor with `g07_set_fill`). Android, Linux, Windows and the desktop
  phone mode get the same fill through GL.
- The fast renderer's 4-sample form (g10_fast4.frag, direct and keep) has no room for F_SOLID: Fast draws no wide layer
  (gpu_bridge.c picks Exact when wide), and its "alike" and "changed" tests compare the samples without the flag (with it,
  Fast's alike share fell about 1 point on most frames, wide or not, before 2026-12-02's fix).
- Cost (2026-12-02, the lookout at 21:9, the walk-up's frame 300; A/B of BWPORT_WIDE_FILL=off / mirror): Metal on the M2,
  pass F 0.05 ms at 1x (1 or 4 samples), 0.10 / 0.13 ms at 3x (1 / 4 samples; 0.18 / 0.19 with one fetch a step); vcore
  +0.02 ms of 3.9 at 1x, within the noise at 3x (18 ms). The test phone: about the M2's (one fragment a row: bound by the
  fetches' latency, not the GPU's size), so about 0.1-0.15 ms at 3x on a frame with wide holes; rows without one read one or
  two texels.
- Tests: vcore_tests p21_wide_fill, p21_wide_fill_gap, p21_wide_fill_island (a particle in the hole is mirrored over),
  p21_wide_fill_cut (2x, 4 samples, an edge inside a pixel: any solid sample), p21_wide_fill_none; meson test g07 widefill
  (gpu_t07: vcore's and the GPU's sides equal at N 1 and 2, 1 and 4 samples, all three modes, on seven frames: plain, a gap,
  an island, edges that cut pixels, BG0HOFS 5, a text BG1 over the 3D continued into the sides, edge marking and fog; the
  DS's 256 the same in every mode). Each check fails on a broken variant (scratch/widefill/NOTES.md).
- Survey (scratch/widefill/sheet_all.png, 21 places in 7 games, 16:9 and 21:9): holes only at the world's west edge in B2 / W2
  (Aspertia lookout: the sky and the ground, 21:9 and 16:9) and at map corners at 21:9 (Black Route 1 at night, B2 Route 20,
  Floccesy Ranch: a purple corner); elsewhere 0-6 pixels in the frame's corners. The fill looks right there; the lookout's
  sky shows the mirror as symmetric clouds. Gen 4 (Route 201, Twinleaf, Route 29, New Bark): no holes up to 21:9 (the 2x2 map
  window leaves 16 tiles each side of the player, 21:9 shows 14).
- Gen 5 (Black, White, Black 2, White 2): the wide ring ("Gen 5's wide ring", below) first draws the map's real blocks
  into the strips, the 3x3 around the player; the fill takes what is still a hole after it (the world's edge, past the
  3x3, a ring block still loading, the maps the ring skips). The survey above ran without the ring.

What stays bit-identical when off: every changed function takes the old path when Wt = 256 (p14's plane test and
intersection, p21's grid width / offsets, fill_row, the box test, the layout, the touch rectangle). The game C takes the
DS's path except for Gen 5's wide ring (below), on unless BWPORT_WIDE_RING=0: heapsys.c adds the ring heap's slot at
boot (so GFL's heap tables are laid out as with the ring, not as on the DS), and the mapper asks each frame whether a
ring block loads or draws (none while the picture is 256 wide in both orientations). The fill's flag is recorded on every frame, wide or not (vcore's p18 sets VC_F3_SOLID, port/gpu's pass R F_SOLID
and sample 1's bit 30): a flag bit no picture reads unless the fill runs. Route tests run with Widescreen off.

## Per game: hooks, limits, what breaks if left alone

The limit is where the side columns run past what the game keeps loaded: the map window (docs/speed-options.md "Map
loading at the faster speeds": half-width of the view at the top edge of the screen at 4:3, against the window's
nearest edge, 16 tiles at the flip). Aspect limit = 4/3 x 16 / (half-width at 4:3). Past it: pillarbox (SIM_SetWideMax).

| Game | Map window | Half-width at the top, 4:3 | Aspect limit | Covers |
| --- | --- | --- | --- | --- |
| Black, White, Black 2, White 2 | 2x2 blocks + the wide ring's 3x3: 32 tiles | 10.0 tiles | 32:9 (2.13 = 19.2:9 without the ring) | the ring's maps; 2.13 on RD, 1xN, 2xN |
| Platinum | 2x2 maps, 16 at a quadrant line | 8.6 | 2.48 (22.3:9) | up to 21:9 |
| Diamond, Pearl | 2x2 maps, 16 at a quadrant line | 8.64 | 2.47 (22.2:9) | up to 21:9 with the usual field camera; 4 of its 16 field cameras are wider (types 5, 8, 9, 13: limits 2.18, 2.09, 1.83, 2.24), as in Platinum |
| HeartGold, SoulSilver | 2x2 maps, 16 at a quadrant line | 9.0 | 2.37 (21.3:9) | up to 21:9 |

Gen 5 has it (below, "Gen 5's wide ring": a draw-only 3x3, about 1 MB of host memory). Gen 4 past its limit needs a new
loader (QUADRANT_COUNT / LOADED_MAP_BUFFERS_FILE_COUNT are fixed at 4).

What each game needs beyond the generic layer (the hooks):

- Black / White (field 3D, battle 3D). Field: the generic layer covers the camera (the projection is not touched) and
  the map chunks' box-test culling. To check per scene: NPC / prop culling by distance (field_g3dobj `bboxCull`, the
  MMdl draw range), the edge of small maps (indoors: the side columns show the clear colour / the map's skirt), the
  2D field effects that are OBJs (weather overlays, the "!" bubble: they stay in the middle 256). Battle: the 3D
  background model is finite (its edge may show at 21:9), the battle camera's pans; the HUD (HP boxes, OBJ + BG) stays
  in the middle: anchoring it to the edges is a per-screen OAM/BG offset hook (FullDex-style), optional. Transitions
  that capture the screen (battle intro swirl, DISPCAPCNT) show black sides for their frames (capture is 256 wide).
  Hooks: SIM_SetWideMax(2.13) at game start; optional HUD anchors in the battle UI; a 3x3 window for > 2.13.
  Estimate: 2-3 days of work (checks across the route saves, the cap, battle background edge, transitions).
  Black / White, done (wsg1): the encounter effects (field render mode 2: the 4:3 capture drawn on models, so its sides were
  black) ask the presenter to mirror the DS's 256 into the top screen's side strips (`SIM_SetWideMirror`, set by
  `Field_SetRenderMode` under SDK_PORT; sim_layout.c `SimLayout_WideQuadsM`: three quads with flipped uv, the same pixels
  for vcore and the GPU, no shader change; 2026-12: only with Wide edges at Mirror, Black and Off leave those frames' sides black). Not mirrored: nothing else captures. Known: in the battle background the
  picture's last DS column of the sky rows is black at 16:9 and 16:10 on both renderers (the clip plane's margin
  makes no difference: a rasterizer / compose edge case, not the clip), the lower rows are fine.
- Black 2 / White 2: the same engine; extra scenes (Join Avenue, PWT, the 2x2-loaded big cities). 1-2 days on top.
  Done (wsg2): the generic layer alone covers them: no camera, culling or HUD hook was needed. Looked at (GL, vcore; 16:9, 16:10,
  and 21:9 capped at 2.13 = 408 px): Aspertia, Route 19, Floccesy's road walked west, Virbank and Nimbasa gyms, Join Avenue
  (zone 490, the long street), Nimbasa, Castelia (rail camera, night), the Pokemon Center, the Driftveil tournament hall, the
  ex-Plasma hideout cave, Hugh's battle and wild-grass battles (HUD boxes and text stay in the middle 256, the battle model's
  ground and sky run on to the edges), the VS screen (its 3D bands run on wide). Small interiors show the DS's own black outside
  the room, a bit wider. The pokebw2 hook is `Field_SetRenderMode` in ov036/fieldmap.c, as Black's: render mode 2 (the
  wild-grass / cave encounter effects: a captured 4:3 picture on models) asks for the side strips to mirror the DS's 256
  (`SIM_SetWideMirror`, SDK_PORT only; the ROM is unchanged). Route legs with Widescreen=16:9 (b2 and w2: room-town, ranch-hugh,
  castelia, ja-greeter, c-plaza, nim-in, nim-gym-in, virbank-gym, pwt-out) end on the same frame as with it off (the game's logic
  does not see the widescreen). Not done: HUD anchoring to the edges (optional, FullDex-style), the transitions that are plain
  2D (fades, the wipe) stay 256 wide with black sides where the line has no 3D layer.

### Gen 5's wide ring (widesky, 2026-12-01; review fixes 2026-12-02)

With Widescreen on and the top screen wider than 256, Black, White, Black 2 and White 2 also draw the blocks of the 3x3
around the player's block that the game's 2x2 window does not hold loaded, so the sides show the map that is there:
Aspertia's lookout (a tilted camera) showed the clear colour on its right at any width; the 2x2 ends 16 tiles from the
player at its flip. field_g3d_mapper.c, `PortRing_*` (Black / White: src/ov021; Black 2 / White 2: third_party/pokebw2
ov036, pokebw2-widering.patch) and port/src/map_load.c. `BWPORT_WIDE_RING=0`: off (the 2.13 cap again).
-  Draw-only: the ring's 9 slots are chunks of their own, outside the game's chunkHandles, so its handles, their order,
  the terrain queries, the prop searches, map_load.c's holds and the prop holders' slot order are the DS's. A ring block
  is drawn only where no game handle holds that block loaded (loader idle, model loaded), so no block is drawn twice and
  the hand-over with BWPORT_MAPLOAD_SYNC=0 shows no gap. Its props are drawn but never get a holder
  (FieldChunk_PortHoldsProps); no terrain animation slot (its SRT animations stand still). Skipped: RD blocks (the
  resort's state: placed, not loaded) and maps without a 2x2 AROUND or WRAP window and shared textures; a WRAP window
  wraps like the game's locators.
-  Loads: every block at map entry (behind the fade); after that at most one a frame (FieldChunk_LoadFullSync), none in
  a frame where the game's 2x2 moves or streams, the blocks the game does not hold first, then the nearest. Legs at 21:9:
  Black's worst frame of block loads 40 us (3 ring loads in one frame) -> 34 us (the game's own 2), Black 2 48 -> 20 us;
  a ring load 11-22 us from the file cache. A diagonal block-corner crossing (up to 5 new blocks) was not walked (no open
  corner found in the test saves); one a frame bounds it the same way.
-  Drawn last in FieldRenderPhase2_Fieldmap (fieldmap.c, both games), after weather, event models, particles and
  cut-ins, with the field camera, lights and saved projection flushed again only when a block draws, and everything it changed
  put back after (particle.c's way: GFL's projection and lookAt, flushed again, and the whole NNS_G3dGlb: projection,
  camera, lights, material and polygon state), so the next frame reads what it would without the ring (the weather's
  camera scroll reads the projection, weather_task.c; BWPORT_WIDE_RING_RESTORE=0 skips it, the test's broken variant).
  It sets no fog, edge, toon, clear or 2D state; GFL's light copy and polygon counters are never read back. The drop: a frame that fills
  the DS's polygon RAM (2048 polygons, 6144 vertices) drops ring blocks, nothing else. Proof (b2-lookout f1500, 32:9,
  BWPORT_WIDE_RING_DRAWS=8, 2379 polygons submitted, 1688 kept, vcore and Metal alike), with a test build that draws the
  actors again, shifted, in the weather slot: ring last, the picture equals the no-overflow one (0 px, vcore and Metal);
  the old order (ring after the actors) loses the shifted copy (818 px). In the routes walked (the lookout, PWT's exit
  with its lens flare, Floccesy's Alder scene, Route 4) nothing submits polygons after the old position, so the two
  orders give the same polygon list there.
-  The state the ring leaves (2026-12-02, 21:9, with test logs since removed: the weather particles' positions, its
  camera scroll and the projection that reads, a hash of the whole NNS_G3dGlb each field frame, BWPORT_RNGLOG): no
  weather map in the routes has a camera other than the 40-degree one, so White's Route 4 sandstorm legs (back-desert,
  r4-cheren, r4-gate90: 3144, 5560, 5909 frames) ran with a test override of the field camera's FOV (60 degrees, as
  Black 2's wide-FOV maps): ring on and off identical in every line (RNG, particles, scroll, NNS_G3dGlb). With no
  restore NNS_G3dGlb differs on 1208, 120 and 1176 frames, and the weather reads the field's projection instead of the
  cut-in camera's on 29, 19 and 20 (still frames: scroll 0, the particles kept their place). Black 2 (r19-floccesy,
  floccesy-alder, floccesy-r20, its own cameras): on and off identical; no restore differs on 94, 854 and 224 frames.
-  Translucent order: the ring's translucent polygons are sent after the effects, not with the map's blocks. On the
  maps it draws on this changes nothing but ties: the field camera there sets auto sort (FieldCamera_CoordsLoadDefaults:
  swap mode Z or W, GX_SORTMODE_AUTO, replacing fieldmap.c's manual sort before the map draws), so the hardware orders
  translucent polygons by their Y (GBATEK, SWAP_BUFFERS bit 0), and the order sent counts only between polygons with
  the same key. A test log of the sort mode on every frame the ring drew (b2's 165 legs, w's 188, 21:9): auto on all.
-  Memory: a heap of its own (GFL_HeapAddRoot) on one host block kept for the process (map_load.c,
  PortMapLoad_RingMemory: grown only, reused after a soft reset, which restores the overlays' .bss), sized 9 x (a chunk,
  props, the map type's chunkBufferSize, 2 G3D resources, the FS file, 6 heap headers) + 0x400: 1,013,704 bytes at
  Floccesy, 4,776 left with 9 blocks. Each block checks the free size first; short: "short, no ring on this map (the cap 2.13
  from the next dark frames)", logged even without the check, and the cap goes back to 2.13 on the next frame dark
  this frame and the last ("ring cap" logged too): at map entry still behind the fade; mid-map (Widescreen turned on
  with the heap short, test: BWPORT_WIDE_RING_HEAP) at the next fade, the strips the fill's until then. 10 soft resets at the lookout (21:9, 2026-12-02 on the fill's tree): heap 37.3-37.9 MB (the build before
  the fix: 36.8-42.3, +0.61 MB a reset); Widescreen off 34.5-35.0, the same ~0.06 MB a reset. heapsys.c always adds the
  heap's slot and ID (GFL_HeapPortID, about 36 bytes of GFL's tables), whatever the Widescreen settings, so Widescreen
  turned on while the game runs needs no restart; the host block is allocated when a map first has a ring block to load
  and then kept for the process (Widescreen turned off too). BWPORT_WIDE_RING=0: no slot, the tables as on the DS.
-  Per orientation and while the game runs: the ring asks each frame whether the picture is wider than 256
  (PortMapLoad_WideRing; libntr's SIM_WideTopWidth follows Widescreen, WidescreenPortrait and the phone's turn). While it
  is 256 wide no ring block draws. It still loads (one a frame, as wide) while the other orientation is wide (desktop
  phone mode and the test phone: Widescreen on in landscape and WidescreenPortrait off, or the other way;
  PortMapLoad_RingLoads, SIM_WideOtherOn), so the turn draws the 3x3 in its first frame; with neither orientation wide
  none loads. The blocks loaded stay, not drawn, until the map ends. Turned on (a turn, the setting) the ring
  draws from the next frame and loads the missing blocks one a frame. Neither waits for a map load. Tests (b2-lookout,
  BWPORT_MAPLOAD_CHECK=2): from off, wide=21:9 at f1200: on at f1201, its heap made, 4 blocks loaded on 4 field frames;
  wide=off at f1500: off at f1500; wide=16:9 at f1800: 2 blocks drawn at once, no load. Desktop phone mode
  (BWPORT_TOUCH), 21:9 landscape and WidescreenPortrait off: the turn to portrait turns it off the next frame, the turn
  back draws 2 blocks with no load; WidescreenPortrait 16:9 keeps it on upright. Android runs the same code.
-  Limit: per map. machine.c keeps 2.13 for Gen 5; map_load.c raises it to 32:9 (the 3x3 reaches 32 tiles: 4.27 by the
  formula above) only on maps the ring covers, and a change applies only on a frame dark this frame and the last (top
  master brightness not 0, or no 3D shown): legs at 16:9 / 21:9 changed the width 59 times, never in view. Maps the ring
  skips (RD, and maps 1 or 2 blocks wide that do not wrap: 1x1, 1xN, 2xN) stay pillarboxed at 2.13 as before. Battles,
  menus and every screen the field closes for go back to 2.13 (PortRing_Free asks for it; the fade out is dark). The cap does not depend on
  the setting or the orientation: a turn changes the width inside it on a visible frame, as without the ring; the cap
  itself changes only on a dark frame.
-  The fill (above) and the ring: the ring draws the map's real blocks into the strips (the 3x3 around the player); the
  fill mirrors what is still a hole after it: past the world's edge, past the 3x3, a ring block not loaded yet (one a
  frame after a turn or Widescreen turned on), and the maps the ring skips (up to their 2.13 cap; past it, black
  pillarbox). BWPORT_WIDE_RING=0 leaves the fill the 2x2's edge too. The fill's survey ran without the ring.
-  Cost on the M2: the draw 100 us a frame at the lookout (the game's own map draw there 760-960 us), 11-24 us in
  Nimbasa. Polygons at the lookout at 21:9 1050 -> 1178, at 32:9 1518 (5371 vertices). The phone (about 3x): ~0.3 ms a
  frame at the lookout, a block load up to ~70 us.
-  Checks: route legs b2 9, w2 9, b 11, w 12 at off, 16:9 and 21:9 end on the same frame and place as off, each with
  ring blocks drawn (2026-12-02, again on the fill's tree); tools/check.sh. `BWPORT_MAPLOAD_CHECK=1` logs "mapload ring
  map" (a map's window and cap), "ring cap", "ring heap", each ring block ("ring f..."), "ring draw", the ring's
  on/off changes with the width, and the double-draw check: no ring block where a game handle drew in the same frame in
  either pass (the list starts at Phase 1)
  (FieldChunk_RenderMap's test: active, model bound), "ring TWICE" for one, "ring check" the tally with the frames
  after a 2x2 move and those with a game block streaming; =2 adds each change of the blocks drawn. Legs at 21:9: B2's
  165 legs 248,977 ring block draws, 1,548 right after a 2x2 move, 0 twice; the b2, w2, b and w legs with
  BWPORT_MAPLOAD_SYNC=0 (1,020 draws during a stream) and at 16:9 and 21:9: 0 twice. Variants: the ring ignoring the
  game's handles logs 17,280; deciding a frame late, 8 (b2) and 20 (b), at the 2x2's moves. Test knobs: BWPORT_WIDE_RING_DRAWS=N (the ring drawn N
  times), BWPORT_WIDE_RING_HEAP=N (the heap's size), BWPORT_WIDE_RING_RESTORE=0 (no restore after the draw, below).
- Platinum, BUILT (wsg3, 2026-12-01; port/game/wide_pt.c, pokeplatinum-widescreen.patch). Field: the generic layer covers it
  unhooked (the projection is untouched; props and map objects cull with G3_BoxTest, GFXBoxTest_IsModelInView): Twinleaf, Route
  201, Jubilife, Oreburgh Mine look right at 16:9, 16:10 and 21:9 (the limit 2.48). Battle: the background is BG3 of engine A (a
  2D top screen, no 3D layer: the sides would be black), so `SIM_SetWideSideBg(8)` (libntr sim_main.cpp; vcore p21 `side_bg` /
  `wide_side_flat`, the GPU plan's side columns with uWide bits 28-31 in g07_compose.frag, MSL regenerated) makes BG3 go on past
  the DS's columns as its edge column's pixel (the line's window mask, blend and brightness of the edge column): the battle
  backgrounds are horizontal streaks, so the edge colour of a line continues them. The hook is battle_main.c's four places that
  make and free BG_LAYER_MAIN_3 (`PortWide_BattleBg(1 / 0)`). Menus, the bag, the summary (2D only): black sides as everywhere.
  Open: the pair's second map read together with the first (below), only seen at Run 4x. Older note: Field: as Gen 5 plus the pair's second map read
  with the first (speed-options "Gen 4's open case": at 16:9 it shows 2 V-blanks late in a 12 x 90 px corner), the
  map objects' own culling (to check). Battle: the background is a BG layer 256 wide, so the sides would be backdrop:
  needs a per-game hook that draws the battle BG wider (its tilemap is 512 wide: show the wrap, or mirror the edge
  columns) or a pillarbox for battle. Underground and the contest halls: 2D, pillarbox. Estimate 3-4 days.
- HeartGold / SoulSilver, BUILT (wsg4, 2026-12-01; port/game/wide_hg.c, pokeheartgold-widescreen.patch; limit 2.37). Field: the
  generic layer covers it unhooked (props cull with G3_BoxTest, sub_0201F990): New Bark Town, Route 29 / 30 / 31, Cherrygrove, Violet,
  Ecruteak, Ilex Forest, a cave (Slowpoke Well B1F) look right at 16:9, 16:10 and 21:9; the walking Pokemon (an overworld sprite)
  and the NPCs at the sides draw and animate; the pair's second map showed no unloaded corner in route legs of Routes 29-31 at 21:9
  (black-pixel share of the picture never above the DS's own, the one exception a fade). Route legs cherry, guide, r30-in,
  r30-north, r31, violet of both games end where they do off with Widescreen=16:9. Battle: as Platinum the top screen is 2D (BG3,
  a 512 x 256 8bpp tilemap + BG2 / OBJ for the boxes): `SIM_SetWideSideBg(8)` from ov12_022387AC (the battle's BG setup; also
  ov12_02237D00, the catch / nickname re-init) on, ov12_02238A30 / ov12_02237CC4 off, so the sky and the grass continue into the sides
  and the intro's wipe lines run across the whole width; the HP boxes and the text box stay in the middle 256. The message box's rows
  (below the field's picture) keep black sides. Pokegear, the bag, the party and the other 2D screens: black sides as everywhere.

Generic work (all games), done: port/gpu's wide path; every layout with the wide top (sim_layout.c: stacked, side by side,
big top, top only); the phone touch layout following the picture; the Widescreen setting (the desktop's Settings menu,
the iOS settings sheet, sim_config.ini, BWPORT_WIDESCREEN); the gpu-vs-vcore picture check (the Mac check below). Left:
a wide vcore_same pass (half a day).

## Risks

- Polygon RAM: more polygons survive clipping (the DS has 2048 polygons / 6144 vertices); a dense scene that fit at 4:3
  can drop its last polygons at 21:9. vcore keeps the DS's limits; raise them only when wide (a later option).
- The game's own decisions that are not box tests (distance culling, "is on screen" checks for NPC animation or
  sound) still think 4:3: objects can freeze or vanish at the sides. Per game, found by looking.
- Box tests now say "in view" for boxes the DS would cull: the game does more CPU work (chunk draws) when wide. The
  results only steer drawing in the code seen so far; a game that uses a box test for logic would behave differently
  with Widescreen on (route tests run off, so this would not show there).
- Capture-based effects are 4:3 (black sides during them).
- `full` on a very wide window is capped by the game's limit; the rest is black bars by design.

## The prototype (2026-11-30)

Black, Renderer=vcore, vertical layout. Files: port/vcore/src/p14_polygon.c (`vc_p14_clip_wide`), p21_scale.c (the wide
grid, picture and side columns, `wide_side`), port/vcore/include/vcore.h (`vcore_set_wide`), port/bridge/vcore_bridge.c
(per frame `SIM_WideTopWidth`), libntr sim_config.c / sim_config.h (the setting), sim_main.cpp (`SIM_WideTopWidth`,
`SIM_SetWideMax`, the layout and the touch rectangle), g3_handler.cpp (the box test), port/src/machine.c (each game's
limit). Try it: `BWPORT_RENDERER=vcore BWPORT_WIDESCREEN=16:9 python3 tools/port_run.py --save town -t 20` (or `full`
with a wide window: WindowWidth / WindowHeight in sim_config.ini; `BWPORT_WIDESCREEN_MAX=3.6` lifts the game's cap).

Checked: vcore_tests 458 pass; vcore_same (quick, 266 scenes) 0 differ at 1x and at 3x (off = byte-identical);
touch_test.py --smoke 0 fails (off); runs from the town save at 16:9 (340 px), full in a 1600x900 window (capped at
Black's 2.13: 408 px, the rest pillarboxed), 32:9 past the cap (682 px), Resolution 2 at 16:9 (680x768): no crash,
the touch rectangle in the exe's BWPORT_TOUCHLOG layout line is the bottom screen's (16:9 in a 512 px wide view of 300:
37.06..262.94 = the middle 256 / 340). The town-lab play at 16:9 shows Cheren's text box in the middle over the wider
field, route1-battle the wider battle background with the HP boxes and the text box in the middle. At 32:9 the top
right corner shows the unloaded map past the window (why each game is capped).

Seen and not done: the battle background's right edge has a few dark pixels at 16:9 (the backdrop model's edge or the
side composition: to check); no settings menu item yet (sim_config.ini / env only); horizontal and large layouts stay 4:3.
(Renderer=gpu draws wide itself since 2026-11-30: "port/gpu's wide path" above.)

Fixed (wsc1): the battle background's last column (2 window px) was dark in the sky rows at 16:9 / 16:10, both renderers:
p14 `intersect` put a vertex made on the side plane at w * Wt / 256 truncated, so its screen x came out one short (339 of
340) and the polygon's vertical right edge left the last column unfilled; the other rows had polygons running past the
plane. The vertex is now rounded up (p14_polygon.c; t14 test). `layout=top` at 16:9 draws the wide top in vcore and the
GPU (Widescreen=full in a 4:3 area correctly stays 256).

Mac check (2026-12-01, at 515cae222): `vcore_render --wide E` and `gpu_render --wide E --compose gpu --api metal` render
one BWPORT_VCAPTURE frame both ways. Black's town and battle at 16:9 (E 42), 1x and 3x, antialiasing off / 4 samples /
smooth edges: the Metal path's sides match vcore's as closely as the centre does (at most 21 levels, in at most 0.11% of
the side pixels, with 4 samples; 0-4 without), the bottom screen exactly. In the app all configs run at 60 fps capped on
the M2; unlimited, gpu stays at the 240 fps limit and vcore 3x goes from 86 to 63 fps (the 1.33x pixels). The phone touch
layout (sim_touch.cpp: iOS, Android and BWPORT_TOUCH) kept the box it made for the first frame's 256-wide picture: with
Widescreen on, the screens were drawn squeezed (16:9: the touch screen 1.0:1) until a turn or a layout change, and with
`full` a layout change left a strip of the touch screen that took no touch; the picture's width and the swap are now in
its key (BWPORT_TOUCH_LAYOUT_OLD=1: as before).

The phone in landscape (2026-12-01): the wide boxes (big top, top only, a wide stacked) were kept out of the pad's side
zones, so big top at 16:9 on a 667 x 375 point phone drew the top screen 267 x 151 points. The controls are see-through
and now may lie over the TOP screen, never over the touch screen nor big top's small screen (swapped: the top one): those
stay between the zones, which keep their width (the D-pad's cell is unchanged: 33.7 points in big top, 41 in top only),
and the box is the largest the safe area holds. Big top at 16:9: the top screen 376 x 212 on the 667-point phone, 478 x
270 on a 932 x 430 Pro Max (was 369 x 208); top only fills the screen (664 x 375, 724 x 409). Letting the zones shrink
instead gains little: L and R are 100 points wide and the D-pad's cell is already 33.7 (zones of 120 would give a cell
of 25 for 1.36x the area). BWPORT_TOUCH_OVERLAY=0: the box as before. The touch screen's hit area is the rectangle it is
drawn in (the box in whole points, the finger's point taken as it is, the touch screen before a button's margin), and a
finger on the D-pad keeps the D-pad it pressed when the layout is redone under it.
No two controls overlap (2026-12-01): in landscape L and R narrow to fit beside the menu and fast-forward buttons, 8
points apart (big top: 78 and 62 points, the others: R 88; they overlapped by 14 and 30, and a tap on the menu's or the
fast-forward button's edge took L or R). In portrait the D-pad's cell follows Android's rule on iOS too (the D-pad's arm,
the middle column and the diamond 8 apart, the diamond's X 4 points below the L / menu / R row): a Pro Max 45 -> 41
(stacked, Widescreen off) or 48 -> 45 (wide), a 375-point phone 45-48 -> 37 (its Y lay 20 points over SELECT and START).
The performance overlay and the recording badge sit in the part of the screens no control lies over (landscape: the
columns between the zones; sim_touch.cpp SimTouch_Clear), not on the box's corner under L and the menu button.
BWPORT_TOUCH_LAYOUT_OLD=1: all of this as before.
The layouts on the test phone (2026-12-01, a 956 x 440 point Pro Max, Fit; the maintainer's notes):
- Big top and top only left a black band at the bottom, and top only stopped at the safe area's sides: the landscape box sat at
  the safe area's top with SELECT and START in the band under it. The box now sits on the safe area's bottom (the band is at
  the top, under the top row), and top only and picture in picture fill the whole display, under the insets too; the
  controls and the layouts' own touch screens stay in the safe area (one the player places may go past it: the layout
  editor, below). Portrait keeps its top inset (the island would cover the top screen's middle, and the portrait box is
  limited by the width anyway).
- SELECT, the menu button and START sit side by side in the middle of the landscape top row (the bottom row's when the touch
  screen is at the top: stacked swapped); the layout button takes the menu button's old place next to L. Narrower than 592
  points between the safe area's edges (a small Android phone, the desktop's phone mode) SELECT and START are the portrait
  column's 52-point pills, which fit down to 520 (568 x 320 with a 48 dp navigation bar beside it); in landscape picture in
  picture the row could not fit and START sat under the corner touch screen, which takes the tap first. Narrower still, the
  two sit side by side at the bottom of the zone away from the corner. A box the zones lie beside (stacked, Widescreen Off)
  is centred in the safe area, not the window, so a navigation bar at one side no longer makes that zone narrower (568 x
  320: the D-pad's cell 27.8 -> 34.7, L and R 100 and 44 -> 81 and 65 points wide). Upright under 336 points wide L and R narrow to keep 8
  points from the menu and layout buttons (at 320 they touched, and L's margin took a tap on the menu button's edge).
- The sliver over big top's small screen: the present samples the picture with nearest, and the small screen begins at the
  box's middle. With an odd box height (343 points here) that edge was at x.5 points, 1.5 pixels at 3x: a pixel centre on
  the edge, whose v is the picture's middle give or take a rounding, so it took the top screen's last row. sim_main.cpp now
  draws every layout from the screens' rectangles with each edge on a whole window unit (`SimLayout_Snap`; on a phone the
  touch layout's own rectangles, snapped in pixels after the density), so no pixel centre lies on an edge at 1x, 2x or 3x,
  in every layout, Widescreen, scale and filter (port/gpu's 2D filters already clamp inside each screen). The touch
  screen's hit area is the same rectangle. A 1x Mac shot of big top (scratch/layout2/sliver.py, 956 x 440): with
  BWPORT_QUADS_OLD=1 the small screen's first row showed the top screen's last row in 224 of 226 columns, now in 0.
  Whole points are not whole pixels on every iPhone: SDL's view is the screen's nativeScale (2.88 on a 12 / 13 mini, 2.608
  on a Plus, 2.34375 or about 3.44 under Display Zoom), so since round 2 the edges snap to the drawable's pixels
  (`SimLayout_Snap(r, px, py)`; sim_main.cpp DrawablePixels: the drawable over the window, 1 on Android and the desktops),
  the viewport's edges are rounded to pixels and the quads are placed in it in pixels, so an edge on a pixel stays on it.
  The touch screen is exactly 4n x 3n pixels (`SimLayout_Snap43`: the largest inside its snapped rectangle, against the top
  screen; it was up to 1% off 4:3), so it can be up to 4 pixels short of the box's side. BWPORT_TOUCH_PIXELS=S snaps as on
  a drawable of S pixels a unit on the desktop (a test hook; the Simulator has only 3x devices). BWPORT_QUADS_OLD=1: none
  of it, and with Widescreen Off libntr's own quad tables again.
- A finger on the touch screen when the layout changes (a tap on the layout button with another finger, a setting) ends
  its stroke: the game sees the stylus lifted until that finger lifts (`EndStylus`; it was pressed 1-4 frames at the new
  touch screen's edge, where the finger was clamped to). A finger on the D-pad or a button keeps what it pressed.
- The layout button (a screen with a smaller one in its corner) goes to the orientation's next layout: sideways stacked ->
  big top -> small bottom in the corner -> top only, upright stacked -> top only (`SimLayout_NextIn`; the desktop's
  F2 has the corner too). Each orientation has its own setting: sim_config.ini ScreenLayout and ScreenLayoutPortrait (the
  settings' "layout" and "layoutp"; an ini without ScreenLayoutPortrait starts it as top only when ScreenLayout was, else
  stacked). Upright has no corner layout (2026-12-03): a saved ScreenLayoutPortrait=pip (the builds before) reads as
  stacked and is saved so, and "layoutp" 4 and cfgscript layoutp=pip give stacked. The iOS and Android settings group
  Layout and Widescreen by orientation.
- Picture in picture (layout 4, `SIML_PIP`): top only with the touch screen at 0.4 of the top's scale over its lower right
  corner (portrait: 8 points in; landscape: in the corner of the top screen kept in the safe area, the diamond above it when
  they share columns), exactly 4:3 like the other layouts. Upright the top screen is as wide as the window at every
  Widescreen setting, so a wide one is lower and 0.4 of its scale made the corner tiny (96 x 72 points on a 375-point phone
  at 21:9, 0.38 points a DS pixel, its buttons 6 points high): it keeps the size Widescreen Off gives at every setting
  instead, 0.4 of the width (about 149 x 112 on a 375-point iPhone, 0.58 points a DS pixel; 172 x 129 at 430, 176 x 132
  at 440, 128 x 96 at 320), and at 21:9 covers up to 2/3 of the top screen's height. Falling back to another layout upright was the
  other choice; this one keeps what was picked. One size and corner: no setting until one is asked for.
- Portrait D-pad: the middle column (fast forward, SELECT, START) is 52 points wide, centred between the D-pad's arm and the
  diamond, and the screens leave 210 points (was 200): the cell is 44.1 on every phone (375-point phone: 36.9 -> 44.1, its
  screens 311 -> 305 wide; Pro Max 41.2 -> 44.1, 424 -> 418). A finger on a toggle as drawn wins over the D-pad's margin.
- Sizes (points, Widescreen Fit, top screen / touch screen, before -> now): 956 x 440 landscape big top 472x315 / 209x157 ->
  515x343 / 229x171, top only 832x392 -> 936x440, corner 936x440 / 236x177; 932 x 430 big top 455x304 / 202x152 -> 498x332 /
  222x166, top only 808x380 -> 914x430; 667 x 375 (no insets) unchanged but for a unit of rounding. Off: 956 x 440 big top
  454x341 -> 496x372, top only 559x419 -> 586x440. All configurations: scratch/layout2/tw4/sizes.tsv (now), tw-old/sizes.tsv (both switches below).
- BWPORT_TOUCH_PLACE_OLD=1: the placements before (one layout for both orientations, no layout button, the landscape box at
  the safe area's top, SELECT and START at the zones' bottoms, the portrait column 88 wide; picture in picture is not laid out
  for it; BWPORT_TOUCH_LAYOUT_OLD=1 sets it too). BWPORT_QUADS_OLD=1: the screens' rectangles not snapped, as before (BWPORT_VIEW_OLD=1:
  the quads as before too).
A layout switch with `full` (or a swap, a turn, a Widescreen change) makes the next picture another width; the window's
view (the box, the quads, the touch screen's rectangle) was the frame start's, made for the picture before, so the new
picture showed stretched for 1-2 frames (2 when the early present drew it). sim_main.cpp's ViewApply now makes the view
for the picture being drawn (BWPORT_VIEW_OLD=1: as before; BWPORT_TOUCHLOG's "stretch" lines count such frames). Smooth
motion's in-betweens are drawn with their size too, so they get the same view and the same check ("midcheck" lines).
The early present goes through the same check: in the iOS Simulator (2026-12-04; Renderer=gpu, Metal, Smooth motion on,
FrameRate=monitor, real time; scratch/layout4/bin/iosturn.sh) four turns between Widescreen=16:9 landscape and
WidescreenPortrait=off, with 65 early presents in the 1700 frames, drew no stretched frame; BWPORT_VIEW_OLD=1 drew one
at each turn (4 "stretch" lines).
`tools/mac_touch_wide_test.py` checks the phone layout on both phones: every layout, swap, both orientations, off / 16:9 /
21:9 / full: the touch screen 4:3 with no control drawn over it, fingers at its corners, centre and 0.3 points inside
each edge give the DS pixel under them (1 pixel allowed for the log's rounding), 0.3 points outside give none, each
button and D-pad arm gives its bit alone, the menu and fast-forward buttons and both ends of every button in their rows
take their own taps, no control is drawn over another or over the overlay's place, the landscape screens are as large as
the controls lying over the top screen allow, a held D-pad (alone, and with A) survives a layout switch, and Fit switches
draw no stretched frame, in-betweens included (3749 checks, about 4 minutes; BWPORT_TOUCH_LAYOUT_OLD=1 fails 688,
BWPORT_TOUCH_OVERLAY=0 31, BWPORT_VIEW_OLD=1 the three Fit runs). Since 2026-12-01 also a 956 x 440 phone, picture in
picture, the layout button's tap, the controls and touch screens in the safe area, top only and picture in picture filling
the display, the landscape screens reaching the safe area's bottom, SELECT / menu / START at the middle, and the per-orientation
layouts through two turns (7468 checks, about 12 minutes; BWPORT_TOUCH_PLACE_OLD=1 fails 244 of them). Round 2 (2026-12-01)
adds a 568 x 320 phone with a 48 dp navigation bar, every screen's edges on whole pixels and the touch screen 4n x 3n at 1
and at 2.88 / 2.608 pixels a point (BWPORT_QUADS_OLD=1 fails 95 checks on the 667 x 375 phone), the upright corner's size,
a stylus held across a layout button tap or a setting change, a D-pad held across the tap, and an ini without
ScreenLayoutPortrait (10338 checks, about 19 minutes). tools/layout_tests.py snaps every layout at nine scales (1, 1.5, 2,
2.34375, 2.608, 2.625, 2.88, 3, 3.44); tools/touch_layout.py models the desktop's 4:3 snap and picture in picture.

## Side by side on the phones (2026-12)

Side by side (ScreenLayout=horizontal, the setting `layout` 1) is a landscape layout on the phones too (it was drawn stacked
there): Settings > Screen > Landscape > Layout lists it (iOS and Android), and the layout button's landscape loop is stacked, side
by side, big top, corner, top only (sim_layout.c SimLayout_NextIn). Upright it is not offered: a saved ScreenLayoutPortrait=
horizontal reads as stacked, and cfgscript layoutp=side sets stacked. It is laid out as big top (sim_touch.cpp ComputeUnits): the
two screens as large as the window allows while the touch screen stays between the side zones (each at least 150 points, as big
top; 80 with the controls hidden for a controller, so the screens grow), the box on the safe area's bottom and allowed to reach the
window's side with the top screen. The controls go where the other layouts put them: the D-pad over the top screen's left part
(swapped, the touch screen on the left: the diamond over the top screen's right part), the diamond (or the D-pad) beside the
touch screen in the other zone, never over it (it takes every tap first, and it is the screen whose picture the player
taps; the top screen can take see-through controls), SELECT, the menu and START in the top row's middle over the band above the
screens. The D-pad and the diamond sit low, by the screens' lower corners (2026-12-03; they were at the window's middle, over the
top screen's middle where the player is drawn): the diamond's foot (B) on the zones' bottom, above SELECT and START where those lie
there, the D-pad level with it. The D-pad's centre and the diamond, Widescreen Off, both swaps: 956 x 440 137,354 and
762,296-876,411; 667 x 375 75,310 and 535,252-649,367; 568 x 320 75,255 and 388,197-502,312 (part side's side_pads.tsv has
every phone and width). BWPORT_TOUCH_SIDE_MID=1: the middle, as before. On the 956 x 440 test phone each screen is 372 x 279 points (Widescreen Off; 16:9: the top 424 x 240, the touch screen
320 x 240), the D-pad's cell 33.7 as big top's; Full is 4:3 there (a phone's room is narrower than two 4:3 screens). The editor
moves its touch screen and every control, partly past the display's edges and snapped as the others (TouchPlaceLandscapeSide;
swapped, its own places since 2026-12-03, TouchPlaceLandscapeSideSwapped: the default places are not mirror images, the D-pad
staying at the left thumb, so a mirrored D-pad would land on the diamond, and with one place for both a control moved over the top
screen lay on the touch screen after a swap). BWPORT_TOUCH_SIDE_ONEPLACE=1: one place for both and the touch screen fixed while
swapped, as before. BWPORT_TOUCH_SIDE=0: stacked sideways and out of the loop, as before (the menus still list it).
tools/mac_touch_wide_test.py steps it with the other layouts (parts touch, hide, edge: every phone, both swaps, each Widescreen
value, taps to DS pixels, the layout button) and part side checks its editor; broken variants in the docstrings.

## The corner's hide button (2026-12)

Picture in picture (Corner) has a button that hides its small touch screen and shows it again (sim_touch.cpp L.hide, the fourth
toggle after the menu, fast-forward and layout buttons). Only that layout has it. It sits 8 points left of the touch screen, its
bottom on the touch screen's (by the thumb that taps the touch screen, and where the corner was while it is hidden). Where
something is there it takes the nearest place 8 points off the touch screen, the drawn controls and the buttons' hit areas, inside
the safe area 8 points in (SimLayout_FreeSpot; 2026-12-03: the first fallback, 8 points above the touch screen, met B in windows
of 390 points and less); in the smallest windows (320 x 300) the nearest touching them, then one to the safe area's edge. On the
956 x 440 test phone it is 48 x 46 at 481,365 beside the touch screen at 539,237-771,411; 568 x 320: 300,266 beside 357,207-497,312;
380 x 370: 164,267 beside 220,214-372,328 (the diamond above the touch screen). Its glyph is an eye (the layout button beside it
shows two screens), struck through while the touch screen is hidden, in the on-screen buttons' outline and fill colours. A tap acts at once (as fast-forward):
hidden, no touch screen is drawn and none is touched (sim_touch.cpp empties its rectangle, which sim_main.cpp draws and maps to
the DS), the top screen shows through, and the top screen, the controls and the button stay where they were; the overlay's place
keeps off the button. The state is saved as `CornerHideBottom=on` in sim_config.ini's [General] (written only when on; on, 1,
true or yes in any case reads as on; one key, as the corner is a landscape layout on the phones) and read at the next launch; the
other layouts keep their touch screen. The editor shows the touch screen (to be placed) and moves the button as the other toggles
(`hide:` in TouchPlaceLandscapePip); it turns no control off (none can be turned off in the editor). Desktop: F4 alone (not with
Alt, Ctrl or Cmd: Alt+F4 closes the window on Windows) or Display and metrics > Hide the corner's touch screen (F4), a tick item
greyed out in the other layouts, shows or hides it in the corner layout (F4 says so in the log and does nothing in the others); cfgscript `cornerhide=0|1`
(and `key=[alt+][ctrl+][gui+][shift+]NAME`, a key as the keyboard sends it, by SDL's name; the other hotkeys F1, F2, F3, F11, Tab,
Space and the GUI key also act only alone since 2026-12-03, Alt+Enter still toggles fullscreen); BWPORT_TOUCHLOG
`bottom VBLANK 0|1`. The controller mapper lists only DS inputs (fast-forward and the menu are not there either), so it has no
action for it. BWPORT_TOUCH_HIDEBTN=0: no button and the touch screen always shown, as before. tools/mac_touch_wide_test.py part
corner (a tap hides, no tap reaches the DS, a second shows, the state across a relaunch, big top unchanged, the editor, the desktop,
a narrow window, the button's place in every landscape window from 320 x 300 to 1400 x 900, the hotkeys with modifiers)
and tools/controls_config_test.py (the key's round trip) check it; broken variants in their docstrings and mutant lists.

## Layout editor and controller room (2026-12-01)

The phone layout (sim_touch.cpp; iOS, Android and the desktop's BWPORT_TOUCH=WxH window alike) has an editor. It opens from
the settings' Screen section ("Edit layout": it opens as the sheet closes) or a long press (0.5 s) on the layout button
(the finger still on it: slid off, nothing), whose tap now cycles the layout at its lift, and only when the finger lifts on the button (slid off: nothing). The game keeps
running behind a dimmed window and gets no input: no touch, and no keyboard or controller press (sim_main.cpp PadSrcSet; a key
held when the editor opens is let go).
- Every item moves by a drag: the touch screen (picture in picture, big top and side by side, not swapped), the D-pad, A / B / X / Y as one
  group, L, R, SELECT, START, the menu, fast-forward and layout buttons, and the corner's hide button. The touch screen's corner dot (the corner nearest
  the safe area's middle) sizes it, the far corner kept, from 96 points high to the size that leaves a 64-point strip
  (SimLayout_PlaceTouchH); it stays exactly 4:3 on whole pixels (the same SimLayout_Snap43 as the layouts).
- A bar with Done (keeps the places), Reset (this orientation's layout as it comes) and Cancel (as when the editor opened)
  sits where it covers the fewest items, never on the corner dot; it moves only when the editor opens, the window turns,
  Reset, or an item is dropped under it.
- A place is the item's centre as a share of the safe area (and the touch screen's height as a share of the safe height),
  per orientation and per layout: `TouchPlace<Landscape|Portrait><Stacked|Side|Big|Top|Pip>=screen:x,y,size dpad:x,y ...`
  (and TouchPlaceLandscapeSideSwapped, side by side swapped) in sim_config.ini, numbers per 10000 (sim_layout.c's SimLayout_PlaceParse / PlaceFormat). So they survive turns,
  Widescreen changes and restarts, and another window size gets the same shares, clamped into its safe area (SimLayout_PlaceIn;
  the touch screen into the display, below).
- The touch screen goes to the display's edges and partly past them (2026-12-02, on iOS; partly past since 2026-12-03, the
  maintainer's request for the rounded corners): dragged or sized, it may lie past the safe area and past the display's
  edges, as long as at least half its width and half its height stay on the display (sim_touch.cpp ScreenBounds and
  PastSides, sim_layout.c SimLayout_PlaceHalf; its place's centre may then lie outside the safe area: the ini's screen
  numbers run -10000..20000, the controls' 0..10000), but never under the island:
  - The island or the notch: it keeps the safe area's inset on the side the device's top is on (TopSide: the window scene's
    interfaceOrientation, ios_safearea.m bwport_ios_top_side; upright the top, landscape the left or the right side). iOS
    gives both landscape sides the same inset, and a turn from one landscape to the other changes neither the window's size
    nor its insets, so that side is in SimTouch_Layout's key: the turn lays the screens out again, and a touch screen at the
    right edge moves out of the island's inset (and back at the next turn). No public call gives the island's extent: the
    whole side's inset is kept.
  - The rounded corners: no rule since 2026-12-03. In a corner it lies flush with both edges and the rounding clips its
    corner as it clips the picture's; the stop 0.29 r off both edges (ClearCorners) kept it from lining up with the
    display's bottom and right. CornerR (the iPhones' radii by size, the ScreenCorners project's list) serves
    BWPORT_TOUCH_PAST=0 alone.
  - Snapping: dragged (not sized), an edge within 10 points of its bounds' edge, inside or past it, goes flush with it, with
    both near a corner (SimLayout_SnapEdges; SnapPts: BWPORT_TOUCH_SNAP=points, 0 off), and a snap to an edge it was not on
    gives a light haptic tick when Haptics is on (iOS bwport_ios_haptic_tap; TOUCHLOG "snap V MASK TICK MS"). An edge once
    snapped stays snapped until the finger takes it 15 points off (1.5 times the snap's distance: a finger resting at 10
    points made it flip on and off, the screen jumping 10 points and buzzing), and a tick comes at most once in 60 ms, as
    the D-pad's (SnapHold, SnapTick; BWPORT_TOUCH_SNAPHOLD=1: neither, as before; 2026-12-04). On the island's
    side the snap's edge and the limit are the safe inset. The drag moves the size the layout gave the place before its 4:3
    snap (sPreH: the drawn one is up to 2 pixels off a side), so an edge snapped flush is flush in the layout too.
  - A place loads as it is (one 18 points off a corner stays there): snapping is the drag's alone. The builds before
    2026-12-03 saved a screen dragged into a corner at its centre clamped to the display (the stop 0.29 r off the rounded
    corners was applied only when laying it out), so such a place now loads flush in the corner: no new drag is needed.
  - Flush edges are saved (2026-12-04): the place is its centre's share of the safe area per 10000 (0.08 points across
    the Pro Max's 832), which after a relaunch put an edge up to 0.04 points off, and big top's 4:3 snap, which keeps the
    left edge of a touch screen right of the top one, then left a strip 1 to 3 pixels wide at the right edge (about half
    of the sizes). The editor now saves the edges it lies on (SimPlace.flush, the screen's fourth number:
    `screen:8990,7888,5227,12`; an older build reads the first three), and PlaceTouch lays it flush with them again at
    any window. A place without them (the builds before) counts an edge within the shares' rounding as flush.
    BWPORT_TOUCH_FLUSH=0: the share alone, as before.
  - The device's top's side: on a device without an island or a notch (an iPhone SE, an iPad) its inset is 0, and the
    touch screen may go past that side as past the others (PastSides).
  - The box the screens are laid out in (L.scr, the Metal viewport) stays in the window; a quad's part past it is clipped,
    and a finger maps by the rectangle as drawn (sim_main.cpp's finger, SimLayout_TouchClamp), so a tap on the visible part of a screen partly off
    the display gives the DS pixel under it.
  BWPORT_TOUCH_PAST=0: the touch screen wholly on the display and off the rounded corners, no snapping, as before.
  One put on an edge stays on it after the 4:3 snap, and the snap's rounding never leaves a part of a pixel past an edge it
  is flush with or past its limit (KeepEdges, also for one kept in the safe area: the snap left a sliver of up to 3 pixels). Its corner dot is the corner
  toward the safe area's middle, so it stays reachable. The controls (D-pad, buttons, menu, layout, fast-forward) stay in
  the safe area. A finger at the window's right or bottom edge exactly (UIKit and Android pass it unclamped) is taken one
  float step inside, so it reaches a touch screen lying there. The home indicator: SDL's view controller
  already defers every screen-edge system gesture for our full-screen borderless window (preferredScreenEdgesDeferringSystemGestures
  returns UIRectEdgeAll while SDL_HINT_IOS_HIDE_HOME_INDICATOR is unset; ios_input.m logs `edges deferred 15`), so a swipe up
  from the bottom edge over a touch screen there goes to the game first and only a second swipe leaves; Android runs immersive
  sticky (SDLActivity), where the first edge swipe shows the bars over the game and the insets stay as they were. The layouts
  as they come are unchanged (nothing saved: the same controls and screens in 90 windows as the build before). BWPORT_TOUCH_EDGE=0:
  the touch screen kept in the safe area, as before (flush with its edges).
- Android keeps the placed touch screen in the safe area for now: TopSide is not known there (the cutout's side and the
  system's gesture strips are not passed), and BWPORT_TOUCH_EDGE=1 is the switch for its activity. What BwportActivity must
  pass before it sets it (the review's S2, scratch/edge/REVIEW.md):
  1. The cutout's sides, at every inset change (a turn moves the camera hole): the sides where
     getDisplayCutout().getSafeInsetLeft / Top / Right / Bottom() is above 0 (API 28+), as a mask (bit 0 left, 1 top, 2
     right, 3 bottom) through nativeInsets (port/src/android_main.c), returned by TopSide's Android branch (sim_touch.cpp:
     now -1). ScreenBounds then keeps the safe area's inset on those sides.
  2. The system's gesture strips: getInsetsIgnoringVisibility(WindowInsets.Type.systemGestures()) (API 30+) at the left and
     right. Either they join the insets on those sides for the touch screen, or the placed touch screen's rectangle (sL.bottom,
     pixels) goes back to Java and View.setSystemGestureExclusionRects is set on the SDL surface, as DualScreen.java does over
     its touch screen (Android honours 200 dp of each edge). The bottom's mandatory gesture strip cannot be excluded:
     immersive sticky shows the bars at the first swipe there.
  3. The corner radius: Display.getRoundedCorner(RoundedCorner.POSITION_TOP_LEFT ...).getRadius() (API 31+), the largest of
     the four, in pixels divided by the density: BWPORT_TOUCH_CORNER in dp, set before libmain loads (as BWPORT_DENSITY);
     none (0) on older phones.
  4. (2026-12-04, the review of round 4) Split screen and freeform windows: there the window's edges are not the display's,
     and PastSides would let half the touch screen go behind the divider or off the window. Before it sets the switch,
     BwportActivity passes whether the window fills the display (isInMultiWindowMode() false), and PastSides gives no side
     (and the snap the safe area's edges, as now) when it does not. Android's edges stay off until then.
  4. Then BWPORT_TOUCH_EDGE=1, the same way. Check it on the emulator with gesture navigation and a cutout (a drag from the
     touch screen's edge stays the stylus; the first swipe up shows the bars).
- Rules: the controls stay in the safe area. A control the player placed never lies on another control: each in turn (the one just
  dropped last) takes the nearest free place inside the safe area, 8 points off the others (SimLayout_FreeSpot; none: it
  stays), and the place it ended at is the one kept. While it is dragged it hovers over the others, and the menu, layout
  and fast-forward buttons stay put under it. Game controls may lie over the touch screen: the editor draws them red,
  and there the touch screen takes the taps (HitTest asks it first).
- The menu and layout buttons are the way back to the settings and the editor, so they are always reachable, in every window
  and whatever the places (sim_touch.cpp Settle): the menu, layout and fast-forward buttons lie in the safe area, off the
  touch screen and each other, and off the game's controls where there is room (where there is none, a game control the player placed gives way;
  one not placed stays under the button, which takes the taps in its own rectangle); HitTest
  asks them, with the player's places, right after the touch screen, before the buttons' margins. The layouts as they come
  keep the order before (a button's margin first, but a toggle as drawn before the D-pad's margin: the portrait column lies
  within it; 2026-12-02, a tap on fast-forward's left end upright on the 667 x 375 phone gave the D-pad): in a 457 x 387 split screen R's margin reaches onto fast-forward, L's onto
  the layout button and START's onto the menu. When a placed touch screen leaves them no room (a large one in the middle of a
  near-4:3 window, an Android split screen, the 568 x 320 phone), it is drawn smaller (0.92 a step, down to 96 points high);
  if even that fails they keep the layout's own places with the touch screen at its own. A saved place that breaks this is
  corrected when the layout is made; the ini keeps what the player chose.
- A drag ends when its finger lifts, and also when the touches are dropped another way (the app to the background, the
  stuck-touch checks, a cancelled finger, the settings opened): the item stays where it was let go and the editor keeps
  working. Going to the background keeps the editor open with its edits. A turn in a drag drops the item where the finger had it, in the orientation it was dragged
  in, and it gives way there as at a lift (also when the app comes back from the background turned).
  The screens' box grows to hold a moved touch screen; the overlay's corner avoids the moved controls.
- With a controller and hidetouch (below), the hid layout ignores the controls' places (they were made for the layout with
  controls) and keeps the menu, layout and fast-forward buttons at its own places; picture in picture keeps the touch
  screen's place, big top drops it when the grown top screen would lie over it.
- BWPORT_TOUCH_EDIT=0: no editor, places ignored, the layout button cycles on its press as before; the settings' "Edit
  layout" row is greyed out and a tap on it does nothing (as in the desktop's dual-window mode, and on an iPhone with a
  second display).

With a controller connected and "Hide touch controls with a controller" on (hidetouch, default on), the screens now also
take the controls' room (before, the controls were only not drawn): upright the screens fill the width with one row of
menu / layout / fast-forward under them (58 points instead of 210), sideways big top's zones shrink to 80 points. Measured
on the test phones (Widescreen off, scratch/layedit/tw-hide/hide.tsv): big top 1.19 to 2.76 times the screens' area
(956 x 440: top screen 496 -> 543 wide), upright stacked 1.03 (956 x 440, already near the width) to 2.25 (568 x 320);
top only and picture in picture already fill the display. BWPORT_TOUCH_HIDEGROW=0: as before. The editor shows the
controls even then (and lays them out as without a controller).

`tools/mac_touch_wide_test.py` parts `edit` and `hide`: the editor opening (cfgscript layedit=1 and the long press, which
then does not cycle), the corner dot's size, drags of the touch screen, the D-pad and A / B / X / Y to asked places, the
touch screen taking a tap on a face button lying over it while the same button's other half gives its bit, Done kept
through two turns (portrait edited on its own), a restart, two smaller phones (clamped, 4:3, menu off the touch screen),
places off the corners and in a pile (no control on another), Cancel and Reset; with a virtual controller
(BWPORT_VPAD=f30:attach) every layout in both orientations on three phones and 16:9, and the hid layout with places (the
toggles at its own places, big top's top screen off the touch screen). Part `room`: a touch screen at its largest in the
middle and everything piled on it, in big top and picture in picture both ways, on the 568 x 320 phone, a 457 x 387 split
screen, 800 x 600, a 1024 x 768 tablet and the 956 x 440 phone (toggles in the safe area, off the touch screen and each
other), a menu dropped in a 30-point gap beside the touch screen and a touch screen just past the menu's middle (the menu
opens, the layout cycles). Part `drag`: drags cut by a trip to the background (cfgscript appbg), the settings (menu=1) and
a turn, each followed by a drag that moves its item and Done that closes the editor and keeps the places; a key
(BWPORT_VPAD key0) while editing reaches no game, after Done it does; a finger slid off the layout button cycles nothing.
Part `touch` checks the layouts as they come keep the toggles off the buttons' hit areas on the four phones; part `margins`
taps where a button's margin reaches onto a toggle in Android's windows (800 x 360, 915 x 412, the 457 x 387 split screen)
and 800 x 600 and 1024 x 768, and the button must take it. Part `give`: the toggles stay put under a control being dragged,
the dropped control gives way, a drag cut by a turn (also with a trip to the background) is dropped and gives way in its
own orientation, a long press slid off the layout button opens nothing (the build before these fixes fails all of them). Each check fails on a
deliberately broken build (touch screen not asked first, one orientation's places for both, places not saved, no clamping,
no giving way, the drag not ended, no shrinking, places used in the hid layout, keys passed while editing, the layout
button acting on any lift, the menu 4 points nearer SELECT; BWPORT_TOUCH_HIDEGROW=0 fails 18 of the 46 hide checks).
Part `edge` (2026-12-02; partly off the display and snapping 2026-12-03): on the iPhones (the test window without
BWPORT_TOUCH_INSETS: the Pro Maxes' insets, the island on the left in landscape, at the top upright), landscape picture in
picture and big top, and turned the other way (BWPORT_TOUCH_ORIENT=landscapeleft: the island on the right), the editor drags
the touch screen past each edge and corner of the display (the finger 0.5 points from it, grabbing the screen by its point
farthest from it): it stops with half its width or height on the display, or at the safe inset on the island's side; then to
6 points from its bounds' edge, inside or past it: it snaps flush, and a "snap" line asks the haptic tick (none with
Haptics=off). Done after each (cfgscript layedit=0); a finger 0.3 points inside the display's edges over its visible part (and
at the window's right or bottom edge exactly) gives the DS pixel under it by the rectangle as drawn; the corner dot grows it
with its corner kept; the D-pad dragged to the display's corner stays in the safe area; turned over (cfgscript
orient=landscapeleft) and back, a touch screen at the right edge moves to the island's inset and back; every layout line keeps
it in its limits with at least half of it on the display, the controls in the safe area and the toggles off it. The tiny
Android phone keeps it in the safe area; with BWPORT_TOUCH_EDGE=1 (Android's switch) every edge, also on a 2.88 snap grid.
Places from the ini load as they are (18 and 5 points off the Pro Max's corner: not snapped; screen:20000,20000: half on),
and the builds before's corner place (its clamped centre) loads flush. 2026-12-04: the place each run's last Done saved
carries the corner's flush edges (,12) and comes back where it was at a relaunch; edge_relaunch: big top flush right on the
iPhones, 12 sizes from 96 points to 0.6 of the safe area's height, saved with and without the flush edges, comes back flush;
edge_hold: a finger trembling 8.5 to 13.5 points off the edge snaps once and the lift keeps it flush, a drag from flush to 20
points lets go, and a finger swinging over the edge once a frame snaps each time but ticks at most once in 60 ms (drags
through several points: keys_script.c's `drag:X0,Y0,X1,Y1,X2,Y2,...`). The drags' model samples the finger's 20 frames
(an edge snapped on the way is held), and no target lies 9 to 16 points past an edge. Fails: BWPORT_TOUCH_SNAPHOLD=1 edge
hold 10, BWPORT_TOUCH_FLUSH=0 edge relaunch 30 of 48, BWPORT_TOUCH_PAST=0 the old corner's load (and 717 more); broken
builds: the tick without its 60 ms limit 2, the flush edges not saved 11; layout_test: the hold ignored 3, the fourth number
not read 1413.
Part edit's place on the safe area's corner lies centred there, partly off the display. Part wide checks the per-orientation
Widescreen; part migrate an upright corner saved by the builds before (read and saved as stacked). Fails: the build before
761, BWPORT_TOUCH_PAST=0 686, BWPORT_TOUCH_SNAP=0 410, BWPORT_TOUCH_EDGE=1 327, BWPORT_VIEW_OLD=1 wide 2; broken builds (scratch
mutants): the island's side not kept 825, the half-on limit at 3/4 913, the tick with Haptics off 1, a finger mapped by the
visible part 191 (the 2026-12-02 round's: no KeepEdges, the controls clamped to the display, the exact-edge finger not
clamped, the far edge rounded to the nearest pixel).
The whole test runs its games up to 8 at a time (BWPORT_TEST_JOBS, default the Mac's cores up to 8; 4 while another agent
builds); a run's folder exists only while it holds its slot: 14507 checks in 155 s at 6 on the M2 (13653 in 116 s at 8
before the review's fixes; 10929 in 840 s one at a time). tools/layout_tests.py checks the place functions (the ini's numbers exactly, FreeSpot against a
brute-force search, a touch screen's place past the safe area).
