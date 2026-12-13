#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/dowsing_machine/graphics.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "script_manager.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

#include "res/sound/pl_sound_data.naix"

#define DOWSING_RESULT_NO_ITEMS     0
#define DOWSING_RESULT_FAR_ITEMS    1
#define DOWSING_RESULT_NEARBY_ITEMS 2

typedef struct PoketchDowsingMachine {
    u8 state;
    u8 subState;
    u8 shouldExit;
    DowsingMachineData dowsingData;
    DowsingMachineGraphics *graphics;
    PoketchSystem *poketchSys;
    void *unused;
} PoketchDowsingMachine;

typedef BOOL (*StateFunc)(PoketchDowsingMachine *);

enum DowsingMachineState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchDowsingMachine *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchDowsingMachine *appData);
void Exit(void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchDowsingMachine *appData, enum DowsingMachineState newState);
BOOL State_LoadApp(PoketchDowsingMachine *appData);
BOOL State_UpdateApp(PoketchDowsingMachine *appData);
BOOL State_UnloadApp(PoketchDowsingMachine *appData);

BOOL CheckScreenTapped(PoketchDowsingMachine *appData, u32 *x, u32 *y);
void FindNearbyHiddenItems(PoketchDowsingMachine *appData, int x, int y);
void GetItemScreenPosition(int screenTileX, int screenTileZ, int *x, int *y);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchDowsingMachine *dowsingMachine = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchDowsingMachine));

    if (dowsingMachine != NULL) {
        if (Init(dowsingMachine, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, dowsingMachine, 1) != NULL) {
                *appData = dowsingMachine;
                return TRUE;
            }
        }

        Heap_Free(dowsingMachine);
    }

    return FALSE;
}

BOOL Init(PoketchDowsingMachine *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    if (PoketchDowsingMachineGraphics_New(&appData->graphics, &appData->dowsingData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->unused = NULL;
        appData->poketchSys = poketchSys;

        return TRUE;
    }

    return FALSE;
}

void Free(PoketchDowsingMachine *appData)
{
    if (appData->unused) {
        Heap_Free(appData->unused);
    }

    PoketchDowsingMachineGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchDowsingMachine *appData, enum DowsingMachineState newState);

BOOL State_LoadApp(PoketchDowsingMachine *appData);

BOOL State_UpdateApp(PoketchDowsingMachine *appData);

BOOL CheckScreenTapped(PoketchDowsingMachine *appData, u32 *x, u32 *y);

void FindNearbyHiddenItems(PoketchDowsingMachine *appData, int x, int y);

void GetItemScreenPosition(int screenTileX, int screenTileZ, int *x, int *y);

BOOL State_UnloadApp(PoketchDowsingMachine *appData);
