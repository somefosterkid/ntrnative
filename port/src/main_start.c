// The PC build's start (docs/port-runtime.md): what runs before libntr's main(), which sets up the simulated DS
// (SDL window, GL, the ARM7's PXI threads, sim_config.ini, header.bin) and then calls the game's entry, NitroMain
// (src/system/main.c's main: port_runtime.h names it so).
//
// A constructor, so it runs first, on the main thread:
// - the working directory: BWPORT_DIR if set (win64: else the run\ folder next to the exe). libntr finds everything in the working directory: the extracted ROM
//   (the game's files: a/0/0/0 ..., header.bin), save.bin, sim_config.ini, imgui.ini, DbgLog.txt;
// - sim_config.ini with the PC build's defaults when there is none (libntr then reads it instead of writing its own);
// - the ROM's files: extracted from BWPORT_ROM or the first *.nds in the directory when a/0/0/0 or header.bin is
//   missing (else libntr's FS asks for a ROM in its ImGui file dialog at the first file the game opens);
// - CARD_Enable: libntr's CARD_Init enables the card only for a card boot (OS_GetBootType is 0 on PC);
// - the game lock (main_threads.c), held by the main thread from here on.
#include <nitro.h>
#include <SDL2/SDL.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "launcher_core.h"
#include "port_game.h"
#ifdef __APPLE__
#include <TargetConditionals.h>
#include <mach-o/dyld.h>    // (_NSGetExecutablePath: macOS's app bundle)
#endif
#if defined(__APPLE__) && TARGET_OS_IOS
#define PORT_IOS 1
#endif
#ifdef _WIN32
#include <direct.h>
#define PORT_MKDIR(path) _mkdir(path)
#else
#define PORT_MKDIR(path) mkdir(path, 0755)
#endif

void PORT_RuntimeInit(void);

static BOOL FileExists(const char *path) {
    FILE *f = fopen(path, "rb");
    if (f != NULL) {
        fclose(f);
        return TRUE;
    }
    return FALSE;
}

// The PC build's keys and settings (libntr's own: A Z, B X, X C, Y V, L Q, R E, Start Enter, Select right Shift, and
// a 3D scale of 10, libntr's own renderer, now removed): the DS's buttons where they sit on a DS (B left of A, Y left of X) and where DS emulators put
// them (DeSmuME, melonDS: A X, B Z, X S, Y A, L Q, R W), and a Resolution of 1 (the DS's, which any machine keeps up with). The mouse is the touch screen (libntr: a button down on the bottom screen). libntr's other keys: ` the debug
// GUI, Tab the frame cap, Space fast forward
static void WriteDefaultConfig(void) {
    FILE *f;

    if (FileExists("sim_config.ini") || (f = fopen("sim_config.ini", "w")) == NULL) {
        return;
    }
    fprintf(f, "; bw-port's defaults (port/src/main_start.c); delete this file for them again\n");
    fprintf(f, "[General]\nRenderer=auto\nResolution=1\nSound=acore\nFullScreen=false\nMasterVolume=127\nScreenLayout=Vertical\n"
               "SwapScreens=false\nFrameRate=60\n\n");
#if defined(PORT_IOS) || defined(__ANDROID__)
    fprintf(f, "; iOS, Android: the side panels off, the picture gets the width (the menu bar stays: it is how the settings are reached)\n");
    fprintf(f, "[General]\nShowInputPanel=false\nShowMetrics=false\n\n");
#endif
#ifdef PORT_IOS
    fprintf(f, "; iOS speed model: Smooth motion on (the frame rate follows it), Skip frames when slow on, the fast-forward button 4x\n");
    fprintf(f, "[General]\nSmoothMotion=on\nFrameSkip=auto\nFastForwardSpeed=4\n\n");
#endif
    fprintf(f, "[PAD]\n");
    fprintf(f, "AKey=%d\nBKey=%d\nXKey=%d\nYKey=%d\n", SDLK_x, SDLK_z, SDLK_s, SDLK_a);
    fprintf(f, "UpKey=%d\nDownKey=%d\nLeftKey=%d\nRightKey=%d\n", SDLK_UP, SDLK_DOWN, SDLK_LEFT, SDLK_RIGHT);
    fprintf(f, "LKey=%d\nRKey=%d\nStartKey=%d\nSelectKey=%d\n", SDLK_q, SDLK_w, SDLK_RETURN, SDLK_RSHIFT);
    fprintf(f, "GUIKey=%d\nFrameCapToggleKey=%d\nFrameCapKey=%d\n", SDLK_BACKQUOTE, SDLK_TAB, SDLK_SPACE);
    fclose(f);
}

#ifdef PORT_IOS
// iOS: the app's container. Documents is what the Files app shows (UIFileSharingEnabled): the user's ROM, save.bin and
// sim_config.ini live there. The working directory is Library/Application Support/bwport, which the Files app does not
// show: the ROM's extracted files, imgui.ini ... and a symlink there for each of the two files that stay in Documents.
static char sDocs[1024];
#define ROM_DIR sDocs
#else
#define ROM_DIR "."
#endif

static const char *FindRom(char *buf, size_t size) {
    const char *env = getenv("BWPORT_ROM");
    DIR *dir;
    struct dirent *e;

    if (env != NULL) {
        return env;
    }
    if ((dir = opendir(ROM_DIR)) == NULL) {
        return NULL;
    }
    while ((e = readdir(dir)) != NULL) {
        size_t n = strlen(e->d_name);
        if (n > 4 && (strcmp(e->d_name + n - 4, ".nds") == 0 || strcmp(e->d_name + n - 4, ".NDS") == 0)) {
            snprintf(buf, size, "%s/%s", ROM_DIR, e->d_name);
            closedir(dir);
            return buf;
        }
    }
    closedir(dir);
    return NULL;
}

// The game whose files are in the working directory, by header.bin's game code (0x0C): the flat layout (BWPORT_DIR, Android's
// test runs) has no launcher to say it; in a game's folder it is the game PORT_EnterGame chose
static void GameFromHeader(void) {
    char head[16];
    FILE *f = fopen("header.bin", "rb");

    if (f != NULL) {
        if (fread(head, 1, sizeof(head), f) == sizeof(head)) {
            char code[5] = {head[12], head[13], head[14], head[15], 0};
            PORT_SetGame(code);
        }
        fclose(f);
    }
}

// TRUE when the ROM's files are here (extracted now or before); FALSE: no ROM (port/src/ios_main.c asks for one)
BOOL PORT_ExtractRomIfMissing(void) {
    char name[1100];
    const char *rom;
    int files;

    if (LC_HasFilesIn(".")) {    // header.bin and the extraction's mark (Platinum has no a/ tree), or a/0/0/0
        return TRUE;
    }
    if ((rom = FindRom(name, sizeof(name))) == NULL || !FileExists(rom)) {
        fprintf(stderr, "bwport: no extracted ROM here (a/0/0/0, header.bin) and no ROM to extract: set BWPORT_ROM "
                        "or put the .nds in the working directory (else libntr asks for one)\n");
        return FALSE;
    }
    files = LC_ExtractRom(rom, ".");    // port/src/launcher_core.c, the ROM's FNT and FAT; its progress: PORT_ExtractPercent
    return files > 0;
}

void PORT_LogSettings(void);
void PORT_CrashTest(void);

#ifndef PORT_IOS
extern char bwport_sim_config_path[1100];    // libntr-ios-configpath.patch
#else
// SDL's UIKit start moves the working directory to the app bundle before IosRun: back to ours (PORT_EnterWorkDir)
static char sWorkDir[1100];
#endif

static char sRoot[1100];            // the launcher's root (iOS: Documents)
static BOOL sWantLauncher;          // iOS: the launcher runs before the game boots (machine.c's SIM_RunGame asks)
static const LC_Game *sAutoPlay;    // iOS: the last game's ROM is there but not its files: the launcher extracts them and plays
static char sNote[1800];            // why the launcher is up again (PORT_GameDataRefused), or the old save's note, for it to say first
static char sNoteTitle[64];         // its title: "The game can't start", or the old save's own

// Into a game (the start, or the launcher's Play): its folders made, a tiered backup of its save as the last session left it
// (launcher_core.c says why at start), LastGame, then its working directory; iOS: the links there to its save and to the
// settings in Documents. FALSE: the working directory stays where it was.
void PORT_SkipMenuArm(void);   // skip_menu.c
void PORT_AssetSetRom(const char *code, const char *path);   // asset_load.c
void PORT_AssetSetRomDir(const char *dir);                   // asset_load.c

int PORT_EnterGame(const LC_Game *g) {
    char gameDir[1200], gameWork[1200];

    PORT_SetGame(g->code);   // games.c: PORT_Game, the game machine.c starts (its table: port/include/port_game.h)
    LC_GameDir(g, gameDir, sizeof(gameDir));
    LC_GameWorkDir(g, gameWork, sizeof(gameWork));
    {
        char rom[1300];
        snprintf(rom, sizeof(rom), "%s/%s.nds", gameDir, g->folder);
        PORT_AssetSetRom(g->code, rom);   // asset_load.c reads the game's data tables from it at the boot
    }
    PORT_MKDIR(gameDir);
    PORT_MKDIR(gameWork);
    LC_TierBackup(g);
    if (LC_HasRom(g) || LC_HasFiles(g)) {
        LC_SetLastGame(g);
    }
    if (chdir(gameWork) != 0) {
        fprintf(stderr, "bwport: can't enter %s: the root stays the working directory\n", gameWork);
        return FALSE;
    }
    fprintf(stderr, "bwport: launcher: %s, in %s\n", g->title, gameWork);
    PORT_SkipMenuArm();   // skip_menu.c: a start or the launcher's Play may skip the title (a Restart to title does not)
#ifdef PORT_IOS
    {
        char link[1300], target[1300];
        snprintf(link, sizeof(link), "%s/save.bin", gameWork);
        snprintf(target, sizeof(target), "%s/save.bin", gameDir);
        unlink(link);    // the container's path changes on a reinstall or an update: a link from before points nowhere
        symlink(target, link);    // a dangling link is fine: fopen "wb" creates the target
        snprintf(link, sizeof(link), "%s/sim_config.ini", gameWork);
        snprintf(target, sizeof(target), "%s/sim_config.ini", sRoot);
        unlink(link);
        symlink(target, link);
        snprintf(sDocs, sizeof(sDocs), "%s", gameDir);
        if (getcwd(sWorkDir, sizeof(sWorkDir)) == NULL) {
            sWorkDir[0] = 0;
        }
    }
#else
    snprintf(bwport_sim_config_path, sizeof(bwport_sim_config_path), "%s/sim_config.ini", sRoot);
#endif
    return TRUE;
}

// machine.c, before the game boots: the launcher first (iOS: no game chosen at the start, or the settings' Games row)
int PORT_LauncherWanted(void) {
    return sWantLauncher;
}

void PORT_SetLauncherWanted(int on) {
    sWantLauncher = on;
#if !defined(__APPLE__) && !defined(__ANDROID__)
    // Linux and Windows restart as a new process (reset.c) until their in-process restart exists: Game > Games... travels to it as
    // BWPORT_GAMES (LauncherStart reads and clears it); Restart to title clears it
#ifdef _WIN32
    _putenv(on ? "BWPORT_GAMES=1" : "BWPORT_GAMES=");
#elif defined(__linux__)
    if (on) {
        setenv("BWPORT_GAMES", "1", 1);
    } else {
        unsetenv("BWPORT_GAMES");
    }
#endif
#endif
}

const char *PORT_LauncherRoot(void) {    // the desktop's launcher works in the root (launcher_gui.cpp)
    return sRoot;
}

const LC_Game *PORT_LauncherAutoPlay(void) {
    const LC_Game *g = sAutoPlay;
    sAutoPlay = NULL;
    return g;
}

int PORT_AssetsErrorIsBuild(void);    // asset_load.c
#ifdef __ANDROID__
int bwport_android_leave(int play);   // android_main.c
#endif

// machine.c: the game's data tables couldn't be read from its ROM (asset_load.c's reason: no ROM copy, one cut short, corrupt or
// of another revision; a flat layout's ROM not found), or this build can't fill them (PORT_AssetsErrorIsBuild). The words fit the
// cause: add the ROM again only when the ROM is the problem, and the flat layout's save waiting for Black's ROM is named. With a
// launcher on screen (iOS, the desktop) it comes up again and says it first (PORT_LauncherTakeNote), where the ROM can be added,
// and the game Play picks loads then. Android (the launcher is LauncherActivity, in the app's main process; the game runs in
// ":game"): the message, then back to the library as Games goes (bwport_android_leave). Without a launcher (BWPORT_DIR's flat
// folder: the test tools): the message, and the process ends.
void PORT_GameDataRefused(const char *why) {
    const LC_Game *g = LC_GameByCode(PORT_Game->code);
    const char *title = g != NULL ? g->title : PORT_Game->code;
    char text[900];
    int n;

    if (PORT_AssetsErrorIsBuild()) {
        snprintf(text, sizeof(text), "%s can't start: this build of the app doesn't have its game data, so adding the ROM again "
                 "won't help. It needs a build made with this game's ROM.", title);
    } else if (sRoot[0] != 0 && g == LC_Games(&n) && LC_OldSaveWaits()) {
        snprintf(text, sizeof(text), "%s can't start: its ROM isn't there, or isn't the supported dump. Your save from before the "
                 "game library (save.bin in the app's folder) is kept: add %s's ROM and the save moves into its folder with it.",
                 title, title);
    } else {
        snprintf(text, sizeof(text), "%s can't start: its data is read from its ROM at every start, and that failed. Add the "
                 "game's ROM again.", title);
    }
    fprintf(stderr, "bwport: %s can't start: %s\n", title, why);
#ifndef __ANDROID__
    if (sRoot[0] != 0) {
        snprintf(sNoteTitle, sizeof(sNoteTitle), "The game can't start");
        snprintf(sNote, sizeof(sNote), "%s\n\n(%s)", text, why);
        fprintf(stderr, "bwport: launcher: %s's data couldn't be read from its ROM: the launcher again\n", title);
        PORT_SetLauncherWanted(1);
        return;
    }
#endif
    fflush(stdout);
    fflush(stderr);
    if (getenv("BWPORT_HIDDEN") == NULL) {    // (a hidden test run: no one to read it)
#ifdef __ANDROID__
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "bwport", text, NULL);    // (the reason is in the log)
#else
        char box[sizeof(text) + 1400];
        snprintf(box, sizeof(box), "%s\n\n(%s)", text, why);
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "bwport", box, NULL);
#endif
    }
#ifdef __ANDROID__
    if (bwport_android_leave(0)) {    // started by the launcher: the library again (BwportActivity.leaveGame ends this process)
        for (;;) {
            SDL_Delay(1000);
        }
    }
#endif
    exit(1);    // (the host's exit: it ends the process, port_prefix.h)
}

// the launcher, as it comes up: the note PORT_GameDataRefused or the start left (NULL: none), once, and its title
const char *PORT_LauncherTakeNote(const char **title) {
    static char shown[sizeof(sNote)], shownTitle[sizeof(sNoteTitle)];

    if (sNote[0] == 0) {
        return NULL;
    }
    memcpy(shown, sNote, sizeof(shown));
    memcpy(shownTitle, sNoteTitle, sizeof(shownTitle));
    sNote[0] = 0;
    if (title != NULL) {
        *title = shownTitle;
    }
    return shown;
}

// the old layout's save (launcher_core.c, section 6): a note of its own, not "The game can't start" (the game may start fine)
static void OldSaveNote(const char *text) {
    snprintf(sNoteTitle, sizeof(sNoteTitle), "Your old save");
    snprintf(sNote, sizeof(sNote), "%s", text);
}

#ifdef __ANDROID__
// Android's launcher is its own activity (LauncherActivity, the app's main process): the game's process is started with its game
// chosen (BWPORT_GAME) and never shows one; Games and a refused game go back to it through bwport_android_leave (iOS:
// ios_launcher.m; the desktop: launcher_gui.cpp)
void PORT_RunLauncher(void) {
    sWantLauncher = FALSE;
}
#endif

// The launcher's start (docs/launcher.md, sections 4 and 6; port/src/launcher_core.c), in the root, which is the working
// directory here (iOS: Documents is the root, the working directory the hidden one): the one-time migration of a flat
// layout, the game (launcher.ini's LastGame, else the first game folder, else Black's), a desktop's ROM imported by itself
// (BWPORT_ROM or a .nds in the root), then into the game's folder. iOS: launcher.ini's Start=launcher, or no game, leaves
// the working directory in the root and the launcher runs before the game boots (port/src/ios_launcher.m).
// FALSE: the flat layout stays (a failed migration), as before the launcher.
static BOOL LauncherStart(void) {
    char work[1100], err[600];
    const LC_Game *found[LC_MAX_GAMES], *g;
    int n, i;

    if (getcwd(work, sizeof(work)) == NULL) {
        return FALSE;
    }
#ifdef PORT_IOS
    snprintf(sRoot, sizeof(sRoot), "%s", sDocs);
#else
    snprintf(sRoot, sizeof(sRoot), "%s", work);
#endif
    LC_Init(sRoot, work);
#if !defined(__APPLE__) && !defined(__ANDROID__) && !defined(PORT_IOS)
    // the restart starts a new process in the game's folder (the cwd it had): it works in the root again (PortStart)
#ifdef _WIN32
    {
        static char env[1200];
        snprintf(env, sizeof(env), "BWPORT_ROOT=%s", sRoot);
        _putenv(env);
    }
#else
    setenv("BWPORT_ROOT", sRoot, 1);
#endif
#endif
    if (getenv("BWPORT_LCTEST") != NULL) {    // the core's test hook: its steps, then the exit
        int fails = LC_TestScript(getenv("BWPORT_LCTEST"));
        fprintf(stderr, "lctest: %d failed\n", fails);
        _Exit(fails != 0);
    }
    if (LC_IsFlat() || LC_OldSaveWaits()) {
        char name[1100];

        // the migration, and the old layout's save.bin waiting for Black's ROM (launcher_core.c, LC_StartOld): the flat layout
        // runs only Black on it; else the launcher comes up and says where the save is (Black's ROM added there carries it in)
        if (LC_StartOld(FindRom(name, sizeof(name)), err, sizeof(err))) {
            return FALSE;
        }
        if (err[0] != 0) {
            OldSaveNote(err);
        }
    }
    n = LC_Scan(found, LC_MAX_GAMES);
    g = LC_LastGame();
    for (i = 0; g != NULL && i < n && found[i] != g; i++) {
    }
    if (g == NULL || i == n) {
        g = n > 0 ? found[0] : LC_Games(&i);    // no game yet: Black's folder (the table's first)
    }
    // Android: the launcher's Play (LauncherActivity.enter); elsewhere a test's choice (BWPORT_GAME=IRAO: White)
    if (getenv("BWPORT_GAME") != NULL && LC_GameByCode(getenv("BWPORT_GAME")) != NULL) {
        g = LC_GameByCode(getenv("BWPORT_GAME"));
    }
#ifdef PORT_IOS
    if (LC_StartMode() == LC_START_LAUNCHER || (!LC_HasRom(g) && !LC_HasFiles(g))) {
        fprintf(stderr, "bwport: launcher: %s: the launcher first\n", LC_StartMode() == LC_START_LAUNCHER ? "Start=launcher" : "no game");
        sWantLauncher = TRUE;
        return TRUE;
    }
    if (!LC_HasFiles(g)) {
        fprintf(stderr, "bwport: launcher: %s's files are missing: the launcher extracts them\n", g->title);
        sWantLauncher = TRUE;
        sAutoPlay = g;
        return TRUE;
    }
#else
    if (!LC_HasRom(g) && !LC_HasFiles(g)) {    // the desktop's drop-in: BWPORT_ROM, else a .nds in the root
        char gameDir[1200], name[1100];
        const char *rom = FindRom(name, sizeof(name));    // still in the root
        if (rom != NULL) {
            LC_GameDir(g, gameDir, sizeof(gameDir));
            PORT_MKDIR(gameDir);
            if (LC_ImportRom(rom, NULL, err, sizeof(err)) == 0 && err[0] != 0) {
                OldSaveNote(err);    // (Black's ROM, its old save not carried in: LC_ReadyToPlay below keeps Black waiting)
            }
        }
    }
#ifndef __ANDROID__
    // the desktop: launcher.ini's Start=launcher, or no game, leaves the working directory in the root and the Games window
    // (port/src/launcher_gui.cpp) runs before the game boots; a ROM copy without its files is extracted by the launcher. Linux and
    // Windows restart as a new process (reset.c, BWPORT_RESET): the game's own reset goes back to its title, not here
    const char *games = getenv("BWPORT_GAMES");    // Game > Games... of the process before (a restart)
    int gamesAsked = games != NULL && games[0] != 0;
    if (gamesAsked || (LC_StartMode() == LC_START_LAUNCHER && getenv("BWPORT_RESET") == NULL) || (!LC_HasRom(g) && !LC_HasFiles(g))) {
        fprintf(stderr, "bwport: launcher: %s: the launcher first\n",
                gamesAsked ? "Game > Games..." : LC_StartMode() == LC_START_LAUNCHER ? "Start=launcher" : "no game");
        PORT_SetLauncherWanted(0);    // (clears BWPORT_GAMES: a later restart goes back to the title)
        sWantLauncher = TRUE;
        return TRUE;
    }
    if (!LC_HasFiles(g)) {
        fprintf(stderr, "bwport: launcher: %s's files are missing: the launcher extracts them\n", g->title);
        sWantLauncher = TRUE;
        sAutoPlay = g;
        return TRUE;
    }
#endif
#endif
    // Black while its old save waits and can't be carried in: not without it (LC_ReadyToPlay). The launcher says why; Android's
    // LauncherActivity asked before Play (nativeReadyToPlay), so here it is the second line: the message, back to the library
    if (LC_ReadyToPlay(g, err, sizeof(err)) != 0) {
#ifdef __ANDROID__
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Your old save", err, NULL);
        if (bwport_android_leave(0)) {
            for (;;) {
                SDL_Delay(1000);
            }
        }
        _Exit(1);
#else
        fprintf(stderr, "bwport: launcher: %s waits for its old save: the launcher first\n", g->title);
        OldSaveNote(err);
        sWantLauncher = TRUE;
        return TRUE;
#endif
    }
    return PORT_EnterGame(g);
}

#ifdef PORT_IOS
void PORT_EnterWorkDir(void) {
    if (sWorkDir[0] != 0 && chdir(sWorkDir) != 0) {
        fprintf(stderr, "bwport: can't enter %s\n", sWorkDir);
    }
}
#endif

#ifdef __ANDROID__
// Android: System.loadLibrary runs a library's constructors on Java's UI thread, before SDL's thread (where the game runs and
// takes the game lock) exists and before the app's storage path is known: port/src/android_main.c calls this from SDL_main,
// with BWPORT_DIR set to the app's storage directory
void PORT_AndroidStart(void) {
#else
__attribute__((constructor)) static void PortStart(void) {
#endif
    const char *dir = getenv("BWPORT_DIR");
    BOOL launcher = dir == NULL;    // BWPORT_DIR: one game in a flat folder, no launcher, no migration (the test tools; Android)
#ifdef _WIN32
    // started directly (not through bwport.bat): the run\ folder next to the exe, as the .bat does
    char defDir[1024];
    if (dir == NULL) {
        char *base = SDL_GetBasePath();    // the exe's folder, with its trailing separator
        if (base != NULL && strlen(base) + 4 < sizeof(defDir)) {
            strcpy(defDir, base);
            strcat(defDir, "run");
            PORT_MKDIR(defDir);
            dir = defDir;
        }
        SDL_free(base);
    }
#endif

#ifdef PORT_IOS
    if (dir == NULL && getenv("HOME") != NULL) {
        static char work[1100];
        char link[1200], target[1200];

        snprintf(sDocs, sizeof(sDocs), "%s/Documents", getenv("HOME"));
        PORT_MKDIR(sDocs);
        snprintf(work, sizeof(work), "%s/Library", getenv("HOME"));
        PORT_MKDIR(work);
        snprintf(work, sizeof(work), "%s/Library/Application Support", getenv("HOME"));
        PORT_MKDIR(work);
        snprintf(work, sizeof(work), "%s/Library/Application Support/bwport", getenv("HOME"));
        PORT_MKDIR(work);
        snprintf(link, sizeof(link), "%s/sim_config.ini", work);
        snprintf(target, sizeof(target), "%s/sim_config.ini", sDocs);
        unlink(link);    // the container's path changes on a reinstall or an update: a link from before points nowhere
        symlink(target, link);    // a dangling link is fine: fopen "wb" creates the target
        dir = work;
    }
#elif defined(__APPLE__)
    // macOS, the release app (tools/mac_package.sh): started from Finder its working directory is /, so an exe inside a .app
    // bundle takes ~/Library/Application Support/bwport as its root, as iOS's hidden folder. A bare exe keeps the working
    // directory (the build dir's and the test tools' runs).
    char exe[1024];
    uint32_t exeLen = sizeof(exe);
    static char appRoot[1100];
    if (dir == NULL && getenv("HOME") != NULL && _NSGetExecutablePath(exe, &exeLen) == 0 && strstr(exe, ".app/Contents/MacOS/") != NULL) {
        snprintf(appRoot, sizeof(appRoot), "%s/Library", getenv("HOME"));
        PORT_MKDIR(appRoot);
        snprintf(appRoot, sizeof(appRoot), "%s/Library/Application Support", getenv("HOME"));
        PORT_MKDIR(appRoot);
        snprintf(appRoot, sizeof(appRoot), "%s/Library/Application Support/bwport", getenv("HOME"));
        PORT_MKDIR(appRoot);
        dir = appRoot;
    }
#endif
    if (dir != NULL && chdir(dir) != 0) {
        fprintf(stderr, "bwport: can't enter BWPORT_DIR %s\n", dir);
    }
#if !defined(__APPLE__) && !defined(__ANDROID__) && !defined(PORT_IOS)
    if (getenv("BWPORT_DIR") == NULL && getenv("BWPORT_ROOT") != NULL && getenv("BWPORT_ROOT")[0] != 0 && chdir(getenv("BWPORT_ROOT")) != 0) {
        fprintf(stderr, "bwport: can't enter BWPORT_ROOT %s\n", getenv("BWPORT_ROOT"));
    }
#endif
    WriteDefaultConfig();    // in the root
#ifdef PORT_IOS
    launcher = launcher && sDocs[0] != 0;
#endif
    if (launcher && !LauncherStart()) {
#ifdef PORT_IOS
        // the flat layout (Documents' save.bin, linked from the working directory, as before the launcher)
        char link[1200], target[1200];
        snprintf(link, sizeof(link), "%s/Library/Application Support/bwport/save.bin", getenv("HOME"));
        snprintf(target, sizeof(target), "%s/save.bin", sDocs);
        unlink(link);
        symlink(target, link);
#endif
    }
#ifdef PORT_IOS
    if (getcwd(sWorkDir, sizeof(sWorkDir)) == NULL) {
        sWorkDir[0] = 0;
    }
#endif
    PORT_LogSettings();    // port/src/ios_log.c: iOS only
    PORT_CrashTest();      // port/src/crash_bt.c: BWPORT_CRASHTEST
    if (!sWantLauncher) {
        PORT_ExtractRomIfMissing();    // (iOS: the launcher's game has its files; this is the flat layout's, BWPORT_DIR or a failed migration)
        GameFromHeader();
        PORT_AssetSetRomDir(ROM_DIR);    // asset_load.c reads the game's data from the ROM extracted here (iOS: in Documents)
    }
    CARD_Enable(TRUE);
    PORT_RuntimeInit();
}
