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

void Exit(void *appData)
{
    ((PoketchBerrySearcher *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchBerrySearcher *appData, enum BerrySearcherState newState)
{
    if (!appData->shouldExit) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchBerrySearcher *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchBerrySearcherGraphics_StartTask(appData->graphics, BERRY_SEARCHER_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchBerrySearcherGraphics_TaskIsNotActive(appData->graphics, BERRY_SEARCHER_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE_LOOP);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchBerrySearcher *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    appData->mapData.playerPosUpdated = CheckPlayerPositionUpdated(appData);

    if (PoketchBerrySearcherGraphics_TaskIsNotActive(appData->graphics, BERRY_SEARCHER_GRAPHICS_REFRESH)) {
        u32 x, y;

        if (PoketchSystem_GetDisplayTappedCoords(&x, &y)) {
            if ((x - POKETCH_SCREEN_MIN_X < 192) & (y - POKETCH_SCREEN_MIN_Y < 192)) {
                appData->mapData.berryCount = GetReadyBerryPatches(appData);
                PoketchBerrySearcherGraphics_StartTask(appData->graphics, BERRY_SEARCHER_GRAPHICS_REFRESH);
            }
        }
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchBerrySearcher *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchBerrySearcherGraphics_StartTask(appData->graphics, BERRY_SEARCHER_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchBerrySearcherGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

int GetReadyBerryPatches(PoketchBerrySearcher *appData);

BOOL CheckPlayerPositionUpdated(PoketchBerrySearcher *appData);

void LoadHiddenLocationsState(PoketchBerrySearcher *appData, PoketchSystem *poketchSys);
