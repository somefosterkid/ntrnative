#include "applications/poketch/kitchen_timer/graphics.h"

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

#define ANIM_HAND_RIGHT_UP     0
#define ANIM_HAND_RIGHT_DOWN   1
#define ANIM_HAND_LEFT_UP      2
#define ANIM_HAND_LEFT_DOWN    3
#define ANIM_ARROW_BUTTON      4
#define ANIM_START_BUTTON_UP   5
#define ANIM_START_BUTTON_DOWN 6
#define ANIM_STOP_BUTTON_UP    7
#define ANIM_STOP_BUTTON_DOWN  8
#define ANIM_RESET_BUTTON_UP   9
#define ANIM_RESET_BUTTON_DOWN 10

void SetupSprites(KitchenTimerGraphics *graphics, const KitchenTimerDisplay *timerData);
void UnloadSprites(KitchenTimerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_ResetTimer(SysTask *task, void *taskMan);
void Task_StartTimer(SysTask *task, void *taskMan);
void Task_UpdateButtons(SysTask *task, void *taskMan);
void Task_UpdateDigits(SysTask *task, void *taskMan);
void Task_BeatSnorlaxHands(SysTask *task, void *taskMan);
void Task_StopBeatingHands(SysTask *task, void *taskMan);

void UpdateStateButtonSprites(KitchenTimerGraphics *graphics, const KitchenTimerDisplay *timerData);
void UpdateDigitSprites(KitchenTimerGraphics *graphics, const KitchenTimerDisplay *timerData);
void HideTimeAdjustmentButtons(KitchenTimerGraphics *graphics, BOOL isHidden);

BOOL PoketchKitchenTimerGraphics_New(KitchenTimerGraphics **dest, const KitchenTimerDisplay *timerData, BgConfig *bgConfig);

void PoketchKitchenTimerGraphics_Free(KitchenTimerGraphics *graphics);

void SetupSprites(KitchenTimerGraphics *graphics, const KitchenTimerDisplay *timerData);

void UnloadSprites(KitchenTimerGraphics *graphics);

extern const PoketchTask sKitchenTimerTasks[9];

void PoketchKitchenTimerGraphics_StartTask(KitchenTimerGraphics *graphics, enum KitchenTimerGraphicsTask taskID);

BOOL PoketchKitchenTimerGraphics_TaskIsNotActive(KitchenTimerGraphics *graphics, enum KitchenTimerGraphicsTask taskID);

BOOL PoketchKitchenTimerGraphics_NoActiveTasks(KitchenTimerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan)
{
    KitchenTimerGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const KitchenTimerDisplay *timerData = PoketchTask_GetConstTaskData(taskMan);

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        graphics->stopBeatingHands = TRUE;
        PoketchTask_IncrementState(taskMan);
    case 1:
        if (PoketchKitchenTimerGraphics_TaskIsNotActive(graphics, KITCHEN_TIMER_GRAPHICS_BEAT_HANDS)) {
            Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
            EndTask(taskMan);
        }
    }
}

void Task_ResetTimer(SysTask *task, void *taskMan)
{
    KitchenTimerGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const KitchenTimerDisplay *timerData = PoketchTask_GetConstTaskData(taskMan);

    HideTimeAdjustmentButtons(graphics, FALSE);
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HAND_LEFT], ANIM_HAND_LEFT_UP);
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HAND_RIGHT], ANIM_HAND_RIGHT_UP);
    EndTask(taskMan);
}

void Task_StartTimer(SysTask *task, void *taskMan)
{
    KitchenTimerGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const KitchenTimerDisplay *timerData = PoketchTask_GetConstTaskData(taskMan);

    HideTimeAdjustmentButtons(graphics, TRUE);
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HAND_LEFT], ANIM_HAND_LEFT_DOWN);
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HAND_RIGHT], ANIM_HAND_RIGHT_DOWN);
    EndTask(taskMan);
}

void Task_UpdateButtons(SysTask *task, void *taskMan)
{
    KitchenTimerGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const KitchenTimerDisplay *timerData = PoketchTask_GetConstTaskData(taskMan);

    UpdateStateButtonSprites(graphics, timerData);
    EndTask(taskMan);
}

void Task_UpdateDigits(SysTask *task, void *taskMan)
{
    KitchenTimerGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const KitchenTimerDisplay *timerData = PoketchTask_GetConstTaskData(taskMan);

    UpdateDigitSprites(graphics, timerData);
    EndTask(taskMan);
}

void Task_BeatSnorlaxHands(SysTask *task, void *taskMan)
{
    KitchenTimerGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const KitchenTimerDisplay *timerData = PoketchTask_GetConstTaskData(taskMan);

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HAND_LEFT], ANIM_HAND_LEFT_UP);
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HAND_RIGHT], ANIM_HAND_RIGHT_UP);
        graphics->beatingHandTimer = 0;
        graphics->stopBeatingHands = FALSE;
        PoketchTask_IncrementState(taskMan);
    case 1:
        if (graphics->stopBeatingHands) {
            EndTask(taskMan);
            return;
        }

        if (++graphics->beatingHandTimer >= 8) {
            graphics->beatingHandPositions ^= 1;

            if (graphics->beatingHandPositions) {
                PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HAND_LEFT], ANIM_HAND_LEFT_UP);
                PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HAND_RIGHT], ANIM_HAND_RIGHT_DOWN);
            } else {
                PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HAND_LEFT], ANIM_HAND_LEFT_DOWN);
                PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HAND_RIGHT], ANIM_HAND_RIGHT_UP);
            }

            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_DENSI11_sseq);
            graphics->beatingHandTimer = 0;
        }
        break;
    }
}

void Task_StopBeatingHands(SysTask *task, void *taskMan)
{
    KitchenTimerGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const KitchenTimerDisplay *timerData = PoketchTask_GetConstTaskData(taskMan);

    switch (PoketchTask_GetState(taskMan)) {
    case 0:
        graphics->stopBeatingHands = TRUE;
        PoketchTask_IncrementState(taskMan);
    case 1:
        if (PoketchKitchenTimerGraphics_TaskIsNotActive(graphics, KITCHEN_TIMER_GRAPHICS_BEAT_HANDS)) {
            EndTask(taskMan);
        }

        break;
    }
}

void UpdateStateButtonSprites(KitchenTimerGraphics *graphics, const KitchenTimerDisplay *timerData)
{
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_START_BUTTON], timerData->buttonPressed[0] ? ANIM_START_BUTTON_DOWN : ANIM_START_BUTTON_UP);
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_STOP_BUTTON], timerData->buttonPressed[1] ? ANIM_STOP_BUTTON_DOWN : ANIM_STOP_BUTTON_UP);
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_RESET_BUTTON], timerData->buttonPressed[2] ? ANIM_RESET_BUTTON_DOWN : ANIM_RESET_BUTTON_UP);
}

void UpdateDigitSprites(KitchenTimerGraphics *graphics, const KitchenTimerDisplay *timerData)
{
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_MINUTES_TENS_DIGIT], timerData->minutesTensDigit);
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_MINUTES_ONES_DIGIT], timerData->minutesOnesDigit);
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_SECONDS_TENS_DIGIT], timerData->secondsTensDigit);
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_SECONDS_ONES_DIGIT], timerData->secondsOnesDigit);
}

void HideTimeAdjustmentButtons(KitchenTimerGraphics *graphics, BOOL isHidden)
{
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_MINUTES_TENS_UP], isHidden);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_MINUTES_ONES_UP], isHidden);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_SECONDS_TENS_UP], isHidden);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_SECONDS_ONES_UP], isHidden);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_MINUTES_TENS_DOWN], isHidden);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_MINUTES_ONES_DOWN], isHidden);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_SECONDS_TENS_DOWN], isHidden);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_SECONDS_ONES_DOWN], isHidden);
}

u32 PoketchKitchenTimerGraphics_GetBeatingHandsPosition(KitchenTimerGraphics *graphics)
{
    return graphics->beatingHandPositions;
}
