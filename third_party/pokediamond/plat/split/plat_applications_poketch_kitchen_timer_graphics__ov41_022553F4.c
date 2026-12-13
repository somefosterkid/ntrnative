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

static void SetupSprites(KitchenTimerGraphics *graphics, const KitchenTimerDisplay *timerData);
static void UnloadSprites(KitchenTimerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_ResetTimer(SysTask *task, void *taskMan);
static void Task_StartTimer(SysTask *task, void *taskMan);
static void Task_UpdateButtons(SysTask *task, void *taskMan);
static void Task_UpdateDigits(SysTask *task, void *taskMan);
static void Task_BeatSnorlaxHands(SysTask *task, void *taskMan);
static void Task_StopBeatingHands(SysTask *task, void *taskMan);

static void UpdateStateButtonSprites(KitchenTimerGraphics *graphics, const KitchenTimerDisplay *timerData);
static void UpdateDigitSprites(KitchenTimerGraphics *graphics, const KitchenTimerDisplay *timerData);
static void HideTimeAdjustmentButtons(KitchenTimerGraphics *graphics, BOOL isHidden);

BOOL PoketchKitchenTimerGraphics_New(KitchenTimerGraphics **dest, const KitchenTimerDisplay *timerData, BgConfig *bgConfig);

void PoketchKitchenTimerGraphics_Free(KitchenTimerGraphics *graphics);

void SetupSprites(KitchenTimerGraphics *graphics, const KitchenTimerDisplay *timerData);

void UnloadSprites(KitchenTimerGraphics *graphics);

extern const PoketchTask sKitchenTimerTasks[9];

void PoketchKitchenTimerGraphics_StartTask(KitchenTimerGraphics *graphics, enum KitchenTimerGraphicsTask taskID);

BOOL PoketchKitchenTimerGraphics_TaskIsNotActive(KitchenTimerGraphics *graphics, enum KitchenTimerGraphicsTask taskID);

BOOL PoketchKitchenTimerGraphics_NoActiveTasks(KitchenTimerGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan)
{
    static const BgTemplate bgTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x7000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };
    KitchenTimerGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    Bg_InitFromTemplate(graphics->bgConfig, BG_LAYER_SUB_2, &bgTemplate, BG_TYPE_STATIC);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, kitchen_timer_bg_tiles_NCGR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__POKETCH, kitchen_timer_NSCR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, HEAP_ID_POKETCH_APP);

    PoketchGraphics_LoadActivePalette(0, 0);
    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);

    GXSDispCnt dispCnt = GXS_GetDispCnt();
    GXS_SetVisiblePlane(dispCnt.visiblePlane | GX_PLANEMASK_BG2);

    switch (graphics->timerData->handPositions) {
    case 2:
        PoketchKitchenTimerGraphics_StartTask(graphics, KITCHEN_TIMER_GRAPHICS_BEAT_HANDS);
        break;
    case 1:
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HAND_LEFT], ANIM_HAND_LEFT_DOWN);
        PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HAND_RIGHT], ANIM_HAND_RIGHT_DOWN);
        break;
    case 3:
        if (graphics->timerData->beatingHandPosition) {
            PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HAND_LEFT], ANIM_HAND_LEFT_UP);
            PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HAND_RIGHT], ANIM_HAND_RIGHT_DOWN);
        } else {
            PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HAND_LEFT], ANIM_HAND_LEFT_DOWN);
            PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_HAND_RIGHT], ANIM_HAND_RIGHT_UP);
        }

        break;
    }

    EndTask(taskMan);
}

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
