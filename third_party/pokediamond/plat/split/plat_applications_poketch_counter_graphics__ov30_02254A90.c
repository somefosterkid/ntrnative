#include "applications/poketch/counter/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "res/sound/pl_sound_data.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void SetupSprites(CounterGraphics *graphics, const CounterData *counterData);
void UnloadSprites(CounterGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_UpdateButtonSprite(SysTask *task, void *taskMan);
void Task_UpdateValue(SysTask *task, void *taskMan);

void UpdateDigitSprites(CounterGraphics *graphics, const CounterData *counterData);

BOOL PoketchCounterGraphics_New(CounterGraphics **dest, const CounterData *counterData, BgConfig *bgConfig)
{
    CounterGraphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(CounterGraphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, COUNTER_TASK_SLOTS);
        graphics->counterData = counterData;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->animMan = PoketchGraphics_GetAnimationManager();

        SetupSprites(graphics, counterData);

        *dest = graphics;

        return TRUE;
    }

    return FALSE;
}

void PoketchCounterGraphics_Free(CounterGraphics *graphics)
{
    if (graphics != NULL) {
        UnloadSprites(graphics);
        Heap_Free(graphics);
    }
}

void SetupSprites(CounterGraphics *graphics, const CounterData *counterData);

void UnloadSprites(CounterGraphics *graphics);

extern const PoketchTask sCounterGraphicsTasks[5];

void PoketchCounterGraphics_StartTask(CounterGraphics *graphics, enum CounterGraphicsTask taskID);

BOOL PoketchCounterGraphics_TaskIsNotActive(CounterGraphics *graphics, enum CounterGraphicsTask taskID);

BOOL PoketchCounterGraphics_NoActiveTasks(CounterGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateButtonSprite(SysTask *task, void *taskMan);

void Task_UpdateValue(SysTask *task, void *taskMan);

void UpdateDigitSprites(CounterGraphics *graphics, const CounterData *counterData);
