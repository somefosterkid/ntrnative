#include "applications/poketch/berry_searcher/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_map.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"

#include "res/graphics/poketch/poketch.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define ANIM_INDEX_CURSOR          0
#define ANIM_INDEX_BERRY           7
#define ANIM_INDEX_HIDDEN_LOCATION 14

void AddMapLegend(BerrySearcherGraphics *graphics, u32 tileOffset);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_RefreshMap(SysTask *task, void *taskMan);
void Task_UpdatePlayerPosition(SysTask *task, void *taskData);

void SetupSprites(BerrySearcherGraphics *graphics);
void UnloadSprites(BerrySearcherGraphics *graphics);
void SetBerryPositions(BerrySearcherGraphics *graphics);

BOOL PoketchBerrySearcherGraphics_New(BerrySearcherGraphics **dest, const BerrySearcherData *mapData, BgConfig *bgConfig)
{
    BerrySearcherGraphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(BerrySearcherGraphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, BERRY_SEARCHER_TASK_SLOTS);
        graphics->mapData = mapData;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->animMan = PoketchGraphics_GetAnimationManager();
        graphics->unused = mapData->unused;
        *dest = graphics;
        return TRUE;
    }

    return FALSE;
}

void PoketchBerrySearcherGraphics_Free(BerrySearcherGraphics *graphics)
{
    if (graphics != NULL) {
        Heap_Free(graphics);
    }
}

extern const PoketchTask sBerrySearcherTasks[4];

void PoketchBerrySearcherGraphics_StartTask(BerrySearcherGraphics *graphics, enum BerrySearcherGraphicsTask taskID)
{
    PoketchTask_Start(sBerrySearcherTasks, taskID, graphics, graphics->mapData, graphics->activeTasks, 2, HEAP_ID_POKETCH_APP);
}

BOOL PoketchBerrySearcherGraphics_TaskIsNotActive(BerrySearcherGraphics *graphics, enum BerrySearcherGraphicsTask taskID)
{
    return PoketchTask_TaskIsNotActive(graphics->activeTasks, taskID);
}

BOOL PoketchBerrySearcherGraphics_NoActiveTasks(BerrySearcherGraphics *graphics)
{
    return PoketchTask_NoActiveTasks(graphics->activeTasks);
}

void EndTask(PoketchTaskManager *taskMan)
{
    BerrySearcherGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    PoketchTask_EndTask(graphics->activeTasks, taskMan);
}

void Task_DrawBackground(SysTask *task, void *taskMan);

void AddMapLegend(BerrySearcherGraphics *graphics, u32 tileOffset);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_RefreshMap(SysTask *task, void *taskMan);

void SetupSprites(BerrySearcherGraphics *graphics);

void SetBerryPositions(BerrySearcherGraphics *graphics);

void UnloadSprites(BerrySearcherGraphics *graphics);

void Task_UpdatePlayerPosition(SysTask *task, void *taskData);
