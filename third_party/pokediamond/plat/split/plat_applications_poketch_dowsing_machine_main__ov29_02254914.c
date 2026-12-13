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

void Exit(void *appData)
{
    ((PoketchDowsingMachine *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchDowsingMachine *appData, enum DowsingMachineState newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchDowsingMachine *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchDowsingMachineGraphics_StartTask(appData->graphics, DOWSING_MACHINE_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchDowsingMachineGraphics_TaskIsNotActive(appData->graphics, DOWSING_MACHINE_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE_LOOP);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchDowsingMachine *appData)
{
    u32 x, y;

    if (appData->shouldExit) {
        PoketchDowsingMachineGraphics_StopAllAnimations(appData->graphics);
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    switch (appData->subState) {
    case 0:
        if (CheckScreenTapped(appData, &x, &y)) {
            FindNearbyHiddenItems(appData, x, y);
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_009_sseq);
            PoketchDowsingMachineGraphics_StartTask(appData->graphics, DOWSING_MACHINE_GRAPHICS_START_PING);
            appData->subState = 1;
        }
        break;
    case 1:
        if (PoketchDowsingMachineGraphics_TaskIsNotActive(appData->graphics, DOWSING_MACHINE_GRAPHICS_START_PING)) {
            appData->subState = 0;
            break;
        }

        if ((PoketchSystem_IsPlayerMoving(appData->poketchSys) == TRUE) || PoketechSystem_IsRunningTask(appData->poketchSys)) {
            PoketchDowsingMachineGraphics_StopAllAnimations(appData->graphics);
            appData->subState = 2;
            break;
        }

        if (CheckScreenTapped(appData, &x, &y)) {
            FindNearbyHiddenItems(appData, x, y);
            PoketchDowsingMachineGraphics_StopAllAnimations(appData->graphics);
            appData->subState = 3;
            break;
        }
        break;
    case 2:
        if (PoketchDowsingMachineGraphics_TaskIsNotActive(appData->graphics, DOWSING_MACHINE_GRAPHICS_START_PING)) {
            appData->subState = 0;
        }
        break;
    case 3:
        if (PoketchDowsingMachineGraphics_TaskIsNotActive(appData->graphics, DOWSING_MACHINE_GRAPHICS_START_PING)) {
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_009_sseq);
            PoketchDowsingMachineGraphics_StartTask(appData->graphics, DOWSING_MACHINE_GRAPHICS_START_PING);
            appData->subState = 1;
        }
        break;
    }

    return FALSE;
}

BOOL CheckScreenTapped(PoketchDowsingMachine *appData, u32 *x, u32 *y);

void FindNearbyHiddenItems(PoketchDowsingMachine *appData, int x, int y);

void GetItemScreenPosition(int screenTileX, int screenTileZ, int *x, int *y);

BOOL State_UnloadApp(PoketchDowsingMachine *appData);
