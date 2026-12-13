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

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchUnusedApp1 *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchUnusedApp1 *appData);
static void Exit(void *appData);

void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchUnusedApp1 *appData, u32 newState);
static BOOL State_LoadApp(PoketchUnusedApp1 *appData);
static BOOL State_UpdateApp(PoketchUnusedApp1 *appData);
static BOOL State_UnloadApp(PoketchUnusedApp1 *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchUnusedApp1 *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchUnusedApp1 *appData);

void Task_Main(SysTask *task, void *appData)
{
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchUnusedApp1 *unusedApp = appData;

    if (unusedApp->state < NELEMS(stateFuncs)) {
        if (stateFuncs[unusedApp->state](unusedApp)) {
            Free(unusedApp);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(unusedApp->poketchSys);
        }
    }
}

void Exit(void *appData);

void ChangeState(PoketchUnusedApp1 *appData, u32 newState);

BOOL State_LoadApp(PoketchUnusedApp1 *appData);

BOOL State_UpdateApp(PoketchUnusedApp1 *appData);

BOOL State_UnloadApp(PoketchUnusedApp1 *appData);
