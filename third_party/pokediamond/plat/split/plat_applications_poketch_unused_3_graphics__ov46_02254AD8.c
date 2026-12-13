#include "applications/poketch/unused/3/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);

BOOL PoketchUnusedApp3Graphics_New(UnusedApp3Graphics **dest, const Unused3Data *data, BgConfig *bgConfig);

void PoketchUnusedApp3Graphics_Free(UnusedApp3Graphics *graphics);

extern const PoketchTask sUnusedApp3Tasks[3];

void PoketchUnusedApp3Graphics_StartTask(UnusedApp3Graphics *graphics, u32 taskID);

BOOL PoketchUnusedApp3Graphics_TaskIsNotActive(UnusedApp3Graphics *graphics, u32 taskID);

BOOL PoketchUnusedApp3Graphics_NoActiveTasks(UnusedApp3Graphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan)
{
    UnusedApp3Graphics *graphics = PoketchTask_GetTaskData(taskMan);

    Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}
