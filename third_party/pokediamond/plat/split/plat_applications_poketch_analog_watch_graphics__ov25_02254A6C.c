#include "applications/poketch/analog_watch/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void EndTask(PoketchTaskManager *graphics);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_UpdateTime(SysTask *task, void *taskMan);
void Task_UpdateBrightness(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_Empty(SysTask *task, void *taskMan);

BOOL SetupSprites(AnalogWatchGraphics *graphics);
void UpdateClockHandSprites(AnalogWatchGraphics *graphics);
void UnloadSprites(AnalogWatchGraphics *graphics);

BOOL PoketchAnalogWatch_New(AnalogWatchGraphics **dest, const AnalogWatchData *watchData, BgConfig *bgConfig)
{
    AnalogWatchGraphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(AnalogWatchGraphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, ANALOG_WATCH_TASK_SLOTS);

        graphics->watchData = watchData;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->animMan = PoketchGraphics_GetAnimationManager();

        if (SetupSprites(graphics) == FALSE) {
            Heap_Free(graphics);
            return FALSE;
        }

        graphics->emptyTask = SysTask_Start(Task_Empty, graphics, 3);
        *dest = graphics;

        return TRUE;
    }

    return FALSE;
}

void PoketchAnalogWatchGraphics_Free(AnalogWatchGraphics *graphics)
{
    if (graphics != NULL) {
        UnloadSprites(graphics);

        if (graphics->emptyTask) {
            SysTask_Done(graphics->emptyTask);
        }

        Heap_Free(graphics);
    }
}

void Task_Empty(SysTask *task, void *taskMan)
{
    return;
}

extern const PoketchTask sAnalogWatchTasks[5];

void PoketchAnalogWatchGraphics_StartTask(AnalogWatchGraphics *graphics, enum AnalogWatchGraphicsTask taskID)
{
    PoketchTask_Start(sAnalogWatchTasks, taskID, graphics, graphics->watchData, graphics->activeTasks, 2, HEAP_ID_POKETCH_APP);
}

BOOL PoketchAnalogWatchGraphics_TaskIsNotActive(AnalogWatchGraphics *graphics, enum AnalogWatchGraphicsTask taskID)
{
    return PoketchTask_TaskIsNotActive(graphics->activeTasks, taskID);
}

BOOL PoketchAnalogWatchGraphics_NoActiveTasks(AnalogWatchGraphics *graphics)
{
    return PoketchTask_NoActiveTasks(graphics->activeTasks);
}

void EndTask(PoketchTaskManager *taskMan)
{
    AnalogWatchGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    PoketchTask_EndTask(graphics->activeTasks, taskMan);
}

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_UpdateTime(SysTask *task, void *taskMan);

void Task_UpdateBrightness(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void UpdateClockHandSprites(AnalogWatchGraphics *graphics);

BOOL SetupSprites(AnalogWatchGraphics *graphics);

void UnloadSprites(AnalogWatchGraphics *graphics);
