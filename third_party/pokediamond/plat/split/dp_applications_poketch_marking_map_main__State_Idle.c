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

BOOL State_Idle(PoketchMarkingMapDP *appData)
{
    if (appData->shouldExit) {
        ov42_02254A40(appData, 3);
        return FALSE;
    }

    appData->mapData.positionsUpdated = CheckPositionsUpdated(appData);
    appData->mapData.markerMoving = FALSE;

    u32 x, y;
    if (PoketchSystem_GetDisplayTappedCoords(&x, &y)) {
        for (int i = 0; i < DP_NUM_MARKING_MAP_ICONS; i++) {
            int marker = appData->markerOrder[i];
            int distX = appData->mapData.markers[marker].x - x;

            if ((distX >= -8) && (distX <= 8)) {
                int distY = appData->mapData.markers[marker].y - y;

                if ((distY >= -8) && (distY <= 8)) {
                    UpdateMarkerPriorities(appData, marker);
                    appData->mapData.markers[marker].x = x;
                    appData->mapData.markers[marker].y = y;
                    appData->mapData.markers[marker].isMoving = TRUE;
                    appData->mapData.activeMarker = marker;
                    appData->mapData.markerMoving = TRUE;
                    ov42_02254A40(appData, 2);
                    break;
                }
            }
        }
    }

    return FALSE;
}

/* Platinum: State_UnloadApp */
BOOL ov42_02254B80(PoketchMarkingMapDP *appData);

void UpdateMarkerPriorities(PoketchMarkingMapDP *appData, int activeMarker);

BOOL CheckPositionsUpdated(PoketchMarkingMapDP *appData);
