#!/usr/bin/env python3
"""controls_config_test.py (2026-12): the controller mapper's and the on-screen buttons' colours' shared code (libntr sim_config.c,
sim_main.cpp, sim_touch.cpp; docs/settings-layout.md "Controls").
  python3 tools/controls_config_test.py            the unit checks: a harness over sim_config.c and ini.c compiled from the tree with
                                                   the macOS build's flags (build/port/macos-release, BWPORT_BUILD overrides): an old
                                                   ini gives iOS's old fixed mapping and outlines only; a taken button swaps, one with
                                                   none clears; the sticks and triggers; the ini round trip; the keys' defaults keep
                                                   the colours; malformed colour values change nothing; names; Wide edges
                                                   (WideEdges=: the round trip, an old ini and other values give mirror, the
                                                   latter logged, any case; BWPORT_WIDE_FILL over the file, not when empty); a
                                                   setting a BWPORT_ variable set (Wide edges, Widescreen both ways, Renderer) is
                                                   saved as the file has it, a change made in the run as changed
  python3 tools/controls_config_test.py --mutants  each of a few broken sim_config.c copies must fail the unit checks
  python3 tools/controls_config_test.py --game DIR the game (BWPORT_EXE, default build/port/macos-release/bwport; under the heavy lock):
                                                   a virtual game controller (BWPORT_PAD_GC=1, BWPORT_VPAD) with a swapped A/B and L on
                                                   L2 in the ini presses what the ini says; BWPORT_PAD_MAP=0 (the off switch) must not;
                                                   the raw joystick path (no BWPORT_PAD_GC: Android's, the desktop's) with an old ini
                                                   presses what it did (a swapped ini must not); the capture (SIM_PadCapture) lets go
                                                   of a button released while it listens and keeps its press from the game, on both
                                                   paths (BWPORT_PADCAP_CLEAR=0, the broken variant, must fail);
                                                   the phone-mode window (BWPORT_TOUCH) draws the ini's outline and fill colours, no fill
                                                   when TouchFillOn is off, and a misspelt key must fail; with the fill off the ink
                                                   over the picture has its shadow (BWPORT_TOUCH_INKSHADOW=0 must not)
Exit 0 = all pass."""
import os, re, shutil, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BLD = os.environ.get('BWPORT_BUILD', os.path.join(ROOT, 'build/port/macos-release'))
SIMSRC = os.path.join(ROOT, 'port/subprojects/libntr/libraries/sim/src/config')

HARNESS = r'''
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <SDL2/SDL.h>
#include <simulator/config/sim_config_pad.h>
static int fails;
#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FAIL: " __VA_ARGS__); printf("\n"); } } while (0)
static void put(const char *t) { FILE *f = fopen("sim_config.ini", "w"); fputs(t, f); fclose(f); }
static int has(const char *k) {
    static char buf[65536];
    FILE *f = fopen("sim_config.ini", "r");
    size_t n = f ? fread(buf, 1, sizeof buf - 1, f) : 0;
    if (f) fclose(f);
    buf[n] = 0;
    return strstr(buf, k) != NULL;
}
int main(int argc, char **argv) {
    static SIM_config_type c, d;
    char b[48];
    int i, o;
    if (argc < 2 || chdir(argv[1]) != 0) return 2;
    /* an old file (no joystick keys, no colours): the mapping iOS had (sim_main.cpp's old sPadGCMap), outlines only */
    put("[General]\nMasterVolume=0\n");
    SIM_Config_LoadDefaults(&c);
    SIM_Config_LoadConfigFile(&c);
    static const int oldMap[SDL_CONTROLLER_BUTTON_MAX] = {
        [SDL_CONTROLLER_BUTTON_A] = 0, [SDL_CONTROLLER_BUTTON_B] = 1, [SDL_CONTROLLER_BUTTON_X] = 2, [SDL_CONTROLLER_BUTTON_Y] = 3,
        [SDL_CONTROLLER_BUTTON_BACK] = 7, [SDL_CONTROLLER_BUTTON_GUIDE] = -1, [SDL_CONTROLLER_BUTTON_START] = 6,
        [SDL_CONTROLLER_BUTTON_LEFTSTICK] = -1, [SDL_CONTROLLER_BUTTON_RIGHTSTICK] = -1, [SDL_CONTROLLER_BUTTON_LEFTSHOULDER] = 4,
        [SDL_CONTROLLER_BUTTON_RIGHTSHOULDER] = 5, [SDL_CONTROLLER_BUTTON_DPAD_UP] = 8, [SDL_CONTROLLER_BUTTON_DPAD_DOWN] = 9,
        [SDL_CONTROLLER_BUTTON_DPAD_LEFT] = 10, [SDL_CONTROLLER_BUTTON_DPAD_RIGHT] = 11};
    for (i = 0; i < SDL_CONTROLLER_BUTTON_MAX; i++) {
        int want = i < 15 ? oldMap[i] : -1;
        if (i > SDL_CONTROLLER_BUTTON_DPAD_RIGHT) want = -1;
        o = SIM_Config_PadBit(&c, SIM_Config_PadGCButton(i));
        CHECK(o == want, "old ini: controller button %d presses %d, want %d", i, o, want);
    }
    CHECK(SIM_Config_PadBit(&c, SIM_CONFIG_JOY_HAT_MASK | SDL_HAT_UP) == 8, "old ini: a hat's up is not Up");
    CHECK(SIM_Config_TouchColor(0) == 0xD7DCEEAAu && SIM_Config_TouchColor(1) == 0x1E202E82u && SIM_Config_TouchColor(2) == 0,
          "old ini: colours %08X %08X fill %u, want D7DCEEAA 1E202E82 off", SIM_Config_TouchColor(0), SIM_Config_TouchColor(1), SIM_Config_TouchColor(2));
    /* a button another input has swaps; an input with none takes it and the other is left with none */
    o = SIM_Config_PadBind(&c, 0, 1);
    CHECK(o == 1 && SIM_Config_PadGet(&c, 0) == 1 && SIM_Config_PadGet(&c, 1) == 0, "A on B's button: other %d, A %d B %d", o,
          SIM_Config_PadGet(&c, 0), SIM_Config_PadGet(&c, 1));
    CHECK(SIM_Config_PadBit(&c, 1) == 0 && SIM_Config_PadBit(&c, 0) == 1, "after the swap the controller's B is not A or its A not B");
    SIM_Config_PadBind(&c, 2, SIM_CONFIG_JOY_INVALID_KEY);
    o = SIM_Config_PadBind(&c, 2, 3);
    CHECK(o == 3 && SIM_Config_PadGet(&c, 2) == 3 && SIM_Config_PadGet(&c, 3) == SIM_CONFIG_JOY_INVALID_KEY, "X (none) on Y's: other %d, Y %d", o,
          SIM_Config_PadGet(&c, 3));
    CHECK(SIM_Config_PadBit(&c, SIM_CONFIG_JOY_INVALID_KEY) == -1, "no button presses an input with none");
    /* sticks and triggers past the dead zone */
    CHECK(SIM_Config_PadAxis(4, 20000, 8191) == (4 | SIM_CONFIG_JOY_AXIS_PLUS_MASK), "the left trigger pressed");
    CHECK(SIM_Config_PadAxis(1, -20000, 8191) == (1 | SIM_CONFIG_JOY_AXIS_MINUS_MASK), "the left stick up");
    CHECK(SIM_Config_PadAxis(0, 100, 8191) == SIM_CONFIG_JOY_INVALID_KEY, "a stick at rest");
    SIM_Config_PadBind(&c, 4, 4 | SIM_CONFIG_JOY_AXIS_PLUS_MASK);
    CHECK(SIM_Config_PadBit(&c, SIM_Config_PadAxis(4, 30000, 8191)) == 4, "L2 does not press L");
    /* the round trip */
    SIM_Config_SetTouchColor(0, 0x11223344u);
    SIM_Config_SetTouchColor(1, 0x55667788u);
    SIM_Config_SetTouchColor(2, 1);
    SIM_Config_SetCornerHide(1);   /* (2026-12: the corner's touch screen hidden by its button) */
    SIM_Config_SaveConfigFile(&c);
    CHECK(has("TouchOutline=11223344") && has("TouchFill=55667788") && has("TouchFillOn=on"), "the colours not written");
    CHECK(has("CornerHideBottom=on\n"), "the corner's hidden touch screen not written");
    CHECK(has("AJoyKey=1\n") && has("BJoyKey=0\n") && has("LJoyKey=131076\n") && has("YJoyKey=-1\n"), "the mapping not written");
    SIM_Config_LoadDefaults(&d);
    SIM_Config_LoadConfigFile(&d);
    for (i = 0; i < 12; i++) CHECK(SIM_Config_PadGet(&d, i) == SIM_Config_PadGet(&c, i), "slot %d read back %d, saved %d", i, SIM_Config_PadGet(&d, i), SIM_Config_PadGet(&c, i));
    CHECK(SIM_Config_TouchColor(0) == 0x11223344u && SIM_Config_TouchColor(1) == 0x55667788u && SIM_Config_TouchColor(2) == 1,
          "colours read back %08X %08X %u", SIM_Config_TouchColor(0), SIM_Config_TouchColor(1), SIM_Config_TouchColor(2));
    CHECK(SIM_Config_CornerHide() == 1, "the corner's hidden touch screen not read back");
    /* the desktop's "Reset the keys and the gamepad" (sim_gui.cpp) takes padSettings from a scratch SIM_Config_LoadDefaults: the colours stay */
    SIM_Config_LoadDefaults(&d);
    CHECK(SIM_Config_TouchColor(0) == 0x11223344u && SIM_Config_TouchColor(1) == 0x55667788u && SIM_Config_TouchColor(2) == 1,
          "the keys' defaults reset the colours: %08X %08X %u", SIM_Config_TouchColor(0), SIM_Config_TouchColor(1), SIM_Config_TouchColor(2));
    /* the colours' own reset; the defaults write no colour keys */
    SIM_Config_TouchColorReset();
    SIM_Config_SetCornerHide(0);
    SIM_Config_SaveConfigFile(&d);
    CHECK(!has("TouchOutline") && !has("TouchFill"), "the default colours written");
    CHECK(!has("CornerHideBottom"), "the corner's shown touch screen written");
    put("[General]\nCornerHideBottom=YES\n");
    SIM_Config_LoadDefaults(&d);
    SIM_Config_LoadConfigFile(&d);
    CHECK(SIM_Config_CornerHide() == 1, "CornerHideBottom=YES not read as on");
    put("[General]\nFrameRate=60\n");
    SIM_Config_LoadConfigFile(&d);
    CHECK(SIM_Config_CornerHide() == 0, "a file without CornerHideBottom kept the last one's");
    put("[General]\nCornerHideBottom=maybe\n");
    SIM_Config_LoadConfigFile(&d);
    CHECK(SIM_Config_CornerHide() == 0, "CornerHideBottom=maybe not read as off");
    /* a value that is not 8 or 6 hex digits changes nothing; TouchFillOn in any case, anything else is off */
    static const struct { const char *ini; unsigned o, f, on; } bad[] = {
        {"TouchOutline=zz\nTouchFill=123\nTouchFillOn=on\n", 0xD7DCEEAAu, 0x1E202E82u, 1},
        {"TouchOutline=0x123456\nTouchFill=-1234567\nTouchFillOn=On\n", 0xD7DCEEAAu, 0x1E202E82u, 1},
        {"TouchOutline=11223344zz\nTouchFill=aabbcc\nTouchFillOn=TRUE\n", 0xD7DCEEAAu, 0xAABBCCFFu, 1},
        {"TouchOutline=112233445\nTouchFill=#A1B2C3D4\nTouchFillOn=maybe\n", 0xD7DCEEAAu, 0xA1B2C3D4u, 0},
        {"TouchOutline= \nTouchFill=12 34 56\nTouchFillOn=OFF\n", 0xD7DCEEAAu, 0x1E202E82u, 0},
    };
    for (i = 0; i < (int)(sizeof bad / sizeof bad[0]); i++) {
        char t[256];
        snprintf(t, sizeof t, "[General]\n%s", bad[i].ini);
        put(t);
        SIM_Config_LoadDefaults(&d);
        SIM_Config_LoadConfigFile(&d);
        CHECK(SIM_Config_TouchColor(0) == bad[i].o && SIM_Config_TouchColor(1) == bad[i].f && SIM_Config_TouchColor(2) == bad[i].on,
              "values %d: %08X %08X %u, want %08X %08X %u", i, SIM_Config_TouchColor(0), SIM_Config_TouchColor(1), SIM_Config_TouchColor(2),
              bad[i].o, bad[i].f, bad[i].on);
    }
    /* Wide edges (WideEdges=, docs/widescreen.md): written and read back */
    SIM_Config_SetWideFill(2);
    SIM_Config_SaveConfigFile(&d);
    CHECK(has("WideEdges=black\n"), "Wide edges black not written");
    SIM_Config_SetWideFill(1);
    SIM_Config_LoadDefaults(&d);
    SIM_Config_LoadConfigFile(&d);
    CHECK(SIM_Config_WideFill() == 2, "Wide edges read back %d, saved 2 (black)", SIM_Config_WideFill());
    SIM_Config_SetWideFill(0);
    SIM_Config_SaveConfigFile(&d);
    CHECK(has("WideEdges=off\n"), "Wide edges off not written");
    SIM_Config_SetWideFill(1);
    SIM_Config_SaveConfigFile(&d);
    CHECK(has("WideEdges=mirror\n"), "Wide edges mirror not written");
    SIM_Config_SetWideFill(7);
    CHECK(SIM_Config_WideFill() == 1, "Wide edges set to 7: %d, want 1 (mirror)", SIM_Config_WideFill());
    /* an old file (none) and another value give mirror, the latter logged; the names in any case (each read over another value) */
    static const struct { const char *ini; int want, logged; } we[] = {
        {"MasterVolume=0\n", 1, 0}, {"WideEdges=Black\n", 2, 0}, {"WideEdges=OFF\n", 0, 0}, {"WideEdges=mirror\n", 1, 0},
        {"WideEdges=sideways\n", 1, 1}, {"WideEdges=\n", 1, 1}, {"WideEdges=0\n", 1, 1}, {"WideEdges=blackk\n", 1, 1},
    };
    int err = dup(2); /* (stderr to err.txt for each load, then back) */
    for (i = 0; i < (int)(sizeof we / sizeof we[0]); i++) {
        char t[256], e[512] = "";
        snprintf(t, sizeof t, "[General]\n%s", we[i].ini);
        put(t);
        SIM_Config_SetWideFill(we[i].want == 2 ? 0 : 2);
        fflush(stderr);
        int fd = open("err.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        dup2(fd, 2);
        close(fd);
        SIM_Config_LoadDefaults(&d);
        SIM_Config_LoadConfigFile(&d);
        fflush(stderr);
        FILE *f = fopen("err.txt", "r");
        size_t n = f ? fread(e, 1, sizeof e - 1, f) : 0;
        if (f) fclose(f);
        e[n] = 0;
        CHECK(SIM_Config_WideFill() == we[i].want, "Wide edges %d: %d, want %d", i, SIM_Config_WideFill(), we[i].want);
        CHECK((strstr(e, "WideEdges=") != NULL) == we[i].logged, "Wide edges %d: logged %d, want %d (%s)", i, strstr(e, "WideEdges=") != NULL,
              we[i].logged, e);
    }
    fflush(stderr);
    dup2(err, 2);
    close(err);
    /* BWPORT_WIDE_FILL wins over the file (the tests) */
    put("[General]\nWideEdges=black\n");
    setenv("BWPORT_WIDE_FILL", "off", 1);
    SIM_Config_LoadDefaults(&d);
    SIM_Config_LoadConfigFile(&d);
    CHECK(SIM_Config_WideFill() == 0, "BWPORT_WIDE_FILL=off over WideEdges=black: %d", SIM_Config_WideFill());
    put("[General]\nWideEdges=off\n");
    setenv("BWPORT_WIDE_FILL", "black", 1);
    SIM_Config_LoadConfigFile(&d);
    CHECK(SIM_Config_WideFill() == 2, "BWPORT_WIDE_FILL=black over WideEdges=off: %d", SIM_Config_WideFill());
    setenv("BWPORT_WIDE_FILL", "", 1); /* (set but empty: the file's) */
    SIM_Config_LoadConfigFile(&d);
    CHECK(SIM_Config_WideFill() == 0, "BWPORT_WIDE_FILL= (empty) over WideEdges=off: %d", SIM_Config_WideFill());
    unsetenv("BWPORT_WIDE_FILL");
    /* a setting a variable sets for the run is saved as the file has it; a change in the run is saved (sim_config.c EnvKept) */
    put("[General]\nWideEdges=black\nRenderer=gpu\nWidescreen=1.778\nWidescreenPortrait=off\n");
    setenv("BWPORT_WIDE_FILL", "off", 1);
    setenv("BWPORT_WIDESCREEN", "21:9", 1);
    setenv("BWPORT_RENDERER", "vcore", 1);
    SIM_Config_LoadDefaults(&d);
    SIM_Config_LoadConfigFile(&d);
    unsetenv("BWPORT_WIDE_FILL");
    unsetenv("BWPORT_WIDESCREEN");
    unsetenv("BWPORT_RENDERER");
    CHECK(SIM_Config_WideFill() == 0 && d.renderer == SIM_CONFIG_RENDERER_VCORE && d.widescreen == 2333 && SIM_Config_WidePortrait() == 2333,
          "the variables not applied: %d %d %d %d", SIM_Config_WideFill(), d.renderer, d.widescreen, SIM_Config_WidePortrait());
    SIM_Config_SaveConfigFile(&d);
    CHECK(has("WideEdges=black\n") && has("Renderer=gpu\n") && has("Widescreen=1.778\n") && has("WidescreenPortrait=off\n"),
          "a variable's value saved (want the file's: WideEdges=black, Renderer=gpu, Widescreen=1.778, WidescreenPortrait=off)");
    CHECK(SIM_Config_WideFill() == 0 && d.renderer == SIM_CONFIG_RENDERER_VCORE && d.widescreen == 2333, "the save changed the run's settings");
    SIM_Config_SetWideFill(1); /* picks in the run */
    d.widescreen = 1600;
    SIM_Config_SaveConfigFile(&d);
    CHECK(has("WideEdges=mirror\n") && has("Widescreen=1.600\n") && has("Renderer=gpu\n") && has("WidescreenPortrait=off\n"),
          "a change in the run not saved (or another setting's variable saved)");
    SIM_Config_SetWideFill(0); /* the variable's value, picked after another */
    SIM_Config_SaveConfigFile(&d);
    CHECK(has("WideEdges=off\n"), "Wide edges Off picked in the run (the variable's value) not saved");
    /* names */
    CHECK(!strcmp(SIM_Config_PadName(9, 1, b, sizeof b), "L1"), "name %s", b);
    CHECK(!strcmp(SIM_Config_PadName(SIM_CONFIG_JOY_HAT_MASK | SDL_HAT_UP, 1, b, sizeof b), "D-pad up"), "name %s", b);
    CHECK(!strcmp(SIM_Config_PadName(5 | SIM_CONFIG_JOY_AXIS_PLUS_MASK, 1, b, sizeof b), "R2"), "name %s", b);
    CHECK(!strcmp(SIM_Config_PadName(9, 0, b, sizeof b), "Button 9"), "name %s", b);
    CHECK(!strcmp(SIM_Config_PadName(SIM_CONFIG_JOY_INVALID_KEY, 1, b, sizeof b), "None"), "name %s", b);
    printf("%s: %d failures\n", fails ? "FAIL" : "ok", fails);
    return fails != 0;
}
'''
STUBS = r'''
#include <strings.h>
int SDL_strcasecmp(const char *a, const char *b) { return strcasecmp(a, b); }
unsigned char s_HW_MAIN_MEM_SYSTEM[1 << 16];
void MI_CpuCopy8(const void *a, void *b, unsigned c) { (void)a; (void)b; (void)c; }
void *SIM_GetConfigPtr(void) { return 0; }
int SIM_SpeedForFile(int speed) { return speed; }
'''
# (what to break, the text, its broken form): each must fail the unit checks
MUTANTS = [
    ('the D-pad not read as the hat', 'case SDL_CONTROLLER_BUTTON_DPAD_UP: return SIM_CONFIG_JOY_HAT_MASK | SDL_HAT_UP;', ''),
    ('no swap', '*PadSlot(c, i) = other < 0 && old != code ? old : SIM_CONFIG_JOY_INVALID_KEY;', ''),
    ('the fill on by default', 'sTouchColor[2] = 0;\n}', 'sTouchColor[2] = 1;\n}'),
    ('the outline not written', 'fprintf(configFile, "TouchOutline=%08X\\n"', 'fprintf(configFile, "TouchOutlin=%08X\\n"'),
    ('a colour not read', 'if(h[n] == 0 && n == 8) sTouchColor[which] = x;', 'if(h[n] == 0 && n == 8) (void)x;'),
    ('the keys reset the colours', 'SIM_Config_PadDefaults(aConfig);\n', 'SIM_Config_PadDefaults(aConfig);\n    SIM_Config_TouchColorReset();\n'),
    ('a colour read past junk', 'if(h[n] == 0 && n == 8)', 'if(n == 8)'),
    ('RRGGBB not read', 'sTouchColor[which] = x << 8 | 0xFFu;', '(void)x;'),
    ('TouchFillOn case-sensitive', '!SDL_strcasecmp(v, "on")', '!strcmp(v, "on")'),
    ('the joystick keys not read', 'config->padSettings.aJoyKey = atoi(value);', ''),
    ('Wide edges not reset at load', 'sWideFill = 1;   /* (a file without WideEdges: mirror) */', ''),
    ('Wide edges not written', 'fprintf(configFile, "WideEdges=%s\\n"', 'fprintf(configFile, "WideEdge=%s\\n"'),
    ('Wide edges case-sensitive', '!SDL_strcasecmp(value, "black")', '!strcmp(value, "black")'),
    ('Wide edges junk not mirror', '!SDL_strcasecmp(value, "black") ? 2 : 1;', '!SDL_strcasecmp(value, "black") ? 2 : 0;'),
    ('Wide edges junk not logged', 'if(sWideFill == 1 && SDL_strcasecmp(value, "mirror"))', 'if(0)'),
    ('BWPORT_WIDE_FILL not over', 'if(e != NULL && *e) sWideFill =', 'if(0) sWideFill ='),
    ('an empty BWPORT_WIDE_FILL over', 'if(e != NULL && *e) sWideFill =', 'if(e != NULL) sWideFill ='),
    ('a variable\'s value saved', 'else (cur) = (file); } while(0)', 'else (void)0; } while(0)'),
    ('a change in the run not saved', 'if((cur) != (env)) (env) = (file); else (cur) = (file);', '(cur) = (file);'),
    ('a variable\'s value kept after a change', 'if((cur) != (env)) (env) = (file); else', 'if((cur) != (env)) ; else'),
    ('Widescreen\'s variable saved', 'K(interpolation); K(frameSkip); K(widescreen);', 'K(interpolation); K(frameSkip);'),
    ('WidescreenPortrait\'s variable saved', 'ENV_KEEP(*widePortrait, sFileWidePortrait, sEnvWidePortrait);', ''),
    ('Wide edges\' variable saved', 'ENV_KEEP(*wideFill, sFileWideFill, sEnvWideFill);', ''),
    ('the variables\' values not noted', 'sEnvCfg = *aConfig, sEnvWidePortrait = sWidePortrait, sEnvWideFill = sWideFill;', ''),
    ('Wide edges set unclamped', 'sWideFill = v == 0 || v == 2 ? v : 1;', 'sWideFill = v;'),
    ('CornerHideBottom not written', 'if(sCornerHide) fprintf(configFile, "CornerHideBottom=on\\n");', ''),
    ('CornerHideBottom not reset', '    sCornerHide = 0;\n', ''),
    ('CornerHideBottom case-sensitive', '!SDL_strcasecmp(value, "yes")', '!strcmp(value, "yes")'),
]


def compile_args():
    ninja = open(os.path.join(BLD, 'build.ninja')).read()
    m = re.search(r'src_config_sim_config\.c\.o: .*?\n(?: .*\n)*? ARGS = (.*)\n', ninja)
    return m.group(1).split()


def build(tmp, src_dir):
    args = compile_args()
    open(tmp + '/h.c', 'w').write(HARNESS)
    open(tmp + '/stubs.c', 'w').write(STUBS)
    objs = []
    for name, d in (('h', tmp), ('sim_config', src_dir), ('ini', SIMSRC)):
        o = '%s/%s.o' % (tmp, name)
        r = subprocess.run(['clang'] + args + ['-w', '-c', '%s/%s.c' % (d, name), '-o', o], cwd=BLD, capture_output=True, text=True)
        if r.returncode != 0:
            raise SystemExit('compile %s: %s' % (name, r.stderr[-1500:]))
        objs.append(o)
    subprocess.check_call(['clang', '-w', '-c', tmp + '/stubs.c', '-o', tmp + '/stubs.o'])
    subprocess.check_call(['clang', '-o', tmp + '/h', tmp + '/stubs.o'] + objs)
    return tmp + '/h'


def unit(src_dir=SIMSRC, quiet=False):
    tmp = tempfile.mkdtemp(prefix='ctlcfg')
    try:
        h = build(tmp, src_dir)
        d = tempfile.mkdtemp(dir=tmp)
        e = {k: v for k, v in os.environ.items() if not k.startswith('BWPORT_')}
        r = subprocess.run([h, d], capture_output=True, text=True, env=e)
        if not quiet:
            print(r.stdout.strip())
        return r.returncode == 0, r.stdout.strip().splitlines()[-1:] or ['(no output)']
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def mutants():
    src = open(SIMSRC + '/sim_config.c').read()
    bad = 0
    for what, a, b in MUTANTS:
        if src.count(a) != 1:
            print('mutant %s: its text is not in sim_config.c once' % what)
            bad += 1
            continue
        tmp = tempfile.mkdtemp(prefix='ctlmut')
        open(tmp + '/sim_config.c', 'w').write(src.replace(a, b))
        ok, last = unit(tmp, quiet=True)
        shutil.rmtree(tmp, ignore_errors=True)
        print('mutant %-28s %s (%s)' % (what + ':', 'passed: NOT CAUGHT' if ok else 'failed, as it must', last[0]))
        bad += ok
    return bad == 0


def run_game(out, name, ini, env, frames=420, shots=''):
    rd = os.path.join(out, name)
    shutil.rmtree(rd, ignore_errors=True)
    base = subprocess.run([ROOT + '/tools/mac_runbase.sh'], capture_output=True, text=True, cwd=ROOT).stdout.strip()
    subprocess.run(['cp', '-cR', base, rd], check=True)
    open(rd + '/sim_config.ini', 'w').write('[General]\nMasterVolume=0\nFrameRate=60\n' + ini)
    e = dict(os.environ, BWPORT_FRAMESKIP='0', BWPORT_FFMAX='0', BWPORT_EXE=os.environ.get('BWPORT_EXE', BLD + '/bwport'))
    e.update(env)
    subprocess.run([ROOT + '/tools/mac_run.sh', '--pin', '--save', 'town', rd, '120', '', shots], env=e, cwd=ROOT, capture_output=True, text=True)
    return rd


PADBITS = {'A': 0, 'B': 1, 'Select': 2, 'Start': 3, 'Right': 4, 'Left': 5, 'Up': 6, 'Down': 7, 'R': 8, 'L': 9}   # the pad register's (0 = held)


def pad_check(log, want=None):
    """the vpad lines: frame -> the pad register; want {frame: [held]} (default A at f262, B at f292, L at f322, none at f352)"""
    pad = {int(m.group(1)): int(m.group(2), 16) for m in re.finditer(r'vpad frame (\d+) pad \d+ pad ([0-9a-f]+)', log)}
    want = want or {262: ['A'], 292: ['B'], 322: ['L'], 352: []}
    got = {f: sorted(n for n, b in PADBITS.items() if not (pad[f] >> b) & 1) if f in pad else None for f in want}
    ok = all(got[f] == sorted(w) for f, w in want.items())
    return ok, ', '.join('f%d %s' % (f, got[f]) for f in sorted(want)) + ' (want ' + ' '.join(str(want[f]) for f in sorted(want)) + ')'


# the capture (SIM_PadCapture, the phones' mapper): B held, then let go while listening, must not stay held; A pressed while
# listening is the capture's (code 0) and not the game's; A pressed after it is the game's again; no "anomaly:" (stale check) line
CAPTURE_VPAD = ' '.join(['f240:attach', 'f241:axisoff4', 'f241:axisoff5', 'f250:down1', 'f262:pad',
                         'f270:capture1', 'f270:up1', 'f270:capture0', 'f270:capture-1', 'f272:pad',
                         'f280:capture1', 'f280:down0', 'f280:capture0', 'f280:capture-1', 'f282:pad', 'f290:up0', 'f292:pad',
                         'f300:down0', 'f312:pad', 'f320:up0', 'f332:pad', 'f360:detach'])
CAPTURE_WANT = {262: ['B'], 272: [], 282: [], 292: [], 312: ['A'], 332: []}


def capture_check(log):
    ok, why = pad_check(log, CAPTURE_WANT)
    took = 'vpad capture 0: 0' in log
    anomalies = len(re.findall(r'anomaly', log))
    return ok and took and anomalies == 0, why + '; the capture took A: %s; anomaly lines %d' % (took, anomalies)


def read_png(path):
    """8-bit RGB or RGBA, not interlaced (the game's shots): rows of (r, g, b) tuples"""
    import struct, zlib
    data = open(path, 'rb').read()
    pos, idat, w = 8, b'', 0
    while pos < len(data):
        n, kind = struct.unpack('>I4s', data[pos:pos + 8])
        body = data[pos + 8:pos + 8 + n]
        if kind == b'IHDR':
            w, h, depth, ctype = struct.unpack('>IIBB', body[:10])
        elif kind == b'IDAT':
            idat += body
        pos += 12 + n
    bpp = 4 if ctype == 6 else 3
    raw, stride, prev, rows = zlib.decompress(idat), w * bpp, bytearray(w * bpp), []
    for y in range(h):
        f, line = raw[y * (stride + 1)], bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for i in range(stride):
            a = line[i - bpp] if i >= bpp else 0
            b, c = prev[i], prev[i - bpp] if i >= bpp else 0
            if f == 1: line[i] = (line[i] + a) & 255
            elif f == 2: line[i] = (line[i] + b) & 255
            elif f == 3: line[i] = (line[i] + (a + b) // 2) & 255
            elif f == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        rows.append(bytes(line))
        prev = line
    return w, h, bpp, b''.join(rows)


def pixels(png):
    import numpy as np
    w, h, bpp, px = read_png(png)
    a = np.frombuffer(px, np.uint8).reshape(h, w, bpp)[:, :, :3].astype(int)
    mag = int(((a[:, :, 0] == 255) & (a[:, :, 1] == 0) & (a[:, :, 2] == 255)).sum())
    cyan = int(((a[:, :, 0] == 0) & (a[:, :, 1] == 255) & (a[:, :, 2] == 255)).sum())
    return mag, cyan


def png_rgb(png):
    import numpy as np
    w, h, bpp, px = read_png(png)
    return np.frombuffer(px, np.uint8).reshape(h, w, bpp)[:, :, :3].astype(int)


def game(out):
    os.makedirs(out, exist_ok=True)
    vpad = ' '.join(['f240:attach', 'f241:axisoff4', 'f241:axisoff5', 'f250:down1', 'f262:pad', 'f270:up1', 'f280:down0', 'f292:pad',
                     'f300:up0', 'f310:axis4', 'f322:pad', 'f330:axisoff4', 'f352:pad', 'f360:detach'])
    pad_ini = '[PAD]\nAJoyKey=1\nBJoyKey=0\nLJoyKey=131076\n'
    # the raw joystick path (Android's and the desktop's: no BWPORT_PAD_GC) with an old ini: buttons 0 1 9 and the hat's up are
    # A B L Up, as before the mapper; the same with A and B swapped in the ini must not be
    raw_vpad = ' '.join(['f240:attach', 'f250:down0', 'f262:pad', 'f270:up0', 'f280:down1', 'f292:pad', 'f300:up1', 'f310:down9',
                         'f322:pad', 'f330:up9', 'f335:hat1', 'f342:pad', 'f345:hat0', 'f352:pad', 'f360:detach'])
    raw_want = {262: ['A'], 292: ['B'], 322: ['L'], 342: ['Up'], 352: []}
    gc = {'BWPORT_PAD_GC': '1'}
    res = []
    for name, ini, env, check, must in (
            ('pad', pad_ini, dict(gc, BWPORT_VPAD=vpad), pad_check, True),
            ('pad-mapoff', pad_ini, dict(gc, BWPORT_VPAD=vpad, BWPORT_PAD_MAP='0'), pad_check, False),
            ('pad-raw', '', {'BWPORT_VPAD': raw_vpad}, lambda l: pad_check(l, raw_want), True),
            ('pad-raw-swapped', '[PAD]\nAJoyKey=1\nBJoyKey=0\n', {'BWPORT_VPAD': raw_vpad}, lambda l: pad_check(l, raw_want), False),
            ('capture-gc', '', dict(gc, BWPORT_VPAD=CAPTURE_VPAD), capture_check, True),
            ('capture-raw', '', {'BWPORT_VPAD': CAPTURE_VPAD}, capture_check, True),
            ('capture-gc-noclear', '', dict(gc, BWPORT_VPAD=CAPTURE_VPAD, BWPORT_PADCAP_CLEAR='0'), capture_check, False),
            ('capture-raw-noclear', '', {'BWPORT_VPAD': CAPTURE_VPAD, 'BWPORT_PADCAP_CLEAR': '0'}, capture_check, False)):
        rd = run_game(out, name, ini, dict(env, BWPORT_CFGSCRIPT='f380:quit=1'))
        log = open(rd + '/log.txt', errors='replace').read() if os.path.exists(rd + '/log.txt') else ''
        ok, why = check(log)
        res.append((name, ok == must, ('passes' if ok else 'fails') + (' as it must' if ok == must else ' (WRONG)') + ': ' + why))
        if ok == must or not os.environ.get('KEEP'):
            shutil.rmtree(rd, ignore_errors=True)
    touch = {'BWPORT_TOUCH': '844x390', 'BWPORT_CFGSCRIPT': 'f300:shot=t;f310:quit=1'}
    for name, ini, want in (('colors', 'TouchOutline=FF00FFFF\nTouchFill=00FFFFFF\nTouchFillOn=on\n', (True, True)),
                            ('colors-filloff', 'TouchOutline=FF00FFFF\nTouchFill=00FFFFFF\n', (True, False)),
                            ('colors-default', '', (False, False)),
                            ('colors-misspelt', 'Touch0utline=FF00FFFF\nTouchFil=00FFFFFF\nTouchFillOn=on\n', (True, True))):
        rd = run_game(out, name, ini, touch)
        png = rd + '/t.png'
        mag, cyan = pixels(png) if os.path.exists(png) else (-1, -1)
        if os.path.exists(png):
            shutil.copy(png, os.path.join(out, name + '.png'))
        ok = (mag > 300) == want[0] and (cyan > 300) == want[1]
        must = name != 'colors-misspelt'
        res.append((name, ok == must, '%s%s: outline-colour pixels %d, fill-colour pixels %d' % ('passes' if ok else 'fails',
                    ' as it must' if ok == must else ' (WRONG)', mag, cyan)))
        if ok == must or not os.environ.get('KEEP'):
            shutil.rmtree(rd, ignore_errors=True)
    # with the fill off the ink has a dark shadow (BWPORT_TOUCH_INKSHADOW=0: none): against the same shot without it, the ink over the
    # picture (SELECT, START, the menu's bars over the top screen) leaves pixels darker and none lighter; no shadow against no shadow
    # (the broken variant) must fail
    shot = {}
    for name, env in (('ink-shadow', {}), ('ink-noshadow', {'BWPORT_TOUCH_INKSHADOW': '0'}), ('ink-noshadow2', {'BWPORT_TOUCH_INKSHADOW': '0'})):
        rd = run_game(out, name, '', dict(touch, **env))
        shot[name] = png_rgb(rd + '/t.png') if os.path.exists(rd + '/t.png') else None
        shutil.rmtree(rd, ignore_errors=True)
    for name, a, b, must in (('ink-shadow', 'ink-shadow', 'ink-noshadow', True), ('ink-shadow-broken', 'ink-noshadow2', 'ink-noshadow', False)):
        if shot[a] is None or shot[b] is None or shot[a].shape != shot[b].shape:
            res.append((name, False, 'no shot'))
            continue
        d = shot[b].sum(axis=2) - shot[a].sum(axis=2)
        darker, lighter = int((d > 90).sum()), int((d < -90).sum())
        ok = darker > 200 and lighter * 10 < darker
        res.append((name, ok == must, '%s%s: pixels darker %d, lighter %d (want over 200, under a tenth)' % (
            'passes' if ok else 'fails', ' as it must' if ok == must else ' (WRONG)', darker, lighter)))
    for name, good, why in res:
        print('%-20s %s' % (name, why))
    return all(g for _, g, _ in res)


if __name__ == '__main__':
    if '--mutants' in sys.argv:
        sys.exit(0 if mutants() else 1)
    if '--game' in sys.argv:
        sys.exit(0 if game(sys.argv[sys.argv.index('--game') + 1]) else 1)
    ok, _ = unit()
    sys.exit(0 if ok else 1)
