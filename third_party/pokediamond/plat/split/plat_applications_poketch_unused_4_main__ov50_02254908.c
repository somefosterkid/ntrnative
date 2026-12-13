#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/poketch_system.h"
#include "applications/poketch/unused/4/graphics.h"

#include "bg_window.h"
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"

typedef struct PoketchUnusedApp4 {
    u8 state;
    u8 subState;
    u8 shouldExit;
    Unused4Data data;
    UnusedApp4Graphics *graphics;
    PoketchSystem *poketchSys;
} PoketchUnusedApp4;

typedef BOOL (*StateFunc)(PoketchUnusedApp4 *);

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchUnusedApp4 *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchUnusedApp4 *appData);
void Exit(void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchUnusedApp4 *appData, u32 newState);
BOOL State_LoadApp(PoketchUnusedApp4 *appData);
BOOL State_UpdateApp(PoketchUnusedApp4 *appData);
BOOL State_UnloadApp(PoketchUnusedApp4 *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchUnusedApp4 *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchUnusedApp4 *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchUnusedApp4 *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchUnusedApp4 *appData, u32 newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = 2;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchUnusedApp4 *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchUnusedApp4Graphics_StartTask(appData->graphics, 0);
        appData->subState++;
        break;
    case 1:
        if (PoketchUnusedApp4Graphics_TaskIsNotActive(appData->graphics, 0)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, 1);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchUnusedApp4 *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, 2);
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchUnusedApp4 *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchUnusedApp4Graphics_StartTask(appData->graphics, 1);
        appData->subState++;
        break;
    case 1:
        if (PoketchUnusedApp4Graphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
