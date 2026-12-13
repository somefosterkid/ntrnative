#include "applications/poketch/pedometer/graphics.h"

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

void SetupSprites(PedometerGraphics *graphics, const PedometerData *pedometerData);
void UnloadSprites(PedometerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_UpdateButtonSprite(SysTask *task, void *taskMan);
void Task_UpdateValue(SysTask *task, void *taskMan);

void UpdateDigitSprites(PedometerGraphics *graphics, const PedometerData *pedometerData);

BOOL PoketchPedometerGraphics_New(PedometerGraphics **dest, const PedometerData *pedometerData, BgConfig *bgConfig);

void PoketchPedometerGraphics_Free(PedometerGraphics *graphics);

void SetupSprites(PedometerGraphics *graphics, const PedometerData *pedometerData);

void UnloadSprites(PedometerGraphics *graphics);

extern const PoketchTask sPedometerGraphicsTasks[5];

void PoketchPedometerGraphics_StartTask(PedometerGraphics *graphics, enum PedometerGraphicsTask taskID);

BOOL PoketchPedometerGraphics_TaskIsNotActive(PedometerGraphics *graphics, enum PedometerGraphicsTask taskID);

BOOL PoketchPedometerGraphics_NoActiveTasks(PedometerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan)
{
    PedometerGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}

void Task_UpdateButtonSprite(SysTask *task, void *taskMan)
{
    PedometerGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    switch (graphics->pedometerData->buttonPosition) {
    case PEDOMETER_BUTTON_PRESSED:
        PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_010_sseq);
        PoketchAnimation_UpdateAnimationIdx(graphics->buttonAnimation, 1);
        break;
    case PEDOMETER_BUTTON_UNPRESSED:
        PoketchAnimation_UpdateAnimationIdx(graphics->buttonAnimation, 0);
        break;
    }

    EndTask(taskMan);
}

void Task_UpdateValue(SysTask *task, void *taskMan)
{
    PedometerGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const PedometerData *pedometerData = PoketchTask_GetConstTaskData(taskMan);

    UpdateDigitSprites(graphics, pedometerData);
    EndTask(taskMan);
}

void UpdateDigitSprites(PedometerGraphics *graphics, const PedometerData *pedometerData)
{
    int i;
    u32 pedometerValue = pedometerData->steps;
    u32 divisor = 10000;

    for (i = 0; i < NUM_DIGITS; i++) {
        CP_SetDiv32_32(pedometerValue, divisor);
        pedometerValue = CP_GetDivResult32();
        PoketchAnimation_UpdateAnimationIdx(graphics->digitsAnimation[i], pedometerValue);
        pedometerValue = CP_GetDivRemainder32();
        divisor /= 10;
    }
}
