#include <nitro.h>

#include "struct_defs/special_encounter.h"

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

#include "notwin/poketch_marking_map_dp.h"

typedef BOOL (*StateFunc)(PoketchMarkingMapDP *);

/* rodata stays in the overlay's asm */
extern const StateFunc ov42_022550CC[4];

BOOL ov42_0225489C(PoketchMarkingMapDP *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void ov42_022549CC(PoketchMarkingMapDP *appData);
void ov42_02254A04(SysTask *task, void *appData);
void ov42_02254A40(PoketchMarkingMapDP *markingMap, int newState);
void UpdateMarkerPriorities(PoketchMarkingMapDP *appData, int activeMarker);
BOOL CheckPositionsUpdated(PoketchMarkingMapDP *appData);

/* Platinum: New */
BOOL ov42_02254854(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchMarkingMapDP *markingMap = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchMarkingMapDP));

    if (markingMap != NULL) {
        if (ov42_0225489C(markingMap, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(ov42_02254A04, markingMap, 1) != NULL) {
                *appData = markingMap;
                return TRUE;
            }
        }

        Heap_Free(markingMap);
    }

    return FALSE;
}

/* Platinum: Init */
BOOL ov42_0225489C(PoketchMarkingMapDP *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    int i;

    appData->poketch = PoketchSystem_GetPoketchData(poketchSys);

    for (i = 0; i < DP_NUM_MARKING_MAP_ICONS; i++) {
        appData->mapData.markers[i].isMoving = TRUE;
        appData->mapData.markers[i].priority = i;
        Poketch_MapMarkerPos(appData->poketch, i, &appData->mapData.markers[i].x, &appData->mapData.markers[i].y);
        appData->mapData.markers[i].x += POKETCH_SCREEN_MIN_X;
        appData->mapData.markers[i].y += POKETCH_SCREEN_MIN_Y;
        appData->mapData.markers[i].isMoving = FALSE;
        appData->markerOrder[i] = i;
    }

    appData->mapData.activeMarker = 0;
    appData->mapData.markerMoving = FALSE;
    appData->mapData.positionsUpdated = FALSE;

    VarsFlags *varsFlags = SaveData_GetVarsFlags(PoketchSystem_GetSaveData(poketchSys));

    for (i = 0; i < DP_MARKING_MAP_HIDDEN_LOCS; i++) {
        appData->mapData.showHiddenLocation[i] = SystemVars_CheckHiddenLocation(varsFlags, i);
    }

    SpecialEncounter *speEnc = SaveData_GetSpecialEncounters(PoketchSystem_GetSaveData(poketchSys));

    for (i = 0; i < DP_MARKING_MAP_ROAMING_SLOTS; i++) {
        appData->roamers[i] = SpecialEncounter_GetRoamer(speEnc, i);
        appData->mapData.roamerData[i].isActive = Roamer_GetData(appData->roamers[i], ROAMER_DATA_ACTIVE);
        appData->roamerLookups = 0;
    }

    PoketchMap_GetPlayerLocation(PoketchSystem_GetFieldSystem(poketchSys), &appData->mapData.playerX, &appData->mapData.playerY);

    if (PoketchMarkingMapGraphics_New(&appData->graphics, &appData->mapData, bgConfig)) {
        appData->state = 0;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->poketchSys = poketchSys;
        return TRUE;
    }

    return FALSE;
}

/* Platinum: Free */
void ov42_022549CC(PoketchMarkingMapDP *appData)
{
    for (int i = 0; i < DP_NUM_MARKING_MAP_ICONS; i++) {
        Poketch_SetMapMarker(appData->poketch, i, appData->mapData.markers[i].x - POKETCH_SCREEN_MIN_X, appData->mapData.markers[i].y - POKETCH_SCREEN_MIN_Y);
    }

    PoketchMarkingMapGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

/* Platinum: Task_Main */
void ov42_02254A04(SysTask *task, void *appData)
{
    PoketchMarkingMapDP *markingMap = appData;

    if (markingMap->state < NELEMS(ov42_022550CC)) {
        if (ov42_022550CC[markingMap->state](markingMap)) {
            ov42_022549CC(markingMap);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(markingMap->poketchSys);
        }
    }
}

BOOL State_Idle(PoketchMarkingMapDP *appData);

/* Platinum: State_UnloadApp */
BOOL ov42_02254B80(PoketchMarkingMapDP *appData);

void UpdateMarkerPriorities(PoketchMarkingMapDP *appData, int activeMarker);

BOOL CheckPositionsUpdated(PoketchMarkingMapDP *appData);
