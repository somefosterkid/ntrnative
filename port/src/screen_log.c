// The SCREEN line (docs/screen-log.md): where the game is, in the run's log, so a worker does not read screenshots to find a screen.
// One line `SCREEN f=<V-blank> game=<hg|ss|pt|b|w|b2|w2> ovl=<loaded overlays> app=<app> map=<field map> battle=<0|1> menu=<task>`
// whenever one of the fields changes (never per frame: the V-blank wait only compares a small struct; PORT_ScreenFrame, from
// run_frames.c's PORT_ExitFrame). BWPORT_SCREEN=0 turns it off. tools/screen_at.py reads the lines.
//   ovl   the loaded overlays (ovl.c's table, every game)
//   app   Gen 4 (HeartGold, SoulSilver, Platinum): the newest live OverlayManager's main function, an image offset `+0xOFF`
//         (`nm`/addr2line on the exe: tools/screen_at.py --exe) or the symbol's name where the exe exports it, and `/N` its depth
//         (the games' patches call PortScreen_AppNew/Delete from OverlayManager_New and _Delete). Gen 5 has no hook there (its
//         process manager is the matching code's): `-`, the overlays tell the app.
//   map   the field's map id (Gen 4: PortRoute4_Frame, Gen 5: GSYS_UpdateEvents call PortScreen_Map each frame): the last field's
//         while an app or a battle is up; `-` before the first field frame
//   menu  Gen 4 HeartGold/SoulSilver: the field task's main function (`+0xOFF`) and, in a script, `:script id`; `-` else
// The host side only (libntr is not touched).
#include <nitro.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef _WIN32
// (declared here: port_prefix.h's includes come before any _GNU_SOURCE this file could define; dladdr's Dl_info is the same four
// fields on glibc, bionic and macOS; hang_watch.c does the same)
typedef struct { const char *dli_fname; void *dli_fbase; const char *dli_sname; void *dli_saddr; } ScreenDlInfo;
int dladdr(const void *addr, ScreenDlInfo *info);
#endif

extern u32 PortOvl_Gen(void);                              // ovl.c: counts the loads and unloads
extern void PortOvl_LoadedList(char *buf, size_t n);       // ovl.c
extern int PortOvl_BattleLoaded(void);                     // ovl.c
#include "port_game.h"

#define SCREEN_APPS 8
#define SCREEN_LINES 20000   // a run that flaps stops saying it (said once)

typedef struct {
    u32 ovlGen;
    const void *app;
    int depth, map, battle, script;
    const void *task;
} ScreenSig;

static struct {
    const void *man, *fn;
} sApps[SCREEN_APPS];
static int sAppN;
static ScreenSig sNow = {0, NULL, 0, -1, 0, -1, NULL}, sLast;
static int sOn = -1, sLines;
static char sLastOvl[200];   // what the last printed line said (the signature also counts an overlay's reload)
static const void *sLastApp, *sLastTask;
static int sLastDepth = -1, sLastMap = -2, sLastBattle = -1, sLastScript = -2;

void PortScreen_AppNew(const void *man, const void *fn, long ovy) {
    (void)ovy;
    if (sAppN < SCREEN_APPS) {
        sApps[sAppN].man = man;
        sApps[sAppN].fn = fn;
    }
    sAppN++;
}

void PortScreen_AppDelete(const void *man) {
    int i;

    for (i = sAppN > SCREEN_APPS ? SCREEN_APPS : sAppN; i-- > 0;) {   // (an app is deleted when its parent's manager is still up: not always the newest)
        if (sApps[i].man == man) {
            memmove(&sApps[i], &sApps[i + 1], (size_t)(SCREEN_APPS - 1 - i) * sizeof sApps[0]);
            sAppN--;
            return;
        }
    }
    if (sAppN > SCREEN_APPS) {   // one of the beyond-the-table ones: just count it out
        sAppN--;
    }
}

void PortScreen_Map(int map) {
    sNow.map = map;
}

void PortScreen_Task(const void *fn, int script) {
    sNow.task = fn;
    sNow.script = script;
}

static const char *GameName(void) {
    static const struct { const char *code, *name; } t[] = {{"IRB", "b"}, {"IRA", "w"}, {"IRE", "b2"}, {"IRD", "w2"},
                                                            {"CPU", "pt"}, {"IPK", "hg"}, {"IPG", "ss"}, {"ADA", "dp"}, {"APA", "pe"}};
    size_t i;

    for (i = 0; i < sizeof t / sizeof t[0]; i++) {
        if (PORT_Game != NULL && strncmp(PORT_Game->code, t[i].code, 3) == 0) {
            return t[i].name;
        }
    }
    return PORT_Game != NULL ? PORT_Game->code : "?";
}

// a code address: the symbol's name where dladdr has one, else the offset in the image (nm / addr2line on the exe)
static void Addr(char *out, size_t n, const void *p) {
    if (p == NULL) {
        snprintf(out, n, "-");
        return;
    }
#ifdef _WIN32
    extern char __ImageBase;
    snprintf(out, n, "+0x%lx", (long)((const char *)p - &__ImageBase));
#else
    ScreenDlInfo di;

    if (dladdr(p, &di) && di.dli_fbase != NULL) {
        if (di.dli_sname != NULL && di.dli_saddr == p) {
            snprintf(out, n, "%s", di.dli_sname);
        } else {
            snprintf(out, n, "+0x%lx", (long)((const char *)p - (const char *)di.dli_fbase));
        }
    } else {
        snprintf(out, n, "?%p", p);
    }
#endif
}

void PORT_ScreenFrame(void) {
    ScreenSig s;
    char ovl[200], app[96], task[96];

    if (sOn < 0) {
        const char *e = getenv("BWPORT_SCREEN");

        sOn = e != NULL && e[0] == '0' ? 0 : 1;
        memset(&sLast, 0xff, sizeof sLast);
    }
    if (!sOn) {
        return;
    }
    s = sNow;
    s.ovlGen = PortOvl_Gen();
    s.app = sAppN > 0 ? sApps[(sAppN > SCREEN_APPS ? SCREEN_APPS : sAppN) - 1].fn : NULL;
    s.depth = sAppN;
    s.battle = PortOvl_BattleLoaded();
    if (memcmp(&s, &sLast, sizeof s) == 0) {
        return;
    }
    sLast = s;
    if (++sLines > SCREEN_LINES) {
        if (sLines == SCREEN_LINES + 1) {
            fprintf(stderr, "SCREEN: %d lines, no more\n", SCREEN_LINES);
        }
        return;
    }
    PortOvl_LoadedList(ovl, sizeof ovl);
    if (strcmp(ovl, sLastOvl) == 0 && s.app == sLastApp && s.depth == sLastDepth && s.map == sLastMap && s.battle == sLastBattle &&
        s.task == sLastTask && s.script == sLastScript) {   // (the same overlays loaded again: the line would read the same)
        return;
    }
    snprintf(sLastOvl, sizeof sLastOvl, "%s", ovl);
    sLastApp = s.app, sLastDepth = s.depth, sLastMap = s.map, sLastBattle = s.battle, sLastTask = s.task, sLastScript = s.script;
    Addr(app, sizeof app, s.app);
    Addr(task, sizeof task, s.task);
    if (s.script >= 0 && s.task != NULL) {
        size_t l = strlen(task);

        snprintf(task + l, sizeof task - l, ":%d", s.script);
    }
    fprintf(stderr, "SCREEN f=%u game=%s ovl=%s app=%s", (unsigned)OS_GetVBlankCount(), GameName(), ovl[0] ? ovl : "-", app);
    if (s.depth > 0) {
        fprintf(stderr, "/%d", s.depth);
    }
    fprintf(stderr, " map=");
    if (s.map >= 0) {
        fprintf(stderr, "%d", s.map);
    } else {
        fprintf(stderr, "-");
    }
    fprintf(stderr, " battle=%d menu=%s\n", s.battle, task);
}
