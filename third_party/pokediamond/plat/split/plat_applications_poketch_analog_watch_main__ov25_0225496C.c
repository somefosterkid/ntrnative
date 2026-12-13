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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchAnalogWatch *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchAnalogWatch *appData);
void Exit(void *appData);
void TouchCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *taskMan);
void ChangeState(PoketchAnalogWatch *appData, enum AnalogWatchState newState);
BOOL State_LoadApp(PoketchAnalogWatch *appData);
BOOL State_UpdateApp(PoketchAnalogWatch *appData);
BOOL State_UnloadApp(PoketchAnalogWatch *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchAnalogWatch *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchAnalogWatch *appData);

void Task_Main(SysTask *task, void *taskMan);

void Exit(void *appData)
{
    ((PoketchAnalogWatch *)appData)->shouldExit = TRUE;
}

void TouchCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData)
{
    PoketchAnalogWatch *analogWatch = appData;

    switch (touchState) {
    case BUTTON_TOUCH_PRESSED:
        analogWatch->watchData.isBright = TRUE;
        analogWatch->brightnessChangePending = TRUE;
        break;
    case BUTTON_TOUCH_RELEASED:
        analogWatch->watchData.isBright = FALSE;
        analogWatch->brightnessChangePending = TRUE;
        break;
    }
}

void ChangeState(PoketchAnalogWatch *appData, enum AnalogWatchState newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchAnalogWatch *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchAnalogWatchGraphics_StartTask(appData->graphics, ANALOG_WATCH_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchAnalogWatchGraphics_TaskIsNotActive(appData->graphics, ANALOG_WATCH_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchAnalogWatch *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    if (appData->brightnessChangePending) {
        appData->brightnessChangePending = FALSE;
        PoketchAnalogWatchGraphics_StartTask(appData->graphics, ANALOG_WATCH_GRAPHICS_BRIGHTNESS);
    }

    if (PoketchAnalogWatchGraphics_TaskIsNotActive(appData->graphics, ANALOG_WATCH_GRAPHICS_TIME)) {
        appData->lastUpdateMinute = appData->watchData.time.minute;
        GF_RTC_CopyTime(&appData->watchData.time);

        if (appData->lastUpdateMinute != appData->watchData.time.minute) {
            PoketchAnalogWatchGraphics_StartTask(appData->graphics, ANALOG_WATCH_GRAPHICS_TIME);
        }
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchAnalogWatch *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchAnalogWatchGraphics_StartTask(appData->graphics, ANALOG_WATCH_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchAnalogWatchGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }

        break;
    }

    return FALSE;
}
