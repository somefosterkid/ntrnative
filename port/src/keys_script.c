// A key script in the exe itself, for runs nobody watches (tools/port_win64.sh run: Windows has no xdotool;
// tools/port_run.py presses keys with xdotool on Linux). Off unless BWPORT_KEYS is set.
//
// BWPORT_KEYS="start@100 a@110 a*0.5@115 down@120": each KEY[*HOLD]@SECONDS presses a DS button SECONDS after the
// start for HOLD seconds (default 0.1: the game reads the keys once a frame), as libntr's keyboard does: a bit of the
// key register (libntr's s_reg_PAD_KEYINPUT; reg_PAD_KEYINPUT is its read-only view) cleared, then set again.
// KEY: a b select start right left up down r l (the KEYINPUT bits), x y (the ARM7's word, HW_BUTTON_XY_BUF, as
// libntr's keyboard and gamepad press them).
// Host keys (rn80): "tab" (the Frame rate Unlimited toggle) and "space" (fast forward, held) are posted as SDL key events, as
// the keyboard would: "tab@f3000 tab@f6000" tests the toggle, "space*f300@f3000" a fast forward of 300 frames.
// WHEN is seconds, or fN for frame N of the V-blank count (OS_GetVBlankCount), as port_run.py's --keys: "start@f600".
// Touches (the phone's touch layout, libntr-ios-touch.patch; positions are window points): "tap:X,Y@f1700" a finger down at
// (X, Y) for 4 frames, "hold:X,Y@f1700-f1800" down at the first frame and up at the second (seconds without the f), and
// "stylus:X,Y@f1700[-f1800]" the DS touch screen's own pixel (0..255, 0..191) for 6 frames (or to the second frame) through
// libntr's bwport_touch_force (libntr-touchforce.patch): no window or touch layout, so it works in any desktop run (a
// tap: finger is a window point, which the desktop build's mouse-driven touch screen does not take), and
// "stylus:X0,Y0,X1,Y1@f1700-f1800" the same pixel pointer dragged from the first point to the second, and
// "drag:X0,Y0,X1,Y1@f1700-f1800" a finger moving from the first point to the second over that time ("drag:X0,Y0,X1,Y1,X2,Y2,...":
// through each point in turn, the time shared evenly between the legs; up to 16 points). They are pushed as SDL
// finger events (a finger id of its own each), as the screen would send them: they work wherever the touch layout does.
// On Apple systems they are pushed on the main thread's queue (libntr-ios-inputprio.patch): they reach the game as UIKit's touches
// do, when the main run loop runs (SDL's pump, the game's waits on iOS), and go through the touch layer's event filter.
// KEY[*HOLD]@WHEN#B: only in boot B (0: the first; 1: after the game's first OS_ResetSystem, the in-process restart, which
// otherwise plays the whole script again from its V-blank 0: a soft-reset test's L+R+START+SELECT would reset forever, hg40).
// HOLD is seconds, or fN for N frames ("down*f24@f3000": walking a step and a half whatever the frame rate). A frame
// key without *HOLD is held 4 frames.
#include <SDL2/SDL.h>
#include <nitro.h>
#include <pthread.h>
#ifdef __APPLE__
#include <dispatch/dispatch.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEYS_MAX 8192

typedef struct {
    u16 mask;
    int xy; // mask is in HW_BUTTON_XY_BUF (X, Y), not KEYINPUT
    double at;   // seconds after the start
    double hold; // seconds (frames if byFrame and no *HOLD)
    int byFrame; // at is a frame number
    int holdFrames;
    int boot;    // the boot it plays in (#B), -1: every boot
} KeyPress;

static KeyPress sKeys[KEYS_MAX];
static int sKeyCount;

enum { DRAG_PTS = 16 };
typedef struct {
    float x0, y0, x1, y1; // points
    float px[DRAG_PTS], py[DRAG_PTS];   // a drag's points (x0, y0 the first, x1, y1 the last)
    int np;
    double at, until;     // start, end (frames if byFrame)
    int byFrame;
    int state;            // 0 waiting, 1 down, 2 done
    int ds;               // stylus: (DS pixels, bwport_touch_force)
} TouchPress;

extern volatile unsigned int bwport_touch_force;   // libntr-touchforce.patch

static TouchPress sTouches[KEYS_MAX];
static int sTouchCount;

static const char *const sKeyNames[] = {"a", "b", "select", "start", "right", "left", "up", "down", "r", "l", "x", "y", "tab", "space"};

static double Now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + (double)t.tv_nsec / 1e9;
}

// tap:/hold:/drag: (positions with commas)
static void ParseTouch(const char *tok) {
    TouchPress *t = &sTouches[sTouchCount];
    const char *colon = strchr(tok, ':'), *at = strchr(tok, '@');
    float v[4] = {0, 0, 0, 0};
    int n, drag = strncmp(tok, "drag:", 5) == 0, tap = strncmp(tok, "tap:", 4) == 0, ds = strncmp(tok, "stylus:", 7) == 0;

    if (colon == NULL || at == NULL) {
        fprintf(stderr, "bwport: BWPORT_KEYS: %s is not tap:X,Y@WHEN / hold:X,Y@FROM-TO / drag:X0,Y0,X1,Y1@FROM-TO\n", tok);
        return;
    }
    n = sscanf(colon + 1, "%f,%f,%f,%f", &v[0], &v[1], &v[2], &v[3]);
    if (ds && n >= 4) {   // stylus:X0,Y0,X1,Y1@FROM-TO: a stylus drag in DS pixels (the Pokeathlon team select)
        drag = 1;
    }
    if (n < (drag ? 4 : 2)) {
        fprintf(stderr, "bwport: BWPORT_KEYS: %s: positions missing\n", tok);
        return;
    }
    t->x0 = v[0];
    t->y0 = v[1];
    t->x1 = drag ? v[2] : v[0];
    t->y1 = drag ? v[3] : v[1];
    t->np = 0;
    if (drag && !ds) {   // (every point up to the @)
        const char *p = colon + 1;
        char *e;
        while (t->np < DRAG_PTS && p < at) {
            const float x = strtof(p, &e);
            if (e == p || *e != ',') break;
            p = e + 1;
            const float y = strtof(p, &e);
            if (e == p) break;
            t->px[t->np] = x;
            t->py[t->np] = y;
            t->np++;
            p = *e == ',' ? e + 1 : e;
        }
        if (t->np >= 2) {
            t->x1 = t->px[t->np - 1];
            t->y1 = t->py[t->np - 1];
        }
    }
    t->byFrame = at[1] == 'f';
    t->at = atof(at + 1 + t->byFrame);
    {
        const char *dash = strchr(at, '-');
        t->until = dash != NULL ? atof(dash + 1 + (dash[1] == 'f')) : t->at + (tap ? 4 : ds ? 6 : 0);
    }
    t->state = 0;
    t->ds = ds;
    sTouchCount++;
}

static void ParseKeys(const char *script) {
    char *buf = strdup(script), *tok, *save;
    size_t k;
    int touch = 0;

    // commas separate keys, except inside a touch token (its positions)
    for (k = 0; buf[k] != 0; k++) {
        if (buf[k] == ' ') {
            touch = 0;
        } else if (k == 0 || buf[k - 1] == ' ') {
            touch = strncmp(buf + k, "tap:", 4) == 0 || strncmp(buf + k, "hold:", 5) == 0 || strncmp(buf + k, "drag:", 5) == 0 ||
                    strncmp(buf + k, "stylus:", 7) == 0;
        }
        if (buf[k] == ',' && !touch) {
            buf[k] = ' ';
        }
    }

    for (tok = strtok_r(buf, " ", &save); tok != NULL && sKeyCount < KEYS_MAX; tok = strtok_r(NULL, " ", &save)) {
        char *at = strchr(tok, '@'), *star = strchr(tok, '*');
        size_t len;
        u32 i;
        KeyPress *k = &sKeys[sKeyCount];

        if (strncmp(tok, "tap:", 4) == 0 || strncmp(tok, "hold:", 5) == 0 || strncmp(tok, "drag:", 5) == 0 ||
            strncmp(tok, "stylus:", 7) == 0) {
            ParseTouch(tok);
            continue;
        }

        if (at == NULL) {
            fprintf(stderr, "bwport: BWPORT_KEYS: %s is not KEY[*HOLD]@SECONDS\n", tok);
            continue;
        }
        if (star != NULL && star > at) {
            star = NULL;
        }
        len = (size_t)((star != NULL ? star : at) - tok);
        k->mask = 0;
        for (i = 0; i < NELEMS(sKeyNames); i++) {
            if (strlen(sKeyNames[i]) == len && strncmp(tok, sKeyNames[i], len) == 0) {
                k->mask = (u16)(1 << i);
            }
        }
        if (k->mask == 0) {
            fprintf(stderr, "bwport: BWPORT_KEYS: no DS key %.*s\n", (int)len, tok);
            continue;
        }
        k->xy = k->mask >= (1 << 10) && k->mask < (1 << 12);
        k->hold = star != NULL ? atof(star + 1 + (star[1] == 'f')) : 0.1;
        k->byFrame = at[1] == 'f';
        k->holdFrames = (k->byFrame && star == NULL) || (star != NULL && star[1] == 'f');
        if (k->byFrame && star == NULL) {
            k->hold = 4;
        }
        k->at = atof(at + 1 + k->byFrame);
        k->boot = strchr(at, '#') != NULL ? atoi(strchr(at, '#') + 1) : -1;
        sKeyCount++;
    }
    free(buf);
}

// A key down (or up): its bit in KEYINPUT or the X/Y word cleared (set), as libntr's keyboard does
static void SetKey(const KeyPress *k, int down) {
    if (k->mask >= (1 << 12)) { // a host key: tab, space
        SDL_Event e;
        memset(&e, 0, sizeof e);
        e.type = down ? SDL_KEYDOWN : SDL_KEYUP;
        e.key.state = down ? SDL_PRESSED : SDL_RELEASED;
        e.key.keysym.sym = k->mask == (1 << 12) ? SDLK_TAB : SDLK_SPACE;
        SDL_PushEvent(&e);
    } else if (k->xy) {
        vu16 *xy = (vu16 *)HW_BUTTON_XY_BUF;
        *xy = (u16)(down ? *xy & ~k->mask : *xy | k->mask);
    } else {
        // (lfx1) an atomic and/or: the main thread's PadSrcSet (libntr) changes other bits of the same register
        if (down) __atomic_fetch_and(&s_reg_PAD_KEYINPUT, (u16)~k->mask, __ATOMIC_SEQ_CST);
        else __atomic_fetch_or(&s_reg_PAD_KEYINPUT, (u16)k->mask, __ATOMIC_SEQ_CST);
    }
}

// when each script finger was let go (SDL's performance counter in ns, sim_touch.cpp's clock): its release log reads it as the
// moment the finger left the glass
static unsigned long long sUpNs[KEYS_MAX];

static unsigned long long CounterNs(void) {
    Uint64 c = SDL_GetPerformanceCounter(), f = SDL_GetPerformanceFrequency();
    return (c / f) * 1000000000ull + (c % f) * 1000000000ull / f;
}

unsigned long long bwport_keys_touch_ns(long long finger) {
    return finger >= 100 && finger < 100 + KEYS_MAX ? sUpNs[finger - 100] : 0;
}

typedef struct {
    int n, type;
    float x, y;
} FingerPush;

static void PushFingerNow(int n, int type, float x, float y);

#ifdef __APPLE__
static void PushFingerMain(void *arg) {
    FingerPush *p = arg;
    PushFingerNow(p->n, p->type, p->x, p->y);
    free(p);
}
#endif

// a finger event at (x, y) points, as SDL's UIKit sends them (normalised to the window)
static void PushFinger(int n, int type, float x, float y) {
    if (sTouches[n].ds) {   // stylus: the DS pixel itself, read by libntr's next input tick
        bwport_touch_force = type == SDL_FINGERUP ? 0 : 0x80000000u | (unsigned)y << 8 | (unsigned)x;
        return;
    }
    if (type == SDL_FINGERUP) {
        sUpNs[n] = CounterNs();
    }
#ifdef __APPLE__
    FingerPush *p = malloc(sizeof *p);
    p->n = n;
    p->type = type;
    p->x = x;
    p->y = y;
    dispatch_async_f(dispatch_get_main_queue(), p, PushFingerMain);
#else
    PushFingerNow(n, type, x, y);
#endif
}

static void PushFingerNow(int n, int type, float x, float y) {
    SDL_Window *w = NULL;
    SDL_Event e;
    int ww = 1, wh = 1, id;

    for (id = 1; id < 16 && w == NULL; id++) {
        w = SDL_GetWindowFromID(id);
    }

    if (w != NULL) {
        SDL_GetWindowSize(w, &ww, &wh);
    }
    memset(&e, 0, sizeof e);
    e.type = type;
    e.tfinger.touchId = 1;
    e.tfinger.fingerId = 100 + n;
    e.tfinger.x = x / (float)ww;
    e.tfinger.y = y / (float)wh;
    e.tfinger.pressure = 1.0f;
    SDL_PushEvent(&e);
}

static volatile int sRewind;
static int sBoot;   // the in-process restarts so far (a #B key plays in boot B only)

// The in-process restart (machine.c): the script runs again from the new boot's V-blank 0 (as when the program started
// again: the keys of a test replay after each reset)
void PORT_KeysReset(void) {
    sRewind = 1;
}

// The script's state, one lock for the two that step it: the game's V-blank wait (PORT_KeysFrame) takes the items timed in frames,
// the thread the ones in seconds. A frame item used to wait for the thread's next 1 ms poll too: at Platinum's ~2,000 frames a
// second that landed 1-4 frames late, a different number each run, so the same script played differently (pl7: the info box's
// `down down a` missed in some runs). Pressed at the wait, frame N's key is in the register when the game reads it after V-blank N,
// every run.
static pthread_mutex_t sStepLock = PTHREAD_MUTEX_INITIALIZER;
static double sStart;   // Now() at the start (or the restart): the items in seconds count from it
static u8 sDown[KEYS_MAX];   // a key: 0 waiting, 1 down, 2 done
static double sPf[KEYS_MAX], sPt[KEYS_MAX];   // the frame and the second it went down
static int sDone, sTouchDone;
static volatile int sScript;   // a script is running: PORT_KeysFrame steps it

static void Step(int frameCall) {
    double t, fr;
    int i;

    pthread_mutex_lock(&sStepLock);
    if (sRewind) {
        sRewind = 0;
        sBoot++;
        for (i = 0; i < sKeyCount; i++) {
            if (sDown[i] == 1) {
                SetKey(&sKeys[i], 0);
            }
            sDown[i] = 0;
        }
        for (i = 0; i < sTouchCount; i++) {
            if (sTouches[i].state == 1) {
                PushFinger(i, SDL_FINGERUP, sTouches[i].x1, sTouches[i].y1);
            }
            sTouches[i].state = 0;
        }
        sDone = sTouchDone = 0;
        sStart = Now();
    }
    if (sDone >= sKeyCount && sTouchDone >= sTouchCount) {
        pthread_mutex_unlock(&sStepLock);
        return;
    }
    t = Now() - sStart;
    fr = (double)OS_GetVBlankCount();
    for (i = 0; i < sTouchCount; i++) {
        TouchPress *p = &sTouches[i];
        double n = p->byFrame ? fr : t;
        if (p->byFrame != frameCall) {
            continue;
        }
        if (p->state == 0 && n >= p->at) {
            p->state = 1;
            PushFinger(i, SDL_FINGERDOWN, p->x0, p->y0);
            fprintf(stderr, "bwport: %.1f s, frame %.0f: finger %d down at %.0f,%.0f\n", t, fr, i, p->x0, p->y0);
        } else if (p->state == 1) {
            double f = p->until > p->at ? (n - p->at) / (p->until - p->at) : 1.0;
            if (n >= p->until) {
                PushFinger(i, SDL_FINGERUP, p->x1, p->y1);
                p->state = 2;
                sTouchDone++;
                fprintf(stderr, "bwport: %.1f s, frame %.0f: finger %d up\n", t, fr, i);
            } else if (p->np > 2) {   // (a drag through several points: the leg f falls in)
                const double s = f * (double)(p->np - 1);
                const int k = s >= (double)(p->np - 1) ? p->np - 2 : (int)s;
                const float g = (float)(s - (double)k);
                PushFinger(i, SDL_FINGERMOTION, p->px[k] + (p->px[k + 1] - p->px[k]) * g, p->py[k] + (p->py[k + 1] - p->py[k]) * g);
            } else if (p->x0 != p->x1 || p->y0 != p->y1) {
                PushFinger(i, SDL_FINGERMOTION, p->x0 + (p->x1 - p->x0) * (float)f, p->y0 + (p->y1 - p->y0) * (float)f);
            }
        }
    }
    for (i = 0; i < sKeyCount; i++) {
        double n = sKeys[i].byFrame ? fr : t;
        // a key in seconds held for frames (a*f24@10) goes down on the thread and up at a wait
        int mine = sDown[i] == 1 && sKeys[i].holdFrames ? frameCall : sKeys[i].byFrame == frameCall;
        if (sKeys[i].boot >= 0 && sKeys[i].boot != sBoot) {   // another boot's key: done for this one
            if (sDown[i] == 0) {
                sDown[i] = 2;
                sDone++;
            }
            continue;
        }
        if (!mine) {
            continue;
        }
        if (sDown[i] == 0 && n >= sKeys[i].at) {
            SetKey(&sKeys[i], 1);
            sDown[i] = 1;
            sPf[i] = fr;
            sPt[i] = t;
            fprintf(stderr, "bwport: %.1f s, frame %.0f: %s\n", t, fr, sKeyNames[__builtin_ctz(sKeys[i].mask)]);
        } else if (sDown[i] == 1 && (sKeys[i].holdFrames ? fr - sPf[i] : t - sPt[i]) >= sKeys[i].hold) {
            SetKey(&sKeys[i], 0);
            sDown[i] = 2;
            sDone++;
        }
    }
    pthread_mutex_unlock(&sStepLock);
}

// At each V-blank wait of the game (port/src/main_threads.c: PORT_WaitIrq, PortPlat_WaitIrq), before the frame is drawn
void PORT_KeysFrame(void) {
    if (sScript) {
        Step(1);
    }
}

static void *ScriptThread(void *arg) {
    struct timespec ms = {0, 1000000};

    (void)arg;
    for (;;) {
        Step(0);
        nanosleep(&ms, NULL);
    }
    return NULL;
}

__attribute__((constructor)) static void KeysScriptInit(void) {
    const char *keys = getenv("BWPORT_KEYS");
    pthread_t thread;

    if (keys == NULL) {
        return;
    }
    ParseKeys(keys);
    if (sKeyCount > 0 || sTouchCount > 0) {
        sStart = Now();
        sScript = 1;
        pthread_create(&thread, NULL, ScriptThread, NULL);
        pthread_detach(thread);
    }
}
