#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/berry_searcher/graphics.h"
#include "applications/poketch/poketch_system.h"

#include "berry_patches.h"
#include "bg_window.h"
#include "heap.h"
#include "inlines.h"
#include "savedata_misc.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system_vars.h"
#include "vars_flags.h"

static const struct {
    u8 x;
    u8 y;
} sBerryPositions[] = {
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 }
};

typedef struct PoketchBerrySearcher {
    u8 state;
    u8 subState;
    u8 shouldExit;
    BerrySearcherData mapData;
    BerrySearcherGraphics *graphics;
    PoketchSystem *poketchSys;
} PoketchBerrySearcher;

typedef BOOL (*StateFunc)(PoketchBerrySearcher *);

enum BerrySearcherState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchBerrySearcher *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchBerrySearcher *appData);
void Exit(void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchBerrySearcher *appData, enum BerrySearcherState newState);
BOOL State_LoadApp(PoketchBerrySearcher *appData);
BOOL State_UpdateApp(PoketchBerrySearcher *appData);
BOOL State_UnloadApp(PoketchBerrySearcher *appData);

int GetReadyBerryPatches(PoketchBerrySearcher *appData);
BOOL CheckPlayerPositionUpdated(PoketchBerrySearcher *appData);
void LoadHiddenLocationsState(PoketchBerrySearcher *appData, PoketchSystem *poketchSys);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchBerrySearcher *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchBerrySearcher *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchBerrySearcher *appData, enum BerrySearcherState newState);

BOOL State_LoadApp(PoketchBerrySearcher *appData);

BOOL State_UpdateApp(PoketchBerrySearcher *appData);

BOOL State_UnloadApp(PoketchBerrySearcher *appData);

int GetReadyBerryPatches(PoketchBerrySearcher *appData);

BOOL CheckPlayerPositionUpdated(PoketchBerrySearcher *appData)
{
    BOOL updated = FALSE;

    if (PoketchSystem_IsPlayerMoving(appData->poketchSys)) {
        int x, y;

        PoketchMap_GetPlayerLocation(PoketchSystem_GetFieldSystem(appData->poketchSys), &x, &y);

        if (x != appData->mapData.playerX || y != appData->mapData.playerY) {
            appData->mapData.playerX = x;
            appData->mapData.playerY = y;
            updated = TRUE;
        }
    }

    return updated;
}

void LoadHiddenLocationsState(PoketchBerrySearcher *appData, PoketchSystem *poketchSys)
{
    VarsFlags *varsFlags = SaveData_GetVarsFlags(PoketchSystem_GetSaveData(poketchSys));

    for (int i = 0; i < HIDDEN_LOCATION_MAX; i++) {
        appData->mapData.showHiddenLocations[i] = SystemVars_CheckHiddenLocation(varsFlags, i);
    }
}
