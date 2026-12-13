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

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchBerrySearcher *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static void Free(PoketchBerrySearcher *appData);
static void Exit(void *appData);

static void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchBerrySearcher *appData, enum BerrySearcherState newState);
static BOOL State_LoadApp(PoketchBerrySearcher *appData);
static BOOL State_UpdateApp(PoketchBerrySearcher *appData);
static BOOL State_UnloadApp(PoketchBerrySearcher *appData);

int GetReadyBerryPatches(PoketchBerrySearcher *appData);
static BOOL CheckPlayerPositionUpdated(PoketchBerrySearcher *appData);
static void LoadHiddenLocationsState(PoketchBerrySearcher *appData, PoketchSystem *poketchSys);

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

int GetReadyBerryPatches(PoketchBerrySearcher *appData)
{
    BerryPatch *patches = MiscSaveBlock_GetBerryPatches(PoketchSystem_GetSaveData(appData->poketchSys));
    int i, readyPatches;

    for (i = 0, readyPatches = 0; i < NELEMS(sBerryPositions); i++) {
        if (BerryPatches_IsPatchGrowing(patches, i) == TRUE && BerryPatches_GetPatchGrowthStage(patches, i) == BERRY_GROWTH_STAGE_FRUIT) {
            appData->mapData.berries[readyPatches].x = sBerryPositions[i].x;
            appData->mapData.berries[readyPatches].y = sBerryPositions[i].y;

            while (i + 1 < NELEMS(sBerryPositions) && appData->mapData.berries[readyPatches].x == sBerryPositions[i + 1].x && appData->mapData.berries[readyPatches].y == sBerryPositions[i + 1].y) {
                i++;
            }

            if (++readyPatches >= MAX_MAP_BERRIES) {
                break;
            }
        }
    }

    return readyPatches;
}

BOOL CheckPlayerPositionUpdated(PoketchBerrySearcher *appData);

void LoadHiddenLocationsState(PoketchBerrySearcher *appData, PoketchSystem *poketchSys);
