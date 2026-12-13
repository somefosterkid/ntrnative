#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/analog_watch/graphics.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "rtc.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"
#include "dpcall/GF_RTC_CopyTime.h"

typedef struct PoketchAnalogWatch {
    u8 state;
    u8 subState;
    u8 shouldExit;
    u8 unused[2];
    u8 lastUpdateMinute;
    u8 brightnessChangePending;
    u32 unused2[2];
    PoketchButtonManager *buttonManager;
    AnalogWatchData watchData;
    AnalogWatchGraphics *graphics;
    PoketchSystem *poketchSys;
} PoketchAnalogWatch;

typedef BOOL (*StateFunc)(PoketchAnalogWatch *);

enum AnalogWatchState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchAnalogWatch *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static void Free(PoketchAnalogWatch *appData);
static void Exit(void *appData);
void TouchCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

static void Task_Main(SysTask *task, void *taskMan);
static void ChangeState(PoketchAnalogWatch *appData, enum AnalogWatchState newState);
static BOOL State_LoadApp(PoketchAnalogWatch *appData);
static BOOL State_UpdateApp(PoketchAnalogWatch *appData);
static BOOL State_UnloadApp(PoketchAnalogWatch *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchAnalogWatch *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    static const TouchScreenRect sScreenHitBox[] = {
        { .rect = { .top = POKETCH_SCREEN_MIN_Y, .bottom = POKETCH_SCREEN_MAX_Y, .left = POKETCH_SCREEN_MIN_X, .right = POKETCH_SCREEN_MAX_X } }
    };

    if (PoketchAnalogWatch_New(&appData->graphics, &appData->watchData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->unused[0] = 1;
        appData->brightnessChangePending = FALSE;
        appData->watchData.isBright = FALSE;

        GF_RTC_CopyTime(&appData->watchData.time);

        if (appData->watchData.time.hour >= 24) {
            appData->watchData.time.hour %= 24;
        }

        if (appData->watchData.time.minute >= 60) {
            appData->watchData.time.hour %= 60;
        }

        appData->lastUpdateMinute = appData->watchData.time.minute;
        appData->buttonManager = PoketchButtonManager_New(sScreenHitBox, NELEMS(sScreenHitBox), TouchCallback, appData, HEAP_ID_POKETCH_APP);

        if (appData->buttonManager == NULL) {
            return FALSE;
        }

        appData->poketchSys = poketchSys;
        return TRUE;
    }

    return FALSE;
}

void Free(PoketchAnalogWatch *appData);

void Task_Main(SysTask *task, void *taskMan);

void Exit(void *appData);

void TouchCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void ChangeState(PoketchAnalogWatch *appData, enum AnalogWatchState newState);

BOOL State_LoadApp(PoketchAnalogWatch *appData);

BOOL State_UpdateApp(PoketchAnalogWatch *appData);

BOOL State_UnloadApp(PoketchAnalogWatch *appData);
