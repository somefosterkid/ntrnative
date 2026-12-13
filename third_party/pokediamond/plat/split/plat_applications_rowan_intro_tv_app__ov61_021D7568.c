#include <nitro.h>
#include <string.h>

#include "generated/text_banks.h"

#include "bg_window.h"
#include "font.h"
#include "graphics.h"
#include "gx_layers.h"
#include "hardware_palette.h"
#include "heap.h"
#include "message.h"
#include "overlay_manager.h"
#include "palette.h"
#include "screen_fade.h"
#include "sound.h"
#include "string_gf.h"
#include "system.h"
#include "text.h"

#include "res/text/bank/rowan_intro_tv_app.h"

enum RowanIntroTvAppState {
    RIT_APP_STATE_INIT = 0,
    RIT_APP_STATE_WAIT_AND_START_BGM,
    RIT_APP_STATE_WAIT_AND_START_FADE_IN,
    RIT_APP_STATE_WAIT_SCREEN_FADE,
    RIT_APP_STATE_DISPLAY_TEXT_WAIT_INPUT,
    RIT_APP_STATE_EXIT_AFTER_FADE,
};

enum RowanIntroTvState {
    RIT_STATE_INIT = 0,
    RIT_STATE_WAIT_BEFORE_INPUT,
    RIT_STATE_WAIT_INPUT,
    RIT_STATE_EXIT,
};

typedef struct {
    enum HeapID heapID;
    BgConfig *bgConfig;
    MessageLoader *msgLoader;
    enum RowanIntroTvState state;
    Window window;
    int crtOverlayPosition;
    int delayUpdateCounter;
} RowanIntroTv;

BOOL RowanIntroTv_Init(ApplicationManager *appMan, enum RowanIntroTvAppState *state);
BOOL RowanIntroTv_Main(ApplicationManager *appMan, enum RowanIntroTvAppState *state);
BOOL RowanIntroTv_Exit(ApplicationManager *appMan, enum RowanIntroTvAppState *state);
static void RowanIntroTv_VBlankCallback(void *uncastTv);
static void RowanIntroTv_InitGraphics(RowanIntroTv *tv);
static void RowanIntroTv_FreeGraphics(RowanIntroTv *tv);
static void RowanIntroTv_InitMessageStructs(RowanIntroTv *tv);
static void RowanIntroTv_FreeMessageStructs(RowanIntroTv *tv);
static BOOL RowanIntroTv_Run(RowanIntroTv *tv, int msgEntryID, int unused0, int unused1);
static void RowanIntroTv_ShiftCrtOverlay(RowanIntroTv *tv);

BOOL RowanIntroTv_Init(ApplicationManager *appMan, enum RowanIntroTvAppState *unusedState);

BOOL RowanIntroTv_Main(ApplicationManager *appMan, enum RowanIntroTvAppState *state);

BOOL RowanIntroTv_Exit(ApplicationManager *appMan, enum RowanIntroTvAppState *unusedState)
{
    RowanIntroTv *tv = ApplicationManager_Data(appMan);
    enum HeapID heapID = tv->heapID;

    ApplicationManager_FreeData(appMan);
    Heap_Destroy(heapID);

    return TRUE;
}

void RowanIntroTv_VBlankCallback(void *uncastTv);

void RowanIntroTv_InitGraphics(RowanIntroTv *tv);

void RowanIntroTv_FreeGraphics(RowanIntroTv *tv);

void RowanIntroTv_InitMessageStructs(RowanIntroTv *tv);

void RowanIntroTv_FreeMessageStructs(RowanIntroTv *tv);

extern const WindowTemplate sMessageWindowTemplate;

BOOL RowanIntroTv_Run(RowanIntroTv *tv, int msgEntryID, int unused0, int unused1);

void RowanIntroTv_ShiftCrtOverlay(RowanIntroTv *tv);
