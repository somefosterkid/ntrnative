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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchUnusedApp4 *unusedApp = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchUnusedApp4));

    if (unusedApp != NULL) {
        if (Init(unusedApp, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, unusedApp, 1) != NULL) {
                *appData = unusedApp;
                unusedApp->data.appID = appID;
                return TRUE;
            }
        }

        Heap_Free(unusedApp);
    }

    return FALSE;
}

BOOL Init(PoketchUnusedApp4 *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    if (PoketchUnusedApp4Graphics_New(&appData->graphics, &appData->data, bgConfig)) {
        appData->state = 0;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->poketchSys = poketchSys;

        return TRUE;
    }

    return FALSE;
}

void Free(PoketchUnusedApp4 *appData)
{
    PoketchUnusedApp4Graphics_Free(appData->graphics);
    Heap_Free(appData);
}

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchUnusedApp4 *appData, u32 newState);

BOOL State_LoadApp(PoketchUnusedApp4 *appData);

BOOL State_UpdateApp(PoketchUnusedApp4 *appData);

BOOL State_UnloadApp(PoketchUnusedApp4 *appData);
