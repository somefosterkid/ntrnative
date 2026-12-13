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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchAnalogWatch *analogWatch = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchAnalogWatch));

    if (analogWatch != NULL) {
        if (Init(analogWatch, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, analogWatch, 1) != NULL) {
                *appData = analogWatch;
                return TRUE;
            }
        }

        Heap_Free(analogWatch);
    }

    return FALSE;
}

BOOL Init(PoketchAnalogWatch *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchAnalogWatch *appData);

void Task_Main(SysTask *task, void *taskMan);

void Exit(void *appData);

void TouchCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void ChangeState(PoketchAnalogWatch *appData, enum AnalogWatchState newState);

BOOL State_LoadApp(PoketchAnalogWatch *appData);

BOOL State_UpdateApp(PoketchAnalogWatch *appData);

BOOL State_UnloadApp(PoketchAnalogWatch *appData);
