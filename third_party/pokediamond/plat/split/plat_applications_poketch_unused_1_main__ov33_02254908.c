#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/poketch_system.h"
#include "applications/poketch/unused/1/graphics.h"

#include "bg_window.h"
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"

typedef struct PoketchUnusedApp1 {
    u8 state;
    u8 subState;
    u8 shouldExit;
    Unused1Data data;
    UnusedApp1Graphics *graphics;
    PoketchSystem *poketchSys;
} PoketchUnusedApp1;

typedef BOOL (*StateFunc)(PoketchUnusedApp1 *);

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchUnusedApp1 *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchUnusedApp1 *appData);
void Exit(void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchUnusedApp1 *appData, u32 newState);
BOOL State_LoadApp(PoketchUnusedApp1 *appData);
BOOL State_UpdateApp(PoketchUnusedApp1 *appData);
BOOL State_UnloadApp(PoketchUnusedApp1 *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchUnusedApp1 *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchUnusedApp1 *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchUnusedApp1 *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchUnusedApp1 *appData, u32 newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = 2;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchUnusedApp1 *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchUnusedApp1Graphics_StartTask(appData->graphics, 0);
        appData->subState++;
        break;
    case 1:
        if (PoketchUnusedApp1Graphics_TaskIsNotActive(appData->graphics, 0)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, 1);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchUnusedApp1 *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, 2);
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchUnusedApp1 *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchUnusedApp1Graphics_StartTask(appData->graphics, 1);
        appData->subState++;
        break;
    case 1:
        if (PoketchUnusedApp1Graphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
