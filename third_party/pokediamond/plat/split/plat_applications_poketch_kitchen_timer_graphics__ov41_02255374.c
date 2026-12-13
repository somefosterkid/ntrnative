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

void UnloadSprites(KitchenTimerGraphics *graphics)
{
    for (int i = 0; i < NUM_SPRITES; i++) {
        if (graphics->sprites[i]) {
            PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->sprites[i]);
        }
    }

    PoketchAnimation_FreeSpriteData(&graphics->timerSpritesData);
    PoketchAnimation_FreeSpriteData(&graphics->digitSpritesData);
}

extern const PoketchTask sKitchenTimerTasks[9];

void PoketchKitchenTimerGraphics_StartTask(KitchenTimerGraphics *graphics, enum KitchenTimerGraphicsTask taskID)
{
    PoketchTask_Start(sKitchenTimerTasks, taskID, graphics, graphics->timerData, graphics->activeTasks, 2, HEAP_ID_POKETCH_APP);
}

BOOL PoketchKitchenTimerGraphics_TaskIsNotActive(KitchenTimerGraphics *graphics, enum KitchenTimerGraphicsTask taskID)
{
    return PoketchTask_TaskIsNotActive(graphics->activeTasks, taskID);
}

BOOL PoketchKitchenTimerGraphics_NoActiveTasks(KitchenTimerGraphics *graphics)
{
    return PoketchTask_NoActiveTasks(graphics->activeTasks);
}

void EndTask(PoketchTaskManager *taskMan)
{
    KitchenTimerGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    PoketchTask_EndTask(graphics->activeTasks, taskMan);
}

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

u32 PoketchKitchenTimerGraphics_GetBeatingHandsPosition(KitchenTimerGraphics *graphics);
