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

void UnloadSprites(CounterGraphics *graphics);

extern const PoketchTask sCounterGraphicsTasks[5];

void PoketchCounterGraphics_StartTask(CounterGraphics *graphics, enum CounterGraphicsTask taskID);

BOOL PoketchCounterGraphics_TaskIsNotActive(CounterGraphics *graphics, enum CounterGraphicsTask taskID);

BOOL PoketchCounterGraphics_NoActiveTasks(CounterGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan)
{
    CounterGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}

void Task_UpdateButtonSprite(SysTask *task, void *taskMan)
{
    CounterGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    switch (graphics->counterData->buttonPosition) {
    case COUNTER_BUTTON_PRESSED:
        PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_010_sseq);
        PoketchAnimation_UpdateAnimationIdx(graphics->buttonAnimation, 1);
        break;
    case COUNTER_BUTTON_UNPRESSED:
        PoketchAnimation_UpdateAnimationIdx(graphics->buttonAnimation, 0);
        break;
    }

    EndTask(taskMan);
}

void Task_UpdateValue(SysTask *task, void *taskMan)
{
    CounterGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const CounterData *counterData = PoketchTask_GetConstTaskData(taskMan);

    UpdateDigitSprites(graphics, counterData);
    EndTask(taskMan);
}

void UpdateDigitSprites(CounterGraphics *graphics, const CounterData *counterData)
{
    int i;
    u32 counterValue = counterData->value;
    u32 divisor = 1000;

    for (i = 0; i < NUM_DIGITS; i++) {
        CP_SetDiv32_32(counterValue, divisor);
        counterValue = CP_GetDivResult32();
        PoketchAnimation_UpdateAnimationIdx(graphics->digitsAnimation[i], counterValue);
        counterValue = CP_GetDivRemainder32();
        divisor /= 10;
    }
}
