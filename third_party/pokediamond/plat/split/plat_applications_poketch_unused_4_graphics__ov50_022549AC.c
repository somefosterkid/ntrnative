#include "applications/poketch/unused/4/graphics.h"

#include "constants/heap.h"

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

BOOL PoketchUnusedApp4Graphics_New(UnusedApp4Graphics **dest, const Unused4Data *data, BgConfig *bgConfig)
{
    UnusedApp4Graphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(UnusedApp4Graphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, 8);
        graphics->data = data;
        graphics->bgConfig = BgConfig_New(HEAP_ID_POKETCH_APP);

        if (graphics->bgConfig != NULL) {
            *dest = graphics;
            return TRUE;
        }
    }

    return FALSE;
}

void PoketchUnusedApp4Graphics_Free(UnusedApp4Graphics *graphics)
{
    if (graphics != NULL) {
        if (graphics->bgConfig != NULL) {
            Heap_Free(graphics->bgConfig);
        }

        Heap_Free(graphics);
    }
}

extern const PoketchTask sUnusedApp4Tasks[3];

void PoketchUnusedApp4Graphics_StartTask(UnusedApp4Graphics *graphics, u32 taskID)
{
    PoketchTask_Start(sUnusedApp4Tasks, taskID, graphics, graphics->data, graphics->activeTasks, 2, HEAP_ID_POKETCH_APP);
}

BOOL PoketchUnusedApp4Graphics_TaskIsNotActive(UnusedApp4Graphics *graphics, u32 taskID)
{
    return PoketchTask_TaskIsNotActive(graphics->activeTasks, taskID);
}

BOOL PoketchUnusedApp4Graphics_NoActiveTasks(UnusedApp4Graphics *graphics)
{
    return PoketchTask_NoActiveTasks(graphics->activeTasks);
}

void EndTask(PoketchTaskManager *taskMan)
{
    UnusedApp4Graphics *graphics = PoketchTask_GetTaskData(taskMan);

    PoketchTask_EndTask(graphics->activeTasks, taskMan);
}

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);
