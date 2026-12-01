package com.bwport.app;

import android.app.Activity;
import android.app.Presentation;
import android.content.Context;
import android.content.SharedPreferences;
import android.graphics.Color;
import android.graphics.Point;
import android.graphics.Rect;
import android.graphics.drawable.ColorDrawable;
import android.hardware.display.DisplayManager;
import android.os.Build;
import android.os.Handler;
import android.os.Looper;
import android.os.SystemClock;
import android.util.Log;
import android.util.SparseIntArray;
import android.view.Display;
import android.view.MotionEvent;
import android.view.Surface;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.View;
import android.view.ViewGroup;
import android.view.Window;
import android.view.WindowInsets;
import android.view.WindowInsetsController;
import android.view.WindowManager;
import android.widget.FrameLayout;

import java.lang.reflect.Method;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Locale;

/**
 * Dual-screen devices (docs/android-dual-screen.md): when the system lists a second display that apps may present on (a foldable's
 * cover or bottom panel, a handheld's second screen, a TV, the emulator's overlay display), the game's other DS screen is drawn on it.
 * The game itself is one SDL window on the first display; the second display is a Presentation holding a SurfaceView whose
 * Surface goes to libntr (port/src/android_dual.c, nativeSetSurface), which makes an EGL surface of it on the game's GL thread
 * and draws there. Touches on the second display go back through nativeTouch (the first finger, normalised over the view).
 *
 * Choice of the display (scan): every display is listed in the log with its id, name, flags, type, state, size, rate and rotation, and why
 * it was taken or left. The strict tier is DISPLAY_CATEGORY_PRESENTATION with FLAG_PRESENTATION set and FLAG_PRIVATE clear; only when it
 * is empty the lenient tier (every other display, display 0 too when the game runs elsewhere) is tried, and the system may still refuse.
 * Candidates rank built-in handheld panels, then external HDMI / USB-C, then wifi / cast, then virtual and overlay displays; a virtual display
 * named like the default one (the Odin 2's twin) is skipped; a display named in Settings goes first. The display in use stays while it
 * is valid. A refusal is retried 5 times 300 ms apart (cleared on start, resume and a display change), then the next candidate is tried.
 *
 * Placement (applyPlacement -> nativeSetPlacement): which DS screen the first display shows by the device (AYN Thor: the top one;
 * AYANEO Pocket DS, Retroid with the dual-screen add-on: the touch screen), else by shape (two built-in panels: the one nearer 4:3, then the
 * smaller, gets the touch screen), a TV / cast / glasses display always gets the top screen. A portrait second display turns the picture 90
 * degrees by default; Settings can set the turn and the fit. The Settings row Swap inverts the placement natively.
 *
 * Lifecycle: shown from onStart/onResume, dismissed first thing in onStop. The statics belong to the newest activity: an older instance's
 * onStop / onPause that arrives after the new one's onStart changes nothing. The native side recovers by itself when the game's GL context
 * is recreated; only after its stall guard dropped the surface (nativeMode() 0 with a live Surface) the Surface is handed over again, at
 * most every 5 s, backing off to a minute. All of this runs on the main thread.
 */
final class DualScreen {
    private static final String TAG = "bwport";
    private static final int MAX_TRIES = 5;       // refusals of one display before the next candidate is tried
    private static final long RETRY_MS = 300;
    private static final long WATCH_MS = 5000;    // the stall-drop check and the shortest wait before a re-send

    static native void nativeSetSurface(Surface surface);
    static native void nativeTouch(float nx, float ny, int action);
    static native int nativeMode();
    static native int nativeSetting();
    static native void nativeSetPlacement(int touchOnMain, int rot2, int fit2);

    private static Activity sAct;              // the newest activity (onStart / onResume)
    private static Activity sPresAct;          // the activity the Presentation was made with
    private static boolean sStarted;           // between onStart and onStop
    private static boolean sResumed;
    private static boolean sListening;
    private static boolean sNativeOk = true;
    private static Presentation sPres;
    private static SurfaceView sView;
    private static boolean sSurfaceLive;       // the SurfaceView has a valid Surface
    private static int sDisplayId = -1;
    private static Display sDisplay;
    private static String sStatus = "none";    // the Settings line
    private static final SparseIntArray sFail = new SparseIntArray();
    private static String sLastScan = "";
    private static int sPlSent = -1;
    private static long sSentAt;
    private static long sBackoff = WATCH_MS;
    private static final Handler sHandler = new Handler(Looper.getMainLooper());
    private static final Runnable sRefreshRun = new Runnable() {
        @Override
        public void run() {
            refresh();
        }
    };

    private DualScreen() {}

    // ---- lifecycle hooks (BwportActivity) ------------------------------------------------------------------------------------------

    static void onStart(Activity a) {
        sAct = a;
        sStarted = true;
        listen(true);
        sFail.clear();
        refresh(true);
    }

    static void onResume(Activity a) {
        sAct = a;
        sResumed = true;
        sFail.clear();
        refresh(true);
        watchStart();
    }

    static void onPause(Activity a) {
        if (a != sAct) {
            return;   // an older instance: the newer one owns the statics
        }
        sResumed = false;
        sHandler.removeCallbacks(sWatch);
    }

    /** First thing in onStop: the Presentation goes before the game's surfaces are lost. */
    static void onStop(Activity a) {
        if (a != sAct) {
            return;   // an older instance stopping after the new one started: its Presentation is replaced by refresh, not dismissed here
        }
        sStarted = false;
        sResumed = false;
        sHandler.removeCallbacks(sWatch);
        sHandler.removeCallbacks(sRefreshRun);
        listen(false);
        dismiss();
    }

    /** A rotation or a window move: the display may report its new rotation a frame later. */
    static void onConfigurationChanged(Activity a) {
        if (a != sAct) {
            return;
        }
        sHandler.removeCallbacks(sRefreshRun);
        sHandler.postDelayed(sRefreshRun, 100);
    }

    /** The Settings row changed (or a display came or went): show, dismiss or move the Presentation as the setting and displays say. */
    static void refresh() {
        refresh(false);
    }

    private static void refresh(boolean force) {
        if (!sNativeOk || sAct == null || !sStarted) {
            return;
        }
        int setting;
        try {
            setting = nativeSetting();
        } catch (UnsatisfiedLinkError e) {
            sNativeOk = false;
            Log.w(TAG, "dual screen: no native side: " + e);
            return;
        }
        if (setting < 0) {
            // the native config (sim_config.ini) is not read yet: its default would show a Presentation an Off setting then removes
            sHandler.removeCallbacks(sRefreshRun);
            sHandler.postDelayed(sRefreshRun, RETRY_MS);
            return;
        }
        Cand pick = scan(setting == 1, force);
        if (pick == null) {
            dismiss();
            return;
        }
        if (sPres != null && sPresAct == sAct && sDisplayId == pick.d.getDisplayId() && sPres.isShowing()) {
            sDisplay = pick.d;
            applyPlacement(pick);
            return;
        }
        dismiss();
        show(pick);
    }

    // ---- display choice ------------------------------------------------------------------------------------------------------------

    private static final class Cand {
        Display d;
        int tier;        // 0 built-in panel, 1 external HDMI / USB-C, 2 wifi / cast, 3 virtual / overlay
        boolean strict;
        boolean chosen;  // named in Settings
    }

    private static Method sGetType;
    private static boolean sGetTypeTried;

    /** Display.getType() is hidden API (1 internal, 2 external, 3 wifi, 4 overlay, 5 virtual): -1 when it cannot be read. */
    private static int typeOf(Display d) {
        try {
            if (!sGetTypeTried) {
                sGetTypeTried = true;
                sGetType = Display.class.getMethod("getType");
            }
            if (sGetType != null) {
                return (Integer) sGetType.invoke(d);
            }
        } catch (Throwable t) {
            sGetType = null;
        }
        return -1;
    }

    private static String typeName(int t) {
        switch (t) {
            case 1: return "internal";
            case 2: return "external";
            case 3: return "wifi";
            case 4: return "overlay";
            case 5: return "virtual";
            default: return "unknown";
        }
    }

    private static String stateName(int s) {
        switch (s) {
            case Display.STATE_OFF: return "off";
            case Display.STATE_ON: return "on";
            case Display.STATE_DOZE: return "doze";
            case Display.STATE_DOZE_SUSPEND: return "doze-suspend";
            case Display.STATE_VR: return "vr";
            case Display.STATE_ON_SUSPEND: return "on-suspend";
            default: return "unknown";
        }
    }

    private static boolean has(String n, String... parts) {
        for (String p : parts) {
            if (n.contains(p)) {
                return true;
            }
        }
        return false;
    }

    private static int tierOf(Display d, int type) {
        switch (type) {
            case 1: return 0;
            case 2: return 1;
            case 3: return 2;
            case 4:
            case 5: return 3;
            default: break;
        }
        String n = String.valueOf(d.getName()).toLowerCase(Locale.ROOT);
        if (has(n, "overlay", "virtual", "hidden", "capture", "webrtc")) return 3;
        if (has(n, "cast", "wifi", "wi-fi", "wfd", "wireless")) return 2;
        if (has(n, "hdmi", "external", "displayport", "usb")) return 1;
        if (has(n, "built", "internal", "screen")) return 0;
        return 1;
    }

    private static String tierName(int t) {
        switch (t) {
            case 0: return "built-in";
            case 1: return "external";
            case 2: return "wifi/cast";
            default: return "virtual";
        }
    }

    private static boolean hiddenName(String n) {
        return n != null && (n.contains("HiddenDisplay") || n.contains("WebRTC_ScreenCapture"));
    }

    /** The display the game runs on. */
    @SuppressWarnings("deprecation")
    private static Display myDisplay() {
        Display mine = sAct.getWindowManager().getDefaultDisplay();
        return mine;
    }

    private static String sizeOf(Display d) {
        Point p = new Point();
        try {
            d.getRealSize(p);
        } catch (RuntimeException e) {
            return "?";
        }
        return p.x + "x" + p.y;
    }

    /**
     * Lists the displays (the log lines when the table changed or force is set) and returns the one to use, null for none (or the
     * setting Off). Sets sStatus.
     */
    private static Cand scan(boolean off, boolean force) {
        DisplayManager dm = (DisplayManager) sAct.getSystemService(Context.DISPLAY_SERVICE);
        if (dm == null) {
            sStatus = "none";
            return null;
        }
        Display mine = myDisplay();
        int myId = mine != null ? mine.getDisplayId() : Display.DEFAULT_DISPLAY;
        Display def = dm.getDisplay(Display.DEFAULT_DISPLAY);
        String defName = def != null ? def.getName() : null;
        List<Integer> pres = new ArrayList<>();
        for (Display d : dm.getDisplays(DisplayManager.DISPLAY_CATEGORY_PRESENTATION)) {
            pres.add(d.getDisplayId());
        }
        String pref = prefDisplay();
        List<Cand> strict = new ArrayList<>();
        List<Cand> lenient = new ArrayList<>();
        StringBuilder log = new StringBuilder();
        log.append("display list (game on display ").append(myId).append(", setting ").append(off ? "Off" : "on").append(", chosen \"")
            .append(pref).append("\"):");
        for (Display d : dm.getDisplays()) {
            int id = d.getDisplayId();
            int f = d.getFlags();
            int type = typeOf(d);
            Cand c = new Cand();
            c.d = d;
            c.tier = tierOf(d, type);
            String name = d.getName();
            String why;
            if (id == myId) {
                why = "the game's own display";
            } else if (sFail.get(id) >= MAX_TRIES) {
                why = "refused " + sFail.get(id) + " times";
            } else if ((f & Display.FLAG_PRIVATE) != 0) {
                why = "private";
            } else if (d.getState() == Display.STATE_OFF) {
                why = "state off";
            } else if (!d.isValid()) {
                why = "not valid";
            } else if (hiddenName(name)) {
                why = "excluded name";
            } else if (defName != null && id != Display.DEFAULT_DISPLAY && defName.equals(name) && type != 1 && type != 2) {
                why = "virtual twin of the default display";
            } else if (pres.contains(id) && (f & Display.FLAG_PRESENTATION) != 0) {
                c.strict = true;
                strict.add(c);
                why = "candidate, " + tierName(c.tier);
            } else {
                lenient.add(c);
                why = "lenient candidate, " + tierName(c.tier) + (pres.contains(id) ? ", no presentation flag" : ", not a presentation display");
            }
            Display.Mode m = d.getMode();
            log.append("\n  id=").append(id).append(" \"").append(name).append("\" flags=0x").append(Integer.toHexString(f))
                .append(" type=").append(typeName(type)).append(" state=").append(stateName(d.getState())).append(" size=").append(sizeOf(d))
                .append(" hz=").append(String.format(Locale.ROOT, "%.1f", d.getRefreshRate())).append(" rot=").append(d.getRotation() * 90)
                .append(m != null ? " mode=" + m.getPhysicalWidth() + "x" + m.getPhysicalHeight() : "").append(" -> ").append(why);
        }
        List<Cand> list = strict.isEmpty() ? lenient : strict;
        Collections.sort(list, (a, b) -> a.tier != b.tier ? a.tier - b.tier : a.d.getDisplayId() - b.d.getDisplayId());
        boolean named = false;
        if (pref.length() > 0) {
            for (Cand c : list) {
                if (pref.equals(c.d.getName())) {
                    c.chosen = true;
                    named = true;
                    break;
                }
            }
            if (!named) {
                log.append("\n  chosen display \"").append(pref).append("\" is not here: Auto");
            }
        }
        // the choice: a named display first; else the one in use while it is still valid; else the best rank
        Cand pick = null;
        for (Cand c : list) {
            if (c.chosen) {
                pick = c;
            }
        }
        if (pick == null && sPres != null) {
            for (Cand c : list) {
                if (c.d.getDisplayId() == sDisplayId) {
                    pick = c;
                }
            }
        }
        if (pick == null && !list.isEmpty()) {
            pick = list.get(0);
        }
        if (pick != null) {
            log.append("\n  picked display ").append(pick.d.getDisplayId()).append(" \"").append(pick.d.getName()).append("\" (")
                .append(pick.chosen ? "named in Settings" : pick.d.getDisplayId() == sDisplayId ? "in use" : tierName(pick.tier) + ", best rank")
                .append(pick.strict ? "" : ", lenient tier").append(")");
            sStatus = pick.d.getName() + " (id " + pick.d.getDisplayId() + ")" + (off ? ", not used: Dual screen is Off" : "");
        } else {
            log.append("\n  no second display");
            sStatus = "none";
        }
        String text = log.toString();
        if (force || !text.equals(sLastScan)) {
            sLastScan = text;
            Log.i(TAG, "dual screen: " + text);
        }
        return off ? null : pick;
    }

    /** Names of the displays one could choose now (strict, else lenient candidates), for the Settings row. */
    static List<String> candidateNames() {
        List<String> out = new ArrayList<>();
        if (sAct == null) {
            return out;
        }
        DisplayManager dm = (DisplayManager) sAct.getSystemService(Context.DISPLAY_SERVICE);
        if (dm == null) {
            return out;
        }
        Display mine = myDisplay();
        int myId = mine != null ? mine.getDisplayId() : Display.DEFAULT_DISPLAY;
        for (Display d : dm.getDisplays()) {
            int f = d.getFlags();
            if (d.getDisplayId() == myId || (f & Display.FLAG_PRIVATE) != 0 || !d.isValid() || hiddenName(d.getName())) {
                continue;
            }
            String n = d.getName();
            if (n != null && !out.contains(n)) {
                out.add(n);
            }
        }
        return out;
    }

    /** The Settings status line. */
    static String status() {
        return sStatus;
    }

    // ---- what the user chose (Settings), kept here ---------------------------------------------------------------------------------

    private static SharedPreferences prefs() {
        return sAct.getSharedPreferences("bwport_dual", Context.MODE_PRIVATE);
    }

    /** "" = Auto, else the display's name. */
    static String prefDisplay() {
        return sAct == null ? "" : prefs().getString("display", "");
    }

    /** -1 Auto, else 0 / 90 / 180 / 270. */
    static int prefRot() {
        return sAct == null ? -1 : prefs().getInt("rot", envInt("BWPORT_DUAL_ROT", -1));   // (the env: a test's start value)
    }

    /** 0 Fit, 1 Fill, 2 Integer. */
    static int prefFit() {
        return sAct == null ? 0 : prefs().getInt("fit", envInt("BWPORT_DUAL_FIT", 0));
    }

    private static int envInt(String k, int def) {
        try {
            String v = System.getenv(k);
            return v == null ? def : Integer.parseInt(v.trim());
        } catch (RuntimeException e) {
            return def;
        }
    }

    static void setPrefDisplay(String name) {
        if (sAct != null) {
            prefs().edit().putString("display", name == null ? "" : name).apply();
            refresh(true);
        }
    }

    static void setPrefRot(int deg) {
        if (sAct != null) {
            prefs().edit().putInt("rot", deg).apply();
            refresh(true);
        }
    }

    static void setPrefFit(int fit) {
        if (sAct != null) {
            prefs().edit().putInt("fit", fit).apply();
            refresh(true);
        }
    }

    // ---- placement -----------------------------------------------------------------------------------------------------------------

    private static double aspect(int w, int h) {
        return Math.max(w, h) / (double) Math.max(1, Math.min(w, h));
    }

    /** 1 when the DS touch screen belongs on the first (main) display, 0 when the second display has it. why gets the rule. */
    private static int autoTouchOnMain(Cand second, StringBuilder why) {
        String man = Build.MANUFACTURER == null ? "" : Build.MANUFACTURER.toLowerCase(Locale.ROOT);
        String model = Build.MODEL == null ? "" : Build.MODEL.toLowerCase(Locale.ROOT);
        if (man.contains("retroid")) {
            why.append("Retroid with the dual-screen add-on: touch screen on the main display");
            return 1;
        }
        if (man.contains("ayaneo") && model.contains("pocket") && model.contains("ds")) {
            why.append("AYANEO Pocket DS: touch screen on the main display");
            return 1;
        }
        if (second.tier <= 1 && man.contains("ayn") && model.contains("thor")) {
            why.append("AYN Thor: the main display is the top screen");
            return 0;
        }
        if (second.tier >= 1) {
            why.append(tierName(second.tier)).append(" display: it shows the top screen, the touch screen stays on the main display");
            return 1;
        }
        // two built-in panels, device not in the table: the panel nearer 4:3, else the smaller, is the touch screen
        Display mine = myDisplay();
        Point a = new Point();
        Point b = new Point();
        if (mine == null) {
            why.append("no main display size: second display is the touch screen");
            return 0;
        }
        mine.getRealSize(a);
        second.d.getRealSize(b);
        double ca = Math.abs(aspect(a.x, a.y) - 4.0 / 3.0);
        double cb = Math.abs(aspect(b.x, b.y) - 4.0 / 3.0);
        if (Math.abs(ca - cb) > 0.08) {
            why.append("shape: the panel nearer 4:3 is the touch screen (main ").append(String.format(Locale.ROOT, "%.2f", aspect(a.x, a.y)))
                .append(", second ").append(String.format(Locale.ROOT, "%.2f", aspect(b.x, b.y))).append(")");
            return ca < cb ? 1 : 0;
        }
        long pa = (long) a.x * a.y;
        long pb = (long) b.x * b.y;
        if (Math.abs(pa - pb) * 20 > Math.max(pa, pb)) {
            why.append("shape: the smaller built-in panel is the touch screen");
            return pa < pb ? 1 : 0;
        }
        why.append("two alike panels: second display is the touch screen");
        return 0;
    }

    /** Hands nativeSetPlacement the device's idea of the placement and the user's rotation and fit, when it differs from the last one. */
    private static void applyPlacement(Cand second) {
        StringBuilder why = new StringBuilder();
        int touchOnMain = autoTouchOnMain(second, why);
        int rot = prefRot();
        String rwhy = "set in Settings";
        if (rot < 0) {
            Point p = new Point();
            second.d.getRealSize(p);
            rot = p.y > p.x ? 90 : 0;
            rwhy = rot == 90 ? "portrait second display" : "landscape second display";
        }
        int fit = prefFit();
        int packed = touchOnMain | (rot / 90) << 1 | fit << 4;
        if (packed == sPlSent) {
            return;
        }
        try {
            nativeSetPlacement(touchOnMain, rot, fit);
            sPlSent = packed;
            Log.i(TAG, "dual screen: placement touchOnMain=" + touchOnMain + " (" + why + ") rot2=" + rot + " (" + rwhy + ") fit2=" + fit);
        } catch (UnsatisfiedLinkError e) {
            sNativeOk = false;
        }
    }

    // ---- the Presentation ----------------------------------------------------------------------------------------------------------

    private static void show(Cand c) {
        final Display d = c.d;
        try {
            final Presentation p = new Presentation(sAct, d);
            p.getWindow().setBackgroundDrawable(new ColorDrawable(Color.BLACK));
            p.getWindow().addFlags(WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE | WindowManager.LayoutParams.FLAG_NOT_TOUCH_MODAL
                | WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON | WindowManager.LayoutParams.FLAG_FULLSCREEN);
            if (Build.VERSION.SDK_INT >= 28) {
                p.getWindow().getAttributes().layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
            }
            FrameLayout root = new FrameLayout(p.getContext());
            root.setBackgroundColor(Color.BLACK);
            SurfaceView sv = new SurfaceView(p.getContext());
            sv.getHolder().addCallback(new SurfaceHolder.Callback() {
                @Override
                public void surfaceCreated(SurfaceHolder h) {}

                @Override
                public void surfaceChanged(SurfaceHolder h, int format, int w, int hgt) {
                    if (sView != null && sView.getHolder() == h) {
                        sSurfaceLive = true;
                        frameRate(h.getSurface());
                        sendSurface(h.getSurface());
                    }
                }

                @Override
                public void surfaceDestroyed(SurfaceHolder h) {
                    if (sView != null && sView.getHolder() == h) {
                        sSurfaceLive = false;
                        sendSurface(null);
                    }
                }
            });
            sv.setOnTouchListener(sTouch);
            sv.addOnLayoutChangeListener((v, l, t, r, b, ol, ot, or, ob) -> {
                if (Build.VERSION.SDK_INT >= 29 && r - l > 0 && b - t > 0) {
                    // an edge swipe on the touch screen is the stylus, not the system's Back gesture (the system caps the strip it honours)
                    v.setSystemGestureExclusionRects(Collections.singletonList(new Rect(0, 0, r - l, b - t)));
                }
                hideBars(p);
            });
            root.addView(sv, new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
            p.setContentView(root);
            p.setOnDismissListener(di -> {
                if (sPres == p) {
                    sPres = null;
                    sView = null;
                    sSurfaceLive = false;
                    sDisplayId = -1;
                    sendSurface(null);
                }
            });
            sPres = p;
            sPresAct = sAct;
            sView = sv;
            sDisplayId = d.getDisplayId();
            sDisplay = d;
            applyPlacement(c);   // before the surface exists: the first picture is already placed
            p.show();
            hideBars(p);
            sFail.delete(d.getDisplayId());
            Log.i(TAG, "dual screen: presentation on display " + d.getDisplayId() + " \"" + d.getName() + "\"");
        } catch (WindowManager.InvalidDisplayException | WindowManager.BadTokenException | IllegalStateException e) {
            int n = sFail.get(d.getDisplayId()) + 1;
            sFail.put(d.getDisplayId(), n);
            Log.w(TAG, "dual screen: display " + d.getDisplayId() + " refused (" + n + "/" + MAX_TRIES + "): " + e);
            sPres = null;
            sView = null;
            sDisplayId = -1;
            sSurfaceLive = false;
            sHandler.removeCallbacks(sRefreshRun);
            // a transient refusal (the old Presentation still going away) is retried; after MAX_TRIES the next candidate is tried
            sHandler.postDelayed(sRefreshRun, n < MAX_TRIES ? RETRY_MS : 0);
        }
    }

    /** Immersive: no status or navigation bar over the second screen (the system draws them over a not-focusable window otherwise). */
    private static void hideBars(Presentation p) {
        try {
            Window w = p.getWindow();
            if (Build.VERSION.SDK_INT >= 30) {
                WindowInsetsController ic = w.getInsetsController();
                if (ic != null) {
                    ic.hide(WindowInsets.Type.systemBars());
                    ic.setSystemBarsBehavior(WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE);
                }
            } else {
                w.getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_FULLSCREEN | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY | View.SYSTEM_UI_FLAG_LAYOUT_STABLE | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION);
            }
        } catch (RuntimeException e) {
            Log.w(TAG, "dual screen: hide bars: " + e);
        }
    }

    /** 60 Hz for the second surface, as the game's own (Platform.java): a 120 Hz panel does not need more for a 60 fps game. */
    private static void frameRate(Surface s) {
        try {
            if (Build.VERSION.SDK_INT >= 31) {
                s.setFrameRate(60f, Surface.FRAME_RATE_COMPATIBILITY_DEFAULT, Surface.CHANGE_FRAME_RATE_ALWAYS);
            } else if (Build.VERSION.SDK_INT >= 30) {
                s.setFrameRate(60f, Surface.FRAME_RATE_COMPATIBILITY_DEFAULT);
            }
        } catch (RuntimeException e) {
            Log.w(TAG, "dual screen: setFrameRate: " + e);
        }
    }

    private static void dismiss() {
        Presentation p = sPres;
        if (p == null) {
            return;
        }
        sPres = null;
        sView = null;
        sSurfaceLive = false;
        sDisplayId = -1;
        try {
            p.dismiss();   // surfaceDestroyed is not forwarded any more (sView is null): tell the native side here
        } catch (RuntimeException e) {
            Log.w(TAG, "dual screen: dismiss: " + e);
        }
        sendSurface(null);
    }

    private static void sendSurface(Surface s) {
        if (!sNativeOk) {
            return;
        }
        try {
            nativeSetSurface(s);
            if (s != null) {
                sSentAt = SystemClock.uptimeMillis();
            }
        } catch (UnsatisfiedLinkError e) {
            sNativeOk = false;
        }
    }

    // ---- hot-plug ------------------------------------------------------------------------------------------------------------------

    private static final DisplayManager.DisplayListener sListener = new DisplayManager.DisplayListener() {
        @Override
        public void onDisplayAdded(int id) {
            sFail.delete(id);
            refresh();
        }

        @Override
        public void onDisplayRemoved(int id) {
            sFail.delete(id);
            if (id == sDisplayId) {
                dismiss();
            }
            refresh();
        }

        @Override
        public void onDisplayChanged(int id) {
            // a panel switching off or coming back (STATE_OFF), a rotation, a new size: the choice and the placement may change
            sFail.delete(id);
            refresh();
        }
    };

    private static void listen(boolean on) {
        if (sAct == null || on == sListening) {
            return;
        }
        DisplayManager dm = (DisplayManager) sAct.getSystemService(Context.DISPLAY_SERVICE);
        if (dm == null) {
            return;
        }
        if (on) {
            dm.registerDisplayListener(sListener, sHandler);
        } else {
            dm.unregisterDisplayListener(sListener);
        }
        sListening = on;
    }

    // ---- after the native stall guard dropped the surface --------------------------------------------------------------------------

    private static void watchStart() {
        sHandler.removeCallbacks(sWatch);
        sBackoff = WATCH_MS;
        sHandler.postDelayed(sWatch, WATCH_MS);
    }

    /**
     * The native side drops a surface that stalls (three slow swaps) and holds a new one off for 5 s: nativeMode() reads 0 while Java still
     * holds a live Surface. It is handed over again, not faster than every 5 s and backing off to a minute while it keeps failing. (A GL
     * context restart needs nothing: the native side keeps the window and makes a new EGL surface itself.)
     */
    private static final Runnable sWatch = new Runnable() {
        @Override
        public void run() {
            if (!sResumed || !sNativeOk) {
                return;
            }
            try {
                if (nativeMode() != 0) {
                    sBackoff = WATCH_MS;
                } else if (sPres != null && sSurfaceLive && sView != null && nativeSetting() != 1 && !SettingsScreen.isOpen()
                    && SystemClock.uptimeMillis() - sSentAt >= sBackoff) {
                    Log.i(TAG, "dual screen: native side shows no second display: handing the surface over again (wait " + sBackoff / 1000 + " s)");
                    sendSurface(sView.getHolder().getSurface());
                    sBackoff = Math.min(sBackoff * 2, 60000);
                }
            } catch (UnsatisfiedLinkError e) {
                sNativeOk = false;
                return;
            }
            sHandler.postDelayed(this, WATCH_MS);
        }
    };

    // ---- touch ----------------------------------------------------------------------------------------------------------------------

    private static int sPid = -1;

    private static final View.OnTouchListener sTouch = new View.OnTouchListener() {
        @Override
        public boolean onTouch(View v, MotionEvent e) {
            if (!sNativeOk || v.getWidth() <= 0 || v.getHeight() <= 0) {
                return true;
            }
            int a = e.getActionMasked();
            int action;
            int idx;
            if (a == MotionEvent.ACTION_DOWN) {
                sPid = e.getPointerId(0);
                v.requestUnbufferedDispatch(e);
                idx = 0;
                action = 0;
            } else {
                idx = sPid < 0 ? -1 : e.findPointerIndex(sPid);
                if (idx < 0) {
                    return true;
                }
                if (a == MotionEvent.ACTION_MOVE) {
                    action = 1;
                } else if (a == MotionEvent.ACTION_UP || a == MotionEvent.ACTION_CANCEL) {
                    action = 2;
                } else if (a == MotionEvent.ACTION_POINTER_UP && e.getActionIndex() == idx) {
                    action = 2;
                } else {
                    return true;
                }
            }
            try {
                nativeTouch(e.getX(idx) / v.getWidth(), e.getY(idx) / v.getHeight(), action);
            } catch (UnsatisfiedLinkError ex) {
                sNativeOk = false;
            }
            if (action == 2) {
                sPid = -1;
            }
            return true;
        }
    };
}
