#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "heap.h"
#include "sys_task.h"

#include "notwin/poketch_marking_map_dp.h"

/* Platinum: SetupSprites */
void ov42_02254D04(MarkingMapGraphicsDP *graphics, const MarkingMapDataDP *mapData);

BOOL PoketchMarkingMapGraphics_New(MarkingMapGraphicsDP **dest, const MarkingMapDataDP *mapData, BgConfig *bgConfig)
{
    MarkingMapGraphicsDP *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(MarkingMapGraphicsDP));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, DP_MARKING_MAP_TASK_SLOTS);

        graphics->mapData = mapData;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->animMan = PoketchGraphics_GetAnimationManager();

        ov42_02254D04(graphics, mapData);

        *dest = graphics;
        return TRUE;
    }

    return FALSE;
}
