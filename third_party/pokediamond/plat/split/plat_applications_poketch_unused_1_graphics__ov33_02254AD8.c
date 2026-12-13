#include "applications/poketch/unused/1/graphics.h"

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

BOOL PoketchUnusedApp1Graphics_New(UnusedApp1Graphics **dest, const Unused1Data *data, BgConfig *bgConfig);

void PoketchUnusedApp1Graphics_Free(UnusedApp1Graphics *graphics);

extern const PoketchTask sUnusedApp1Tasks[3];

void PoketchUnusedApp1Graphics_StartTask(UnusedApp1Graphics *graphics, u32 taskID);

BOOL PoketchUnusedApp1Graphics_TaskIsNotActive(UnusedApp1Graphics *graphics, u32 taskID);

BOOL PoketchUnusedApp1Graphics_NoActiveTasks(UnusedApp1Graphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan)
{
    UnusedApp1Graphics *graphics = PoketchTask_GetTaskData(taskMan);

    Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}
