#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "struct_defs/special_encounter.h"

#include "applications/poketch/marking_map/graphics.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "inlines.h"
#include "poketch.h"
#include "special_encounter.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system_vars.h"
#include "vars_flags.h"

typedef struct {
    u8 state;
    u8 subState;
    u8 shouldExit;
    MarkingMapData mapData;
    MarkingMapGraphics *graphics;
    PoketchSystem *poketchSys;
    Poketch *poketch;
    Roamer *roamers[ROAMING_SLOT_MAX];
    u8 markerOrder[NUM_MARKING_MAP_ICONS];
    u8 roamerLookups;
} PoketchMarkingMap;

typedef BOOL (*StateFunc)(PoketchMarkingMap *);

enum MarkingMapState {
    STATE_LOAD_APP = 0,
    STATE_IDLE,
    STATE_MOVING_MARKER,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfi, u32 appID);
BOOL Init(PoketchMarkingMap *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchMarkingMap *appData);
void Exit(void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchMarkingMap *appData, enum MarkingMapState newState);
BOOL State_LoadApp(PoketchMarkingMap *appData);
BOOL State_Idle(PoketchMarkingMap *appData);
BOOL State_MovingMarker(PoketchMarkingMap *appData);
BOOL State_UnloadApp(PoketchMarkingMap *appData);

void UpdateMarkerPriorities(PoketchMarkingMap *appData, int activeMarker);
BOOL CheckPositionsUpdated(PoketchMarkingMap *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchMarkingMap *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchMarkingMap *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchMarkingMap *markingMap, enum MarkingMapState newState);

BOOL State_LoadApp(PoketchMarkingMap *appData);

BOOL State_Idle(PoketchMarkingMap *appData);

BOOL State_MovingMarker(PoketchMarkingMap *appData)
{

    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    appData->mapData.positionsUpdated = CheckPositionsUpdated(appData);

    u32 x, y;
    if (PoketchSystem_GetDisplayHeldCoords(&x, &y)) {
        appData->mapData.markers[appData->mapData.activeMarker].x = x;
        appData->mapData.markers[appData->mapData.activeMarker].y = y;
    } else {
        appData->mapData.markers[appData->mapData.activeMarker].isMoving = FALSE;
        ChangeState(appData, STATE_IDLE);
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchMarkingMap *appData);

void UpdateMarkerPriorities(PoketchMarkingMap *appData, int activeMarker);

BOOL CheckPositionsUpdated(PoketchMarkingMap *appData);
