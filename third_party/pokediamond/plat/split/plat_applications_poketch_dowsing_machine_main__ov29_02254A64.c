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

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchDowsingMachine *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static void Free(PoketchDowsingMachine *appData);
static void Exit(void *appData);

static void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchDowsingMachine *appData, enum DowsingMachineState newState);
static BOOL State_LoadApp(PoketchDowsingMachine *appData);
static BOOL State_UpdateApp(PoketchDowsingMachine *appData);
static BOOL State_UnloadApp(PoketchDowsingMachine *appData);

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

BOOL CheckScreenTapped(PoketchDowsingMachine *appData, u32 *x, u32 *y)
{
    if (PoketechSystem_IsRunningTask(appData->poketchSys) == FALSE) {
        if (TouchScreen_GetTapState(x, y)) {
            if ((*x - 24 < 176) & (*y - 24 < 144)) {
                return TRUE;
            }
        }
    }

    return FALSE;
}

void FindNearbyHiddenItems(PoketchDowsingMachine *appData, int x, int y)
{
    static const fx32 sRangeDistances[] = {
        FX32_CONST(8),
        FX32_CONST(24),
        FX32_CONST(48),
    };
    HiddenItemTilePosition *hiddenItems = FieldSystem_GetNearbyHiddenItems(PoketchSystem_GetFieldSystem(appData->poketchSys), HEAP_ID_POKETCH_APP);
    DowsingMachineData *dowsingData = &appData->dowsingData;

    dowsingData->dowsingResult = DOWSING_RESULT_NO_ITEMS;
    dowsingData->touchX = x;
    dowsingData->touchY = y;
    dowsingData->itemCount = 0;

    if (hiddenItems) {
        int itemX, itemY;
        fx32 itemDistance;

        for (int i = 0; hiddenItems[i].range != 0xff; i++) {
            GetItemScreenPosition(hiddenItems[i].screenTileX, hiddenItems[i].screenTileZ, &itemX, &itemY);
            itemDistance = FX_Sqrt(((itemX - x) * (itemX - x) + (itemY - y) * (itemY - y)) << FX32_SHIFT);

            if (itemDistance <= sRangeDistances[hiddenItems[i].range]) {
                if (dowsingData->itemCount < MAX_DOWSING_ITEMS) {
                    dowsingData->itemPositions[dowsingData->itemCount].x = itemX;
                    dowsingData->itemPositions[dowsingData->itemCount].y = itemY;
                    dowsingData->itemPositions[dowsingData->itemCount].range = hiddenItems[i].range;
                    dowsingData->itemCount++;
                    dowsingData->dowsingResult = DOWSING_RESULT_NEARBY_ITEMS;
                }
            } else if (itemDistance <= sRangeDistances[NELEMS(sRangeDistances) - 1]) {
                if (dowsingData->dowsingResult == DOWSING_RESULT_NO_ITEMS) {
                    dowsingData->dowsingResult = DOWSING_RESULT_FAR_ITEMS;
                }
            }
        }

        Heap_Free(hiddenItems);
    }
}

void GetItemScreenPosition(int screenTileX, int screenTileZ, int *x, int *y);

BOOL State_UnloadApp(PoketchDowsingMachine *appData);
