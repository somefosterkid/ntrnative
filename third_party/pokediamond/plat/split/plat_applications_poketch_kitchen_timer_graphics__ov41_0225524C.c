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

BOOL PoketchKitchenTimerGraphics_New(KitchenTimerGraphics **dest, const KitchenTimerDisplay *timerData, BgConfig *bgConfig)
{
    KitchenTimerGraphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(KitchenTimerGraphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, KITCHEN_TIMER_TASK_SLOTS);

        graphics->timerData = timerData;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->animMan = PoketchGraphics_GetAnimationManager();

        SetupSprites(graphics, timerData);

        if (graphics->bgConfig != NULL) {
            *dest = graphics;
            return TRUE;
        }
    }

    return FALSE;
}

void PoketchKitchenTimerGraphics_Free(KitchenTimerGraphics *graphics)
{
    if (graphics != NULL) {
        UnloadSprites(graphics);
        Heap_Free(graphics);
    }
}

void SetupSprites(KitchenTimerGraphics *graphics, const KitchenTimerDisplay *timerData);

void UnloadSprites(KitchenTimerGraphics *graphics);

extern const PoketchTask sKitchenTimerTasks[9];

void PoketchKitchenTimerGraphics_StartTask(KitchenTimerGraphics *graphics, enum KitchenTimerGraphicsTask taskID);

BOOL PoketchKitchenTimerGraphics_TaskIsNotActive(KitchenTimerGraphics *graphics, enum KitchenTimerGraphicsTask taskID);

BOOL PoketchKitchenTimerGraphics_NoActiveTasks(KitchenTimerGraphics *graphics);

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

u32 PoketchKitchenTimerGraphics_GetBeatingHandsPosition(KitchenTimerGraphics *graphics);
