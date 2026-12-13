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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchDaycareChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchDaycareChecker *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchDaycareChecker *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchDaycareChecker *appData, u32 newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchDaycareChecker *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchDaycareCheckerGraphics_StartTask(appData->graphics, DAYCARE_CHECKER_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchDaycareCheckerGraphics_TaskIsNotActive(appData->graphics, DAYCARE_CHECKER_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE_LOOP);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchDaycareChecker *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    switch (appData->subState) {
    case 0:
        if (ScreenIsPressed(appData)) {
            LoadDaycareSummary(&appData->daycareStatus, appData->daycareSaveData);
            PoketchDaycareCheckerGraphics_StartTask(appData->graphics, DAYCARE_CHECKER_GRAPHICS_RELOAD);
            appData->subState++;
        }
        break;
    case 1:
        if (PoketchDaycareCheckerGraphics_TaskIsNotActive(appData->graphics, DAYCARE_CHECKER_GRAPHICS_RELOAD)) {
            appData->subState = 0;
        }
        break;
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchDaycareChecker *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchDaycareCheckerGraphics_StartTask(appData->graphics, DAYCARE_CHECKER_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchDaycareCheckerGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

BOOL ScreenIsPressed(PoketchDaycareChecker *apData);

void LoadDaycareSummary(DaycareStatus *daycareStatus, Daycare *daycare);
