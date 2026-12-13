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
BOOL ov42_02254854(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

/* Platinum: Init */
BOOL ov42_0225489C(PoketchMarkingMapDP *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

/* Platinum: Free */
void ov42_022549CC(PoketchMarkingMapDP *appData);

/* Platinum: Task_Main */
void ov42_02254A04(SysTask *task, void *appData);

BOOL State_Idle(PoketchMarkingMapDP *appData);

/* Platinum: State_UnloadApp */
BOOL ov42_02254B80(PoketchMarkingMapDP *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchMarkingMapGraphics_StartTask(appData->graphics, 1);
        appData->subState++;
        break;
    case 1:
        if (PoketchMarkingMapGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

void UpdateMarkerPriorities(PoketchMarkingMapDP *appData, int activeMarker)
{
    if (appData->markerOrder[0] != activeMarker) {
        int i;

        for (i = 0; i < DP_NUM_MARKING_MAP_ICONS; i++) {
            if (appData->markerOrder[i] == activeMarker) {
                break;
            }
        }

        while (i) {
            appData->markerOrder[i] = appData->markerOrder[i - 1];
            i--;
        }

        appData->markerOrder[0] = activeMarker;

        for (i = 0; i < DP_NUM_MARKING_MAP_ICONS; i++) {
            int marker = appData->markerOrder[i];
            appData->mapData.markers[marker].priority = i;
        }
    }
}

BOOL CheckPositionsUpdated(PoketchMarkingMapDP *appData)
{
    BOOL updated = FALSE;

    if (PoketchSystem_IsPlayerMoving(appData->poketchSys)) {
        int x, y;
        PoketchMap_GetPlayerLocation(PoketchSystem_GetFieldSystem(appData->poketchSys), &x, &y);

        if ((x != appData->mapData.playerX) || (y != appData->mapData.playerY)) {
            appData->mapData.playerX = x;
            appData->mapData.playerY = y;
            updated = TRUE;
        }

        if (++appData->roamerLookups >= 5) {
            for (int i = 0; i < DP_MARKING_MAP_ROAMING_SLOTS; i++) {
                if (appData->mapData.roamerData[i].isActive == FALSE) {
                    appData->mapData.roamerData[i].isActive = Roamer_GetData(appData->roamers[i], ROAMER_DATA_ACTIVE);

                    if (appData->mapData.roamerData[i].isActive) {
                        updated = TRUE;
                    }
                }

                if (appData->mapData.roamerData[i].isActive) {
                    appData->mapData.roamerData[i].mapID = Roamer_GetData(appData->roamers[i], ROAMER_DATA_MAP_ID);
                    updated = TRUE;
                }
            }
        }
    }

    return updated;
}
