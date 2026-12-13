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

BOOL PoketchCounterGraphics_New(CounterGraphics **dest, const CounterData *counterData, BgConfig *bgConfig);

void PoketchCounterGraphics_Free(CounterGraphics *graphics);

void SetupSprites(CounterGraphics *graphics, const CounterData *counterData);

void UnloadSprites(CounterGraphics *graphics)
{
    PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->buttonAnimation);

    for (int i = 0; i < NUM_DIGITS; i++) {
        PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->digitsAnimation[i]);
    }

    PoketchAnimation_FreeSpriteData(&graphics->buttonSprites);
    PoketchAnimation_FreeSpriteData(&graphics->digitSprites);
}

extern const PoketchTask sCounterGraphicsTasks[5];

void PoketchCounterGraphics_StartTask(CounterGraphics *graphics, enum CounterGraphicsTask taskID)
{
    PoketchTask_Start(sCounterGraphicsTasks, taskID, graphics, graphics->counterData, graphics->activeTasks, 2, HEAP_ID_POKETCH_APP);
}

BOOL PoketchCounterGraphics_TaskIsNotActive(CounterGraphics *graphics, enum CounterGraphicsTask taskID)
{
    return PoketchTask_TaskIsNotActive(graphics->activeTasks, taskID);
}

BOOL PoketchCounterGraphics_NoActiveTasks(CounterGraphics *graphics)
{
    return PoketchTask_NoActiveTasks(graphics->activeTasks);
}

void EndTask(PoketchTaskManager *taskMan)
{
    CounterGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    PoketchTask_EndTask(graphics->activeTasks, taskMan);
}

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateButtonSprite(SysTask *task, void *taskMan);

void Task_UpdateValue(SysTask *task, void *taskMan);

void UpdateDigitSprites(CounterGraphics *graphics, const CounterData *counterData);
