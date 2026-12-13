#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "struct_defs/daycare.h"

#include "applications/poketch/daycare_checker/graphics.h"
#include "applications/poketch/poketch_system.h"
#include "overlay005/daycare.h"

#include "bg_window.h"
#include "daycare_save.h"
#include "heap.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

typedef struct PoketchDaycare {
    u8 state;
    u8 subState;
    u8 shouldExit;
    DaycareStatus daycareStatus;
    DaycareCheckerGraphics *graphics;
    PoketchSystem *poketchSys;
    Daycare *daycareSaveData;
} PoketchDaycareChecker;

typedef BOOL (*StateFunc)(PoketchDaycareChecker *);

enum DaycareCheckerState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchDaycareChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchDaycareChecker *appData);
void Task_Main(SysTask *task, void *appData);
static void Exit(void *appData);
static void ChangeState(PoketchDaycareChecker *appData, u32 newState);
static BOOL State_LoadApp(PoketchDaycareChecker *appData);
static BOOL State_UpdateApp(PoketchDaycareChecker *appData);
static BOOL State_UnloadApp(PoketchDaycareChecker *appData);
static BOOL ScreenIsPressed(PoketchDaycareChecker *appData);
static void LoadDaycareSummary(DaycareStatus *daycareStatus, Daycare *daycare);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchDaycareChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchDaycareChecker *appData);

void Task_Main(SysTask *task, void *appData)
{
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchDaycareChecker *daycareChecker = appData;

    if (daycareChecker->state < NELEMS(stateFuncs)) {
        if (stateFuncs[daycareChecker->state](daycareChecker)) {
            Free(daycareChecker);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(daycareChecker->poketchSys);
        }
    }
}

void Exit(void *appData);

void ChangeState(PoketchDaycareChecker *appData, u32 newState);

BOOL State_LoadApp(PoketchDaycareChecker *appData);

BOOL State_UpdateApp(PoketchDaycareChecker *appData);

BOOL State_UnloadApp(PoketchDaycareChecker *appData);

BOOL ScreenIsPressed(PoketchDaycareChecker *apData);

void LoadDaycareSummary(DaycareStatus *daycareStatus, Daycare *daycare);
