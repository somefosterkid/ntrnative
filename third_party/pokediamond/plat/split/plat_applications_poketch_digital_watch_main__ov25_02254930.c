#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/digital_watch/graphics.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "rtc.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

typedef struct PoketchDigitalWatch {
    u8 state;
    u8 subState;
    u8 shouldExit;
    u8 unused_0;
    u8 unused_1;
    u8 hour;
    u8 minute;
    u8 backlightChange;
    u8 unused_2[8];
    PoketchButtonManager *buttonManager;
    DigitalWatchData watchData;
    PoketchDigitalWatchGraphics *graphics;
    PoketchSystem *poketchSys;
} PoketchDigitalWatch;

typedef BOOL (*StateFunc)(PoketchDigitalWatch *);

enum DigitalWatchState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchDigitalWatch *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchDigitalWatch *appData);
static void Exit(void *appData);

static void ChangeState(PoketchDigitalWatch *appData, enum DigitalWatchState newState);
void Task_Main(SysTask *task, void *taskManager);
static BOOL State_LoadApp(PoketchDigitalWatch *appData);
static BOOL State_UpdateApp(PoketchDigitalWatch *appData);
static BOOL State_UnloadApp(PoketchDigitalWatch *appData);

static void ToggleBacklight(u32 btnNumber, u32 buttonState, u32 touchState, void *appDataIn);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchDigitalWatch *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchDigitalWatch *appData);

void Task_Main(SysTask *task, void *callbackData)
{
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp,
    };

    PoketchDigitalWatch *appData = callbackData;

    if (appData->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(appData->poketchSys, appData->buttonManager);

        if (stateFuncs[appData->state](appData)) {
            Free(appData);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(appData->poketchSys);
        }
    }
}

void Exit(void *appData);

void ToggleBacklight(u32 btnNumber, u32 buttonState, u32 touchState, void *appDataIn);

void ChangeState(PoketchDigitalWatch *appData, enum DigitalWatchState newState);

BOOL State_LoadApp(PoketchDigitalWatch *appData);

BOOL State_UpdateApp(PoketchDigitalWatch *appData);

BOOL State_UnloadApp(PoketchDigitalWatch *appData);
