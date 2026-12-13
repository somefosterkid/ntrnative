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
static void UnloadSprites(KitchenTimerGraphics *graphics);

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_ResetTimer(SysTask *task, void *taskMan);
static void Task_StartTimer(SysTask *task, void *taskMan);
static void Task_UpdateButtons(SysTask *task, void *taskMan);
static void Task_UpdateDigits(SysTask *task, void *taskMan);
static void Task_BeatSnorlaxHands(SysTask *task, void *taskMan);
static void Task_StopBeatingHands(SysTask *task, void *taskMan);

void UpdateStateButtonSprites(KitchenTimerGraphics *graphics, const KitchenTimerDisplay *timerData);
void UpdateDigitSprites(KitchenTimerGraphics *graphics, const KitchenTimerDisplay *timerData);
void HideTimeAdjustmentButtons(KitchenTimerGraphics *graphics, BOOL isHidden);

BOOL PoketchKitchenTimerGraphics_New(KitchenTimerGraphics **dest, const KitchenTimerDisplay *timerData, BgConfig *bgConfig);

void PoketchKitchenTimerGraphics_Free(KitchenTimerGraphics *graphics);

void SetupSprites(KitchenTimerGraphics *graphics, const KitchenTimerDisplay *timerData)
{
    static const PoketchAnimation_AnimationData animData[] = {
        [SPRITE_HAND_LEFT] = {
            .translation = { FX32_CONST(48), FX32_CONST(56) },
            .animIdx = ANIM_HAND_LEFT_UP,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 1,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_HAND_RIGHT] = {
            .translation = { FX32_CONST(176), FX32_CONST(56) },
            .animIdx = ANIM_HAND_RIGHT_UP,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 1,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_START_BUTTON] = {
            .translation = { FX32_CONST(48), FX32_CONST(160) },
            .animIdx = ANIM_START_BUTTON_UP,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_STOP_BUTTON] = {
            .translation = { FX32_CONST(112), FX32_CONST(160) },
            .animIdx = ANIM_STOP_BUTTON_UP,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_RESET_BUTTON] = {
            .translation = { FX32_CONST(176), FX32_CONST(160) },
            .animIdx = ANIM_RESET_BUTTON_UP,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_MINUTES_TENS_UP] = {
            .translation = { FX32_CONST(80), FX32_CONST(88) },
            .animIdx = ANIM_ARROW_BUTTON,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_MINUTES_ONES_UP] = {
            .translation = { FX32_CONST(96), FX32_CONST(88) },
            .animIdx = ANIM_ARROW_BUTTON,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_SECONDS_TENS_UP] = {
            .translation = { FX32_CONST(128), FX32_CONST(88) },
            .animIdx = ANIM_ARROW_BUTTON,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_SECONDS_ONES_UP] = {
            .translation = { FX32_CONST(144), FX32_CONST(88) },
            .animIdx = ANIM_ARROW_BUTTON,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_MINUTES_TENS_DOWN] = {
            .translation = { FX32_CONST(80), FX32_CONST(136) },
            .animIdx = ANIM_ARROW_BUTTON,
            .flip = NNS_G2D_RENDERERFLIP_V,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_MINUTES_ONES_DOWN] = {
            .translation = { FX32_CONST(96), FX32_CONST(136) },
            .animIdx = ANIM_ARROW_BUTTON,
            .flip = NNS_G2D_RENDERERFLIP_V,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_SECONDS_TENS_DOWN] = {
            .translation = { FX32_CONST(128), FX32_CONST(136) },
            .animIdx = ANIM_ARROW_BUTTON,
            .flip = NNS_G2D_RENDERERFLIP_V,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_SECONDS_ONES_DOWN] = {
            .translation = { FX32_CONST(144), FX32_CONST(136) },
            .animIdx = ANIM_ARROW_BUTTON,
            .flip = NNS_G2D_RENDERERFLIP_V,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_MINUTES_TENS_DIGIT] = {
            .translation = { FX32_CONST(80), FX32_CONST(112) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_MINUTES_ONES_DIGIT] = {
            .translation = { FX32_CONST(96), FX32_CONST(112) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_SECONDS_TENS_DIGIT] = {
            .translation = { FX32_CONST(128), FX32_CONST(112) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
        [SPRITE_SECONDS_ONES_DIGIT] = {
            .translation = { FX32_CONST(144), FX32_CONST(112) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = FALSE,
        },
    };

    Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, digits_NCGR_lz, DS_SCREEN_SUB, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, kitchen_timer_NCGR_lz, DS_SCREEN_SUB, POKETCH_DIGITS_NCGR_NUM_TILES * TILE_SIZE_4BPP, 0, TRUE, HEAP_ID_POKETCH_APP);

    PoketchAnimation_LoadSpriteFromNARC(&graphics->timerSpritesData, NARC_INDEX_GRAPHIC__POKETCH, kitchen_timer_cell_NCER_lz, kitchen_timer_anim_NANR_lz, HEAP_ID_POKETCH_APP);
    PoketchAnimation_LoadSpriteFromNARC(&graphics->digitSpritesData, NARC_INDEX_GRAPHIC__POKETCH, digits_cell_NCER_lz, digits_anim_NANR_lz, HEAP_ID_POKETCH_APP);

    for (int i = 0; i < NUM_SPRITES; i++) {
        if (i >= SPRITE_MINUTES_TENS_DIGIT && i <= SPRITE_SECONDS_ONES_DIGIT) {
            graphics->sprites[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData[i], &graphics->digitSpritesData);
        } else {
            graphics->sprites[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData[i], &graphics->timerSpritesData);
            PoketchAnimation_SetSpriteCharNo(graphics->sprites[i], POKETCH_DIGITS_NCGR_NUM_TILES);
        }
    }

    UpdateStateButtonSprites(graphics, timerData);
    UpdateDigitSprites(graphics, timerData);
    HideTimeAdjustmentButtons(graphics, !timerData->editingActive);

    graphics->beatingHandPositions = 0;
}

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
