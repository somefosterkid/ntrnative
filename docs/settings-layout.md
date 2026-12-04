# Settings layout (one tree on every platform)

PC (libntr sim_gui.cpp), Android (SettingsScreen.java) and iOS (ios_settings.m) show the same groups, in this order.
Keys are `SIM_UISettingGet/Set` keys (phones) and sim_config.ini keys (all). Old configs still load.

| Group | Row | Key (ini) | Values | Default |
|---|---|---|---|---|
| Speed | Fast-forward speed | ffspeed (FFSpeed) | 2x 3x 4x Max | 4x |
| | Battle speed | battlespeed | Off 2x 3x 4x | Off |
| | Text speed | textspeed | Game Faster Fastest Instant | Game |
| | Walk / Run / Surf speed | walkspeed runspeed surfspeed | Normal 2x 4x | Normal |
| | Transitions | fadespeed | Normal 2x 4x Instant | Normal |
| | Saving | savespeed | Off 2x 4x | Off |
| | Music at normal speed | musicnormal | on/off | on |
| Rendering | Renderer | renderer | Auto CPU GPU | Auto |
| | Resolution | resolution | 1x..8x | 1x |
| | Antialiasing | antialias | Off, Smooth edges, 4 samples (lite), 4 samples, SMAA | Off |
| | 3D renderer | renderer3d | Exact Fast | Exact |
| | 2D filter | filter2d (Filter2D=off/scale2x/mmpx) | 0 Off, 1 Scale2x, 2 MMPX | Scale2x |
| | Texture smoothing | texsmooth (TextureSmoothing=off/bilinear/mips) | 0 Off, 1 Bilinear, 2 Mipmaps | Mipmaps |
| | Smooth motion, Skip frames when slow | smooth, skipslow | on/off | off |
| | Advanced: Lines, Edge marking, Dots, Fog (fog), Colour (color), Graphics API (present) | line edge fog color present | | DS look |
| | Performance experiments (iOS; docs/gpu-cost.md "Pass R's cuts as settings"): Pass R: inner run, depth in pairs, edges in pairs, quotient from pass S | exp_inner exp_depth2 exp_edge2 exp_dq (PerfExperiments=N) | on/off | on, on, on, off |
| Sound | Volume, Sound quality | volume, soundquality | | 100, Enhanced |
| Screen | Landscape: Layout | layout (ScreenLayout=vertical/horizontal/large/pip/top; horizontal on the phones too since 2026-12) | 0 Stacked, 1 Side by side, 2 Big top, 4 Corner, 3 Top only | Stacked |
| | Landscape: Widescreen | widescreen (Widescreen=off/16:9/16:10/21:9/full in sim_config.ini; docs/widescreen.md) | 0 Off, 1 16:9, 2 16:10, 3 21:9, 4 Full (fit the screen) | Off |
| | Portrait: Layout | layoutp (ScreenLayoutPortrait=vertical/top; a saved pip reads as vertical since 2026-12-03, a saved horizontal since 2026-12; docs/widescreen.md) | 0 Stacked, 3 Top only | Stacked |
| | Portrait: Widescreen | widescreenp (WidescreenPortrait=, the same values; an ini without it: Widescreen's) | as Widescreen | Off |
| | Wide edges (a common row below Landscape and Portrait: a side strip's hole, where the 3D world stops inside it; hidden (iOS) or greyed out (Android) while Widescreen is Off in both orientations; PC: menu Display and metrics > Wide edges, below Widescreen; applies from the next frame) | wideedges (WideEdges=mirror/black/off in sim_config.ini, in any case; an ini without it or with another value (logged): mirror; BWPORT_WIDE_FILL over it; cfgscript wideedges=; docs/widescreen.md "The side strips' holes: the fill") | 1 Mirror, 2 Black, 0 Off | Mirror |
| | Edit layout (an action row on iOS and Android: the phone layout's editor opens as the sheet closes; also a long press on the layout button; greyed out, and a tap on it does nothing, when there is no editor: BWPORT_TOUCH_EDIT=0, a second display, the desktop's dual-window mode; docs/widescreen.md "Layout editor") | layedit (the places: TouchPlace<Landscape/Portrait><Stacked/Side/Big/Top/Pip> in sim_config.ini) | | |
| Controls | Haptics (iOS: a light tap on a touch button's press) | haptics (Haptics) | on/off | on |
| | Hide with a controller (the on-screen buttons hide while a controller is connected; the screens take their room) | hidetouch | on/off | on |
| | Controller buttons > (phones; "Controller buttons" below) | [PAD] AJoyKey .. RightJoyKey | a controller button for each DS input | iOS's old fixed mapping |
| | On-screen buttons: Outline, Fill, Fill colour, Reset colours ("On-screen button colours" below) | TouchOutline TouchFill TouchFillOn | RRGGBBAA, on/off | today's outline, fill off |
| Display and metrics | Metrics Off/Compact/Detailed (one row; today overlay + detail), position (corner) | overlay, detail, corner | | Compact, left |
| Game / About | Pause, Restart, Games, Quit; Debug last (phones: Games and Restart are two buttons at the top of the root page) | | | |

Texture smoothing is for the map only (ic2, 11-22): billboard polygons (field characters, battle Pokemon, reflections: every vertex at one w,
port/gpu/src/g02_spans.c gpu_poly_is_sprite, GPU_PF_SPRITE) keep the DS's texels in Bilinear and Mipmaps; `BWPORT_GPU_SPRITE=0` is the old look.
Mipmaps is now the texture cache's trilinear program (it was the Bilinear one: both set opt.filter); on Metal and with the fast 3D renderer, which
have no texture cache yet, Mipmaps stays the Bilinear look (map-only bilinear).
Notes: 2D filter, Texture smoothing, Fog and Colour act at Resolution 2x and above (1x stays the DS picture). The old `Filter=bilinear`
key loads as Texture smoothing = Bilinear (`Filter=nearest` was the default and is ignored, so old configs get the new default);
`SIM_UISettingGet/Set("filter")` still means "bilinear or more". Environment variables (BWPORT_FILTER2D, BWPORT_GPU_TEXCACHE/
TEXMIPS/TEXMAG, BWPORT_GPU_FOG, BWPORT_GPU_COLOR) override the settings. A value is edited in one place per platform; rows with no
meaning on the platform are hidden, not dimmed.

## The phone tree (iOS 2026-12; Android has the same tree since 2026-12-03)

Every row is one line on a 375-pt-wide phone at the default text size, in portrait and landscape: a name too long for that is shortened
and, where it needs saying, a section footer explains it. Root page: **[Games] [Restart]** (two buttons side by side at the top, each
with its confirmation, "Leaving the game"), then **Speed >**, **Rendering >**, **Screen >**, **Controls >**, **Sound** (Volume, Sound
quality), **Metrics** (Metrics, Corner), **About** (Build, Device, iOS, Run performance test, Share latest log), Developer (iOS).

- **Screen >** (2026-12-03, by orientation, each row one line): section **Landscape** with **Layout** (`layout`: Stacked, Side by side,
  Big top, Corner, Top only) and **Widescreen** (`widescreen`: Off, 16:9, 16:10, 21:9, Full); section **Portrait** with **Layout**
  (`layoutp`: Stacked, Top only) and **Widescreen** (`widescreenp`); then **Wide edges** (`wideedges`: Mirror, Black, Off; hidden
  while Widescreen is Off in both) and **Edit layout**. The pull-downs keep a line under each
  choice that says what it is. Corner's touch screen is hidden and shown by its own on-screen button, not a row
  (CornerHideBottom=on in [General]; docs/widescreen.md). Android: the same page and order (Wide edges is greyed out, not hidden,
  while Widescreen is Off both ways), then a section Dual screen (Android only: the second display's rows).
- **Controls >**: **Haptics**, **Hide with a controller** (footer: "the on-screen buttons hide while a controller is connected, and the
  screens take their room"), **Controller buttons >**; section On-screen buttons: **Outline** (colour), **Fill** (switch), **Fill
  colour** (colour; shown only while Fill is on), **Reset colours** (footer: "A pressed button lights up, with a fill or without.").
- **Controller buttons >**: section Buttons (A, B, X, Y, L, R, START, SELECT) and section D-pad (Up, Down, Left, Right), each row the
  DS input on the left and its controller button on the right; then **Reset to defaults**.

Renamed (old -> new): Screen layout (sideways) -> Layout: Landscape; Screen layout (upright) -> Layout: Portrait; Big top + small bottom
-> Big top; Small bottom in the corner -> Corner; Top screen only -> Top only; Fit the screen -> Full; Hide touch controls when a
controller is connected -> Hide with a controller; Restart to title -> Restart (button); Pass R's experiments -> Inner run, Depth in
pairs, Edges in pairs, Quotient from pass S (footer "Pass R's cuts: ..."). A pull-down's width is its widest option's: each option is now measured on a fresh button laid out first, not on the cell's own
button right after a configuration change (the test phone showed "No" for Normal; BWPORT_SETTINGS_OLDMEASURE=1 is the old way, for
A/B; the iOS 27.1 Simulator showed whole values either way). The settings test's `check` step (every row's labels: cut short or more
than one line) passes on every page at 375 and 440 pt wide, portrait and landscape, at the default text size. Larger Dynamic Type
sizes: values stay whole at every size; from XL a few long titles take two lines (Music at normal speed, Texture smoothing, Skip frames
when slow), more at XXXL; at the accessibility sizes most titles take two lines and the Games and Restart buttons stack.

Whole words at every Dynamic Type size (iOS, 2026-12-02; FitWords in port/src/ios_settings.m). Before, at the accessibility sizes a
title beside its control broke mid-word: the Simulator at AX3, 375 pt, showed "La/yo/ut" and "Wides/creen" on Screen, and the
`words` step found 4 such rows on Screen, 6 on Rendering (one value hidden) and 1 on Speed. Now each row is first laid out on a
probe cell with the rows' own margins (taken from the rows shown, willDisplayCell: a cell alone has 8 pt margins where the rows of a
375 pt sheet have 20). A title or value word that would not fit beside the control moves the control under the title, from the
title's start; a word that still can't fit on a line of its own is drawn just small enough; a pull-down's values shrink together
until the widest fits on one line. Text has hyphenation off, so lines break only between words or after a hyphen ("Fast-/forward").
A row first measured with other margins and drawn with a broken word is made again once. The `words` step finds 0 problems on
Screen, Rendering, Speed, Controls, Controller buttons and the root at L, XL, XXL, XXXL, AX1, AX3 and AX5 at 375 pt and at AX3 and
AX5 at 440 pt; with BWPORT_SETTINGS_WORDFIT=0 (the old layout, for A/B; the test's `wordfit=0`) it finds the 11 rows above.
Android's settings are their own UI (SettingsScreen.java, views in code): the root, Screen and Controls pages, the controller mapper
and the colour rows follow this tree (Games and Restart at the top, Controls >, Controller buttons >, On-screen buttons), with the
names above; a few lines (the iOS-only Haptics, Developer) are not there.

## Controller buttons (the mapper)

The DS inputs a controller can press: A B X Y L R START SELECT and the D-pad (fast-forward and the menu are not controller inputs
today, so they are not in the list). Stored in sim_config.ini [PAD] `AJoyKey BJoyKey XJoyKey YJoyKey LJoyKey RJoyKey StartJoyKey
SelectJoyKey UpJoyKey DownJoyKey LeftJoyKey RightJoyKey` (the keys the desktop's joystick settings always had). A value is a button
number; 65536 + a hat direction (1 up, 2 right, 4 down, 8 left); 131072 + an axis pushed to + (a stick or a trigger, past the dead zone);
262144 + an axis pushed to -; -1 none. Defaults: A 0, B 1, X 2, Y 3, Select 4, Start 6, L 9, R 10, the D-pad the hat (65537 65540 65544
65538): through SDL's GameController (iOS, and the desktop with BWPORT_PAD_GC=1) the button numbers are SDL_GameControllerButton's (A 0,
B 1, X 2, Y 3, Back 4, Start 6, L1 9, R1 10; its D-pad buttons are read as the hat codes) and the axes SDL_GameControllerAxis's (sticks
0-3, L2 4, R2 5), so an old config (no keys, or the defaults every iOS ini already has) gives iOS's old fixed mapping, and the
desktop's raw joystick defaults are unchanged. One difference on iOS: SDL's buttons 15-20 (Misc/Share, the four paddles, the PS
touchpad's click) pressed DS A before, because the old table left them unset and an unset entry read 0; now they press nothing until
bound. That was an accident of the table, not a choice: one code per DS input is what the ini and the mapper hold, so keeping them on A
would need a second binding layer, and Share also takes iOS's screenshot. A player who wants a paddle for A binds it. The keyboard
mapping is untouched. Desktop with BWPORT_PAD_GC=1 (a developer flag): the GameController path now reads these keys as
SDL_GameControllerButton numbers, while the desktop's controller panel captures raw joystick numbers, so a desktop ini with its own
mapping presses other buttons under that flag (before, the flag ignored the ini).

Input: sim_main.cpp turns every controller event (raw joystick button, hat or axis; GameController button or axis) into a code, and
SIM_Config_PadBit (sim_config.c) gives the DS input the ini puts on it; a stick or trigger presses while past the dead zone.
`BWPORT_PAD_MAP=0` uses the defaults whatever the ini says (A/B). Binding, in C for the phones' UIs (iOS calls them; Android's JNI
should): `SIM_PadCapture(1)` starts listening (presses then do not reach the game), `SIM_PadCapture(0)` polls: the code of the first
press, -1 none yet, -2 no controller connected; `SIM_PadCapture(-1)` stops. The capture takes the releases with the presses, so its
start and its stop let go of every button the controller holds in the game (nothing stays down; `BWPORT_PADCAP_CLEAR=0` turns that
off, for A/B and the test's broken variant). `SIM_PadMapGet(slot)` the code (slots 0 A, 1 B, 2 X, 3 Y,
4 L, 5 R, 6 START, 7 SELECT, 8 Up, 9 Down, 10 Left, 11 Right); `SIM_PadMapName(code, buf, n)` its name ("A", "L1", "R2", "D-pad up",
"Left stick up", "None"; raw joystick: "Button 9", "Hat up", "Axis 2+"); `SIM_PadMapSet(slot, code)` binds, writes the ini and
returns the slot that had that code (it now has slot's old one: a swap; it has none when slot had none) or -1; `SIM_PadMapReset()`
the defaults, written. iOS: a tap on a row shows "Press a button for A" with Cancel; the first press binds it, 10 s with none closes
it ("No button pressed: A stays on B."), and with no controller the alert says "No controller is connected: connect one, then press its
button." The page's footer then says what changed: "A is now on B. B had it and is now on A (swapped)." (or "... and now has none.").
Android (2026-12-03): the same page under Controls > Controller buttons in SettingsScreen.java over those calls (JNI in port/src/
android_settings.c: nativePadCapture, nativePadMapGet/Name/Set/Reset); Android reads controllers through SDL's raw joystick path,
so its names are "Button N" unless it moves to the GameController path (BWPORT_PAD_GC=1) as iOS has. Checked in the x86_64
emulator with SDL's virtual joystick (the emulator has no controller: BWPORT_VPAD=f30:attach, and `adb shell input keyevent
KEYCODE_BUTTON_C` while the "Press a button" alert is up: the alert turns it into a press of virtual button 2 when BWPORT_VPAD
is set, SettingsScreen.padKey / nativePadTest): A bound to Button 2, X swapped to Button 0, [PAD] AJoyKey=2 XJoyKey=0 written, kept
after a restart; no controller: the -2 text; 10 s: "No button pressed"; a rotation with the alert up: no crash. The real
controller path (SDLControllerManager from the dialog, then SIM_PadCapture) needs a phone with a controller.

### Android: listening from the settings dialog (for the PC)

The settings are a full-screen `android.app.Dialog` (SettingsScreen.open) on Java's UI thread over SDL's activity. The SDL thread waits
in SimTouchSettingsWait (sim_main.cpp, SIM_ANDROID): SDL_PumpEvents every 20 ms, which queues SDL's events and takes none; the game
stands still. That wait lets go of what the keyboard and the controller hold in the game when the dialog opens (2026-12), because their
key events go to the dialog's window and a release made then never reaches SDL.

1. **Thread.** Every `SIM_Pad*` call is a JNI native, like nativeGet and nativeSet, called on the UI thread: `SIM_PadCapture(1)` when
   a row is tapped (then show the alert), `SIM_PadCapture(0)` from a `Handler` on the main looper every 50 ms (`postDelayed`),
   `SIM_PadCapture(-1)` on a bind, on Cancel, on the 10 s timeout and in the dialog's dismiss listener before `nativeClosed()` (a
   listening left on would take the game's controller events). SDL's event queue and its joystick calls lock for themselves; the
   game thread is parked in the wait, so nothing else touches the pad state.
2. **Events.** The dialog's window has the focus, so SDL's own handlers (SDLSurface's onKey and onGenericMotion) never see the
   controller and `SIM_PadCapture(0)` would only time out. The dialog hands every controller event to SDL itself, on the UI thread
   where it arrives, and consumes it while listening (`mListening` is true from `SIM_PadCapture(1)` to `SIM_PadCapture(-1)`):

   ```java
   Dialog d = new Dialog(mAct, android.R.style.Theme_DeviceDefault_NoActionBar) {
       @Override public boolean dispatchKeyEvent(KeyEvent e) {
           int id = e.getDeviceId();
           if (SDLControllerManager.isDeviceSDLJoystick(id)) {
               if (e.getAction() == KeyEvent.ACTION_DOWN) SDLControllerManager.onNativePadDown(id, e.getKeyCode());
               else if (e.getAction() == KeyEvent.ACTION_UP) SDLControllerManager.onNativePadUp(id, e.getKeyCode());
               if (mListening) return true;
           }
           return super.dispatchKeyEvent(e);
       }
       @Override public boolean dispatchGenericMotionEvent(MotionEvent e) {
           if ((e.getSource() & InputDevice.SOURCE_JOYSTICK) == InputDevice.SOURCE_JOYSTICK) {
               SDLControllerManager.handleJoystickMotionEvent(e);   // (sticks, triggers, a D-pad sent as the hat axes)
               if (mListening) return true;
           }
           return super.dispatchGenericMotionEvent(e);
       }
   };
   ```

   (org.libsdl.app's SDLControllerManager, SDL 2.32: these are the calls SDLActivity.handleKeyEvent and SDL's motion listener make.)
   - Consumed while listening: B is not turned into BACK (which would close the page or the dialog) and the D-pad does not move the
     focus. Not listening, the dialog's own controller navigation stays as it is (`super`).
   - Every controller event goes to SDL, listening or not, releases included: SDL drops a press of a button it believes is already
     down, so a press it saw without its release would lose that button's next press in the game. A press and its release made while
     the dialog is up wait in SDL's queue; the game's first poll after the dialog takes both in one pass, so no frame of the game sees
     them, and `SIM_PadCapture(1)` discards what was queued before it.
3. The alert: Cancel, the 10 s timeout ("No button pressed: A stays on B."), -2 ("No controller is connected: connect one, then press
   its button."), then the page's footer as on iOS; a footer from an earlier opening of the dialog is not shown again.

Tests (the gate for a change to the mapping, the capture or the colours): `tools/controls_config_test.py` (its unit checks also run in
tools/check.sh), `--mutants` (each broken copy of sim_config.c must fail) and `--game DIR` under the heavy lock (the GameController
and raw joystick paths, the capture, the colours, the ink's shadow; each with a variant that must fail). The iOS sheet: the
Simulator hook's `check` and `picks` on each page, both orientations (ios_settings.m's comment at the top).

## On-screen button colours

Controls > On-screen buttons: **Outline** (a colour well; the system colour picker with its opacity slider), **Fill** (a switch, default
off: only the outlines are drawn), **Fill colour** (shown while Fill is on; the picker starts from the old fill look), **Reset colours**
(both colours to the defaults, Fill off). sim_config.ini [General] `TouchOutline=RRGGBBAA` (default D7DCEEAA, the outline as it always
was), `TouchFill=RRGGBBAA` (default 1E202E82, the old fill), `TouchFillOn=on|off` (default off), each written only when not the
default, so an old config gives outlines only. UISetting keys `touchoutline`, `touchfill` (the RGBA as an int), `touchfillon`,
`touchcolorreset`. The drawing is shared (sim_touch.cpp DrawControls: phones and the desktop's BWPORT_TOUCH window): a pressed button
is tinted amber (white when the fill is near amber), with or without a fill; the labels turn dark on a light fill. With the fill off,
the labels, arrows, the menu's bars and the layout glyph have a dark shadow one unit down and right, so they read over a bright game
picture (`BWPORT_TOUCH_INKSHADOW=0`: none, for A/B). A colour value is 8 hex digits (RRGGBBAA) or 6 (RRGGBB, opaque), a `#` first
allowed; `TouchFillOn` is on/1/true/yes or off/0/false/no in any case; anything else is logged and ignored. The layout editor's
own colours (the red for a control over the touch screen) are not these. Android (2026-12-03): the same four rows; Outline and
Fill colour open a dialog with a swatch over grey and Red, Green, Blue and Opacity sliders (OK applies; the system has no colour picker
with opacity on Android), Fill colour shows only while Fill is on, Reset colours; the buttons show the change when the screen closes.

## Leaving the game (Restart to title, Games)

Both ask first, with three choices: **Save first** (the game's own save, what its menu's Save writes, then the leave:
docs/save-first.md), the leave itself (**Restart** / **Leave** / **Games**: unsaved progress is lost) and **Cancel**. Save first is
greyed out, with the line "Save first: the game can't save here right now.", where the game's own menu would not offer Save (a
battle, a menu, a script, the Union Room, the Safari Zone and the like). Desktop: the Game menu's Restart to title... and Games...
popups (Save first, Restart/Leave, Cancel; "Saving..." while it writes, "The game couldn't save here. Nothing was left." if it
could not). iOS: the Games and Restart buttons' alerts at the top of the sheet (Cancel, Save first, Restart/Leave; the save runs once
the sheet is closed). Android: the same rows' dialogs (Save first is the neutral button). Quit (desktop) still closes at once.

## Display and metrics (the metrics group, for iOS)

One row, **Metrics: Off / Compact / Detailed** (UISetting key `metrics` 0/1/2; the old `overlay` on/off + `detail` rows are gone), and
**Corner** (`corner`, Top left / Top right) that is greyed (Android) or hidden (iOS) while Metrics is Off. PC: menu "Display and metrics"
(Metrics, corner, controller panel); the cfgscript key `metrics=off|compact|detailed`. Android (SettingsScreen.java) root page, in order:
Speed >, Rendering > (two sub-pages with a Back button next to Done and the system Back key), Sound (Volume, Sound quality), Controller
(Hide touch controls...), Metrics (Metrics, Corner), About. Speed page: Fast-forward, Battle, Text, Transitions, Walk, Run, Surf, Save speed,
Music at normal speed. Rendering page: Renderer, Resolution, Antialiasing, 3D renderer, Texture smoothing (Off/Bilinear/Mipmaps), 2D filter
(Off/Scale2x/MMPX), Lines, Edge marking, Fog, Colour, Smooth motion, Skip frames when slow. Texture smoothing, 2D filter, Lines, Edge marking,
Fog and Colour are greyed at Resolution 1x (footer says so). iOS (ios_settings.m, as built 2026-11-21): the
same root and pages, Speed and Rendering pushed as table controllers with Done on each; the Rendering page in sections Display (Renderer,
Resolution, Antialiasing, 3D renderer), Look at 2x and above (Texture smoothing, 2D filter, Lines, Edge marking, Fog DS / Smooth, Colour
DS / Full: greyed at 1x, the footer says so), Timing (Smooth motion, Skip frames when slow) and Advanced (Graphics API); the old Texture
filter row is gone (`filter` still reads/writes "bilinear or more"). Fog and Colour are two-choice menus on iOS (switches on Android).
The settings test hook takes page=NAME|back (any page, two deep).

## Haptics (iOS, 2026-11-25)

**Haptics** (`haptics`, ini `Haptics=on|off`, default on) is the first row of the iOS Controls page (Hide with a
controller is its second row). On: a light tap (UIImpactFeedbackGenerator, Light)
when a touch button (A B X Y L R Start Select) goes down, when the D-pad leaves its dead zone, and when it takes another direction
under a sliding finger (Up, Up-Right, Right: a tap at each); never while a button or direction is held. The D-pad taps at most once
in 60 ms (a thumb resting on the line between two directions would flip them and buzz). The menu and fast-forward buttons, the
touch screen and a controller's buttons give no tap. sim_touch.cpp Haptic decides, after the press is in the pad bits;
port/src/ios_input.m makes the tap on the main run loop's next turn (the game runs on the main thread, and UIKit's generators are
main-thread only), so the touch's delivery and the input latency are not held up; BWPORT_TOUCH_LOG=1 logs each tap's wait and cost.
The generator is made and prepared once at the touch setup and prepared again after each tap (a tap uses the prepared state up). The
desktop has no row and makes no tap (also in its BWPORT_TOUCH test window); Android has neither yet (docs/android-parity.md). The
key is written to every sim_config.ini, as HideTouchWithController is. The phone's own switch (Settings > Sounds & Haptics > System
Haptics) must be on as well.
