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

BOOL PoketchUnusedApp3Graphics_New(UnusedApp3Graphics **dest, const Unused3Data *data, BgConfig *bgConfig)
{
    UnusedApp3Graphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(UnusedApp3Graphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, 8);

        graphics->data = data;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();

        if (graphics->bgConfig != NULL) {
            *dest = graphics;
            return TRUE;
        }
    }

    return FALSE;
}

void PoketchUnusedApp3Graphics_Free(UnusedApp3Graphics *graphics)
{
    if (graphics != NULL) {
        Heap_Free(graphics);
    }
}

extern const PoketchTask sUnusedApp3Tasks[3];

void PoketchUnusedApp3Graphics_StartTask(UnusedApp3Graphics *graphics, u32 taskID)
{
    PoketchTask_Start(sUnusedApp3Tasks, taskID, graphics, graphics->data, graphics->activeTasks, 2, HEAP_ID_POKETCH_APP);
}

BOOL PoketchUnusedApp3Graphics_TaskIsNotActive(UnusedApp3Graphics *graphics, u32 taskID)
{
    return PoketchTask_TaskIsNotActive(graphics->activeTasks, taskID);
}

BOOL PoketchUnusedApp3Graphics_NoActiveTasks(UnusedApp3Graphics *graphics)
{
    return PoketchTask_NoActiveTasks(graphics->activeTasks);
}

void EndTask(PoketchTaskManager *taskMan)
{
    UnusedApp3Graphics *graphics = PoketchTask_GetTaskData(taskMan);
    PoketchTask_EndTask(graphics->activeTasks, taskMan);
}

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);
