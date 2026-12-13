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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchUnusedApp1 *unusedApp = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchUnusedApp1));

    if (unusedApp != NULL) {
        if (Init(unusedApp, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, unusedApp, 1) != NULL) {
                *appData = unusedApp;
                return TRUE;
            }
        }

        Heap_Free(unusedApp);
    }

    return FALSE;
}

BOOL Init(PoketchUnusedApp1 *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    if (PoketchUnusedApp1Graphics_New(&appData->graphics, &appData->data, bgConfig)) {
        appData->state = 0;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->poketchSys = poketchSys;

        return TRUE;
    }

    return FALSE;
}

void Free(PoketchUnusedApp1 *appData)
{
    PoketchUnusedApp1Graphics_Free(appData->graphics);
    Heap_Free(appData);
}

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchUnusedApp1 *appData, u32 newState);

BOOL State_LoadApp(PoketchUnusedApp1 *appData);

BOOL State_UpdateApp(PoketchUnusedApp1 *appData);

BOOL State_UnloadApp(PoketchUnusedApp1 *appData);
