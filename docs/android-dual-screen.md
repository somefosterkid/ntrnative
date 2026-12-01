# Android dual screen (second display shows the other DS screen)

On a device with a second display that apps may present on (a handheld's lower panel, a foldable's cover screen, the emulator's
overlay display), the game draws one DS screen on each display. Without such a display nothing changes: both screens are stacked on
the first display as before.

## How it works

- libntr (sim_dual.cpp, port/src/android_dual.c) owns the drawing and the touch mapping: the second display is a second EGL surface
  made on the game's GL thread from the Surface that Java hands over; the picture is the 4:3 fitted half of the game's texture.
  The contract (the four JNI natives, what mode 0 / 1 / 2 mean) is in the head comment of DualScreen.java and in sim_dual.cpp.
- tools/android/app/src/main/java/com/bwport/app/DualScreen.java is the Java half. Every refresh lists all displays in the log
  (`dual screen: display list ...`: id, name, flags, type, state, size, refresh rate, rotation, and why each was taken or left, then
  `picked display N`). Strict tier: `getDisplays(DISPLAY_CATEGORY_PRESENTATION)` with FLAG_PRESENTATION set and FLAG_PRIVATE clear; only
  when it finds nothing the lenient tier (every other display, display 0 too when the game runs on another one; the system may still
  refuse). Left out in both: the game's own display, STATE_OFF, invalid, HiddenDisplay / WebRTC_ScreenCapture, a virtual display named
  like the default display (the Odin 2's twin). Rank: built-in handheld panel, external HDMI / USB-C, wifi / cast, virtual / overlay (the
  hidden `Display.getType()` by reflection, the name when that fails); the display in use stays while it is valid; a display named in
  Settings goes first. A `Presentation` (black, one SurfaceView, FLAG_NOT_FOCUSABLE | NOT_TOUCH_MODAL | KEEP_SCREEN_ON | FULLSCREEN,
  system bars hidden, system gesture exclusion over the whole view on API 29+, `Surface.setFrameRate(60)` on API 30+) passes its Surface to
  `nativeSetSurface` and the first finger to `nativeTouch`. A refusal (BadTokenException / InvalidDisplayException) is retried 5 times
  300 ms apart, then the next candidate is tried; the count is cleared on start, resume and a display change.
- Placement: `nativeSetPlacement(touchOnMain, rot2, fit2)` is sent whenever Java's idea changes (never repeated: the native side resets a
  finger on each call). touchOnMain by the device table (below), else by shape, a TV / cast / glasses display always shows the top screen
  and the touch screen (with the soft pad) stays on the first display. rot2 = 90 for a portrait second display, else 0; fit2 = Fit.
  Settings -> Controller has the status line, a display chooser (Auto or a name, persisted), the rotation (Auto / 0 / 90 / 180 / 270) and
  the fit (Fit / Fill / Integer); the last three live in SharedPreferences `bwport_dual` (the native side has no key for them). Test
  start values: env BWPORT_DUAL_ROT / BWPORT_DUAL_FIT when nothing is stored.
- BwportActivity calls DualScreen from onStart, onResume, onPause, onStop and onConfigurationChanged. The statics belong to the newest
  activity: an older instance's onStop / onPause arriving after the new onStart changes nothing, and refresh replaces a Presentation made
  with another activity. A DisplayListener (main looper) follows hot-plug. The native side recovers from a GL context restart by itself; only
  after its stall guard dropped the surface (`nativeMode()` 0 while Java holds a live Surface) a 5 s check hands the Surface over again, not
  faster than every 5 s and backing off to a minute (there is no 1 s poll any more).

The Java side asks `nativeSetting()` before it scans: it returns -1 until libntr has read sim_config.ini (`SIM_ConfigLoaded`), and DualScreen
retries every 300 ms. Before that the config held its zeros ("Auto"), so a `DualScreen=off` ini still got a Presentation for 0.2 s.

## The setting

Settings -> Controller -> Dual screen (ini `DualScreen=auto|off|swap`, `SIM_UISettingGet/Set("dualscreen")`, same row as the iOS list
once iOS has one):

- Auto: the first display shows the top screen (only a menu button is on screen), the second display the bottom screen with touch.
- Off: both screens stacked on the first display, the Presentation is dismissed.
- Swap: the first display is the bottom (touch) screen with the touch controls' menu button, the second display shows the top screen
  and ignores touches.

## Tested in the emulator (x86_64, headless, 11-26)

`adb shell settings put global overlay_display_devices "1240x1080/320"` makes display 2 (3 after a re-plug) "Overlay #1". The overlay
is drawn as a window on the first display, so a normal `screencap` shows both (`screencap -d` only takes physical displays). Black from
the save `downstairs`, vcore, 0.5-1x speed in the emulator. Screenshots (maintainer's scratch, not in git): t_nodual_stacked (no second
display, unchanged), t_dual_auto_room / t_dual_auto_xmenu (main: top screen, overlay: the bottom screen / the X menu),
t_touch_d2_opens_bag (`input -d 2 tap` on the second display's BAG button opens the Bag), t_swap_* (Swap: main shows the touch screen,
the overlay the top screen; a tap on the overlay did nothing, a tap on the main display opened the Bag), t_hotunplug_stacked (overlay
removed mid-game: stacked, 60 fps, no crash), t_hotplug_again_swap (plugged again: dual again, display 3), t_after_home_resume
(HOME then back: Presentation shown again, picture back; the log shows one `swap failed 0x300d` and `dual screen on` right after),
t_setting_off (Off: stacked with controls, overlay mirrors the first display), t_setting_auto_again (Auto again, dual again).
logcat shows `bwport: dual screen: presentation on display N "Overlay #1"` (Java) and `bwport: dual screen on (1240x1080)` /
`off (swap failed 0x300d)` / `off (display gone)` (libntr). The setting persists (`DualScreen=` in sim_config.ini).

## The "isn't responding" on an early unplug (dsf3, 11-26): not the second display

dsf2's first run got an ANR when the overlay display was removed ~3 s after the game started. It was a coincidence in time: the emulator
had just booted and its SIM load changed the device configuration (mcc/mnc) at that moment. BwportActivity's manifest `configChanges` did
not list mcc, mnc, fontScale, density, colorMode, touchscreen, so the system RELAUNCHED the activity; SDLActivity.onDestroy then calls
`mSDLThread.join()` and the game's thread never ends on SDL_QUIT (it goes on drawing into nothing), so the UI thread waited for ever
(ANR trace: `SDLActivity.onDestroy -> Thread.join` on the main thread; no second display needed: `adb shell settings put system font_scale 1.3`
5 s after the start does it, with and without the overlay). Fix: the manifest lists those changes (they only reach onConfigurationChanged),
and BwportActivity.onDestroy ends the `:game` process before SDL can join (a destroyed activity has no window to draw to; the launcher's
process lives on). Proof: font_scale at 8 s: before the fix `ANR in com.bwport.app:game`, onPause/onStop/onDestroy; after: three
onConfigurationChanged, no relaunch, no ANR (both with and without the overlay). Hot-unplug at 1, 2, 2.6, 3, 3.2, 3.6, 4.2, 5 s after the
start (20 runs on the old build, 10 on the new one): 0 ANR, the game goes on, the log shows `dual screen off (display gone)` or the one
harmless `swap failed 0x300d`; unplugging before `dual screen on` just leaves the stacked layout.

## Still needs a real device

- The display's flags and name on the real handheld (FLAG_PRESENTATION / FLAG_PRIVATE as the filter assumes; a name filter may be needed).
- Bottom-panel touch accuracy (the 4:3 letterbox mapping, edge clamping, unbuffered dispatch latency).
- Pacing: a 120 Hz top display with a 60 Hz bottom one; the second surface swaps with interval 0 on the game's thread.
- Gamepad focus after a touch on the bottom display (the Presentation is not focusable by design).
- Pause / resume timing of the surface on real hardware (the emulator showed one stale-surface swap error, recovered).
- A phone's Settings dialog: while it is open the game thread is stopped, so the second display shows the last picture; a surface
  created meanwhile appears when the dialog closes (the retry check may send it up to five times, harmless).

## Device table (the Auto placement; nobody has run it on the hardware yet)

| Device | Source | Auto |
|---|---|---|
| AYN Thor (MANUFACTURER AYN, MODEL contains Thor) | both panels internal; the top panel is primary (RGC guide, melonDS-android) | first display = top screen, second = touch screen |
| AYANEO Pocket DS | the bottom panel is primary | first display = touch screen (soft pad kept), second = top |
| Retroid with the dual-screen add-on (MANUFACTURER Retroid) | the add-on is natively portrait | touch screen on the first display, the add-on shows the top screen turned 90 degrees |
| two built-in panels, device not listed | shape | the panel nearer 4:3, else the smaller, is the touch screen |
| HDMI / USB-C / cast / glasses / overlay second display | no touch there | first display = touch screen with the soft pad, second = top screen |

Settings -> Controller -> Dual screen -> Swap inverts the table's choice.

## What to send us from a real device

`adb logcat -d | grep "dual screen"` (or Share latest log: log.txt has the same lines) after the game ran on the device with the second display
connected: the `display list` block (names, flags, types, sizes, rotation), `picked display`, `placement touchOnMain=... rot2=... fit2=...`,
`presentation on display`, `dual screen on (WxH)`; plus a photo of both panels and which panel the game was started on.

## Tested in the emulator, second round (dsf4, 11-26)

Emulator x86_64 headless, overlay `960x540/240` (the overlay window is drawn at half size at the top left of a screencap: crop it), Black from the
save `downstairs` with BWPORT_SKIPMENU=1 and `x@f400` (the X menu in ~25 s; the emulator ran 0.2-1.0x depending on the host's load: on a loaded host the
stall guard dropped and re-took the second display now and then, so wait for `dual screen on` and check the last state). Settings by uiautomator.

- Rotated second display (BWPORT_DUAL_ROT=90, DualScreen=swap so the touch screen is on the overlay): the touch screen is turned a quarter
  clockwise (menu text reads downward, status icons at the right edge). `input -d <overlay id> tap` on the BAG button AS DRAWN (rotated) opened the
  Bag (rotated, "It's empty."), a tap on the red X as drawn closed it again, the main display showed the top screen and the field.
- Fit / Fill / Integer (overlay 960x540): Fit is 4:3 at the full height (360x270 of the 480x270 window), Fill the whole window stretched, Integer 2x
  (256x192 in the window), centred. Three different pictures, no distortion beyond the mode.
- DualScreen=off with an overlay present: stacked layout with the touch controls; no presentation window of the game (the overlay mirrors the first display).
- No second display: unchanged stacked layout with the touch controls.
- Settings rows (Controller section): the status line ("Overlay #1 (id 5)", "..., not used: Dual screen is Off"), Display / rotation / fit rows render,
  are greyed while Dual screen is Off; rotation 90 and fit Fill chosen by tapping persisted over a restart (log: `rot2=90 (set in Settings) fit2=1`).
- Not covered: choosing a named display in the Display row (only one candidate here); 180 / 270 rotation.
- Seen, not fixed: with `DualScreen=off` in the ini the log still shows `presentation on display N` then `dual screen on` and 0.2 s later
  `off (display gone)` (the setting reaches Java before the native config is read: a short flash at the start); the "Second display" info row's label is
  squeezed to one letter per line when the status text is long (`..., not used: Dual screen is Off`).
