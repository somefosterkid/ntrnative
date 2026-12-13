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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchDaycareChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchDaycareChecker *appData);
void Task_Main(SysTask *task, void *appData);
void Exit(void *appData);
void ChangeState(PoketchDaycareChecker *appData, u32 newState);
BOOL State_LoadApp(PoketchDaycareChecker *appData);
BOOL State_UpdateApp(PoketchDaycareChecker *appData);
BOOL State_UnloadApp(PoketchDaycareChecker *appData);
BOOL ScreenIsPressed(PoketchDaycareChecker *appData);
void LoadDaycareSummary(DaycareStatus *daycareStatus, Daycare *daycare);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchDaycareChecker *daycareApp = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchDaycareChecker));

    if (daycareApp != NULL) {
        if (Init(daycareApp, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, daycareApp, 1) != NULL) {
                *appData = daycareApp;
                return TRUE;
            }
        }
        Heap_Free(daycareApp);
    }
    return FALSE;
}

BOOL Init(PoketchDaycareChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    appData->daycareSaveData = SaveData_GetDaycare(PoketchSystem_GetSaveData(poketchSys));

    LoadDaycareSummary(&appData->daycareStatus, appData->daycareSaveData);

    if (PoketchDaycareCheckerGraphics_New(&appData->graphics, &appData->daycareStatus, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->poketchSys = poketchSys;

        return TRUE;
    }

    return FALSE;
}

void Free(PoketchDaycareChecker *appData)
{
    PoketchDaycareCheckerGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchDaycareChecker *appData, u32 newState);

BOOL State_LoadApp(PoketchDaycareChecker *appData);

BOOL State_UpdateApp(PoketchDaycareChecker *appData);

BOOL State_UnloadApp(PoketchDaycareChecker *appData);

BOOL ScreenIsPressed(PoketchDaycareChecker *apData);

void LoadDaycareSummary(DaycareStatus *daycareStatus, Daycare *daycare);
