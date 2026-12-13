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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchDowsingMachine *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchDowsingMachine *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchDowsingMachine *appData, enum DowsingMachineState newState);

BOOL State_LoadApp(PoketchDowsingMachine *appData);

BOOL State_UpdateApp(PoketchDowsingMachine *appData);

BOOL CheckScreenTapped(PoketchDowsingMachine *appData, u32 *x, u32 *y);

void FindNearbyHiddenItems(PoketchDowsingMachine *appData, int x, int y);

void GetItemScreenPosition(int screenTileX, int screenTileZ, int *x, int *y)
{
    screenTileX -= 7;
    screenTileZ -= 7;

    *x = 112 + (screenTileX * 11);
    *y = 101 + (screenTileZ * 11);
}

BOOL State_UnloadApp(PoketchDowsingMachine *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchDowsingMachineGraphics_StartTask(appData->graphics, DOWSING_MACHINE_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchDowsingMachineGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
