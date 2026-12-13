#include "applications/poketch/marking_map/graphics.h"

#include <nitro.h>

#include "generated/hidden_locations.h"
#include "generated/roaming_slots.h"

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_map.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sys_task.h"

#include "res/graphics/poketch/poketch.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define ANIMATION_INDEX_CURSOR          0
#define ANIMATION_INDEX_MARKER          1
#define ANIMATION_INDEX_MARKER_BIG      8
#define ANIMATION_INDEX_HIDDEN_LOCATION 14
#define ANIMATION_INDEX_ROAMER          18

void SetupSprites(MarkingMapGraphics *graphics, const MarkingMapData *mapData);
void UnloadSprites(MarkingMapGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_UpdateMap(SysTask *task, void *taskData);

BOOL PoketchMarkingMapGraphics_New(MarkingMapGraphics **dest, const MarkingMapData *mapData, BgConfig *bgConfig);

void PoketchMarkingMapGraphics_Free(MarkingMapGraphics *graphics);

void SetupSprites(MarkingMapGraphics *graphics, const MarkingMapData *mapData);

void UnloadSprites(MarkingMapGraphics *graphics);

extern const PoketchTask sMarkingMapTasks[3];

void PoketchMarkingMapGraphics_StartTask(MarkingMapGraphics *graphics, enum MarkingMapGraphicsTask taskID)
{
    PoketchTask_Start(sMarkingMapTasks, taskID, graphics, graphics->mapData, graphics->activeTasks, 2, HEAP_ID_POKETCH_APP);
}

BOOL PoketchMarkingMapGraphics_TaskIsNotActive(MarkingMapGraphics *graphics, enum MarkingMapGraphicsTask taskID)
{
    return PoketchTask_TaskIsNotActive(graphics->activeTasks, taskID);
}

BOOL PoketchMarkingMapGraphics_NoActiveTasks(MarkingMapGraphics *graphics)
{
    return PoketchTask_NoActiveTasks(graphics->activeTasks);
}

void EndTask(PoketchTaskManager *taskMan)
{
    MarkingMapGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    PoketchTask_EndTask(graphics->activeTasks, taskMan);
}

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateMap(SysTask *task, void *taskData);
