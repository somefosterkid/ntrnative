#include "applications/poketch/poketch_graphics.h"

#include <nitro.h>
#include <string.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "palette.h"
#include "poketch.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

/*
The poketch palette file contains 16 pallets of 16 colors each.
These are grouped into 8 themes, with each theme containing 2 palettes.
*/
#define NUM_PALETTES                   16
#define NUM_PALETTES_PER_POKETCH_THEME 2
#define NUM_POKETCH_THEMES             (NUM_PALETTES / NUM_PALETTES_PER_POKETCH_THEME)
#define SLOTS_PER_POKETCH_THEME        (SLOTS_PER_PALETTE * NUM_PALETTES_PER_POKETCH_THEME)
#define BACKLIGHT_PALETTE_SLOT_OFFSET  (SLOTS_PER_PALETTE)

#define NUM_TASK_SLOTS 8

#define BUTTON_TILEMAP_WIDTH  4
#define BUTTON_TILEMAP_HEIGHT 11
#define BUTTON_TILEMAP_SIZE   (BUTTON_TILEMAP_WIDTH * BUTTON_TILEMAP_HEIGHT)

#define TENS_DIGIT_IDX 0
#define ONES_DIGIT_IDX 1

#define GENERATE_UP_BUTTON_SPRITE(__dst, __value)   ov20_02252E5C((__dst), 64 + (__value), 4, 6)
#define GENERATE_DOWN_BUTTON_SPRITE(__dst, __value) ov20_02252E5C((__dst), 64 + (__value), 2, 4)

typedef struct PoketchGraphics_AppCounterAnimationData {
    BOOL animationLoaded;
    PoketchAnimation_AnimationManager *animMan;
    PoketchAnimation_SpriteData spriteData;
    PoketchAnimation_AnimatedSpriteData *animatedDigits[2];
} PoketchGraphics_AppCounterAnimationData;

struct PoketchGraphics_TaskData {
    const PoketchGraphics_ConstTaskData *constTaskData;
    u32 activeTasks[POKETCH_TASK_SLOT_BASE + NUM_TASK_SLOTS];
    u16 tilemapBtnPressed[BUTTON_TILEMAP_SIZE];
    u16 tilemapBtnHalfPressed[BUTTON_TILEMAP_SIZE];
    u16 tilemapBtn[BUTTON_TILEMAP_SIZE];
    NNSG2dOamManagerInstance unused;
    NNSG2dOamManagerInstance *oamMan;
    PoketchAnimation_AnimationManager *animMan;
    SysTask *task;
    PoketchGraphics_AppCounterAnimationData appCounterAnim;
    BgConfig *bgConfig;
    PoketchSystem *poketchSys;
    u16 poketchPalettes[NUM_POKETCH_THEMES * SLOTS_PER_POKETCH_THEME];
    u16 palette[SLOTS_PER_PALETTE];
};

typedef struct PoketchGraphics_ExtraTaskData {
    u16 iterationTracker;
    u16 heightCounter;
} PoketchGraphics_ExtraTaskData;

void ov20_02252D14(SysTask *task, void *data);
void ov20_02252D44(PoketchGraphics_TaskData *taskData);
void ov20_02252E5C(u16 *dst, u32 baseTile);
void ov20_02252EBC(PoketchTaskManager *taskMan);
void ov20_02252ED0(SysTask *task, void *taskMan);
void ov20_02252FF0(SysTask *task, void *taskMan);
void ov20_02253100(SysTask *task, void *taskMan);
void ov20_02253228(SysTask *task, void *taskMan);
void PoketchGraphics_UnusedTask_2(SysTask *task, void *taskMan);
void PoketchGraphics_BtnHalfPressed_Task(SysTask *task, void *taskMan);
void ov20_02253338(SysTask *task, void *taskMan);
void ov20_02253378(SysTask *task, void *taskMan);
void ov20_022533C0(SysTask *task, void *taskMan);
void PoketchGraphics_UpdateAppCounterDigitsTask(SysTask *task, void *taskMan);
void PoketchGraphics_UnloadAppCounterAnimTask(SysTask *task, void *taskMan);
void PoketchGraphics_SetupAppCounterData(PoketchGraphics_AppCounterAnimationData *appCounterAnim, PoketchAnimation_AnimationManager *animMan);
void ov20_02253430(PoketchGraphics_TaskData *taskData, PoketchGraphics_AppCounterAnimationData *appCounterAnim);
void PoketchGraphics_LoadAppCounterPalette(PoketchGraphics_TaskData *taskData, u32 offset);
void ov20_0225354C(PoketchGraphics_AppCounterAnimationData *appCounterAnim, const PoketchGraphics_ConstTaskData *constTaskData);
void PoketchGraphics_UnloadAppCounterAnim(PoketchGraphics_AppCounterAnimationData *appCounterAnim);
void ov20_022535CC(SysTask *task, void *taskMan);
void ov20_02253668(SysTask *task, void *taskMan);
void PoketchGraphics_FreeTilemapBufferTask(SysTask *task, void *taskMan);

BOOL ov20_02252C5C(PoketchGraphics_TaskData **taskDataPtr, const PoketchGraphics_ConstTaskData *constTaskData, NNSG2dOamManagerInstance *oamMan, PoketchSystem *poketchSys);

void ov20_02252D14(SysTask *task, void *data);

PoketchAnimation_AnimationManager *ov20_02252D24(void);

BgConfig *PoketchGraphics_GetBgConfig(void);

void ov20_02252D44(PoketchGraphics_TaskData *taskData);

void ov20_02252D7C(u32 bgOffset, u32 objOffset);

void ov20_02252DB4(u32, u32);

void PoketchGraphics_CopyActivePalette(u16 *dest);

void ov20_02252E18(PoketchGraphics_TaskData *taskData);

// tile offsets of the Poketch side button (D/P: one button, 4x11 tiles); the table stays in the D/P asm
extern const u16 ov20_022545EC[BUTTON_TILEMAP_SIZE];

void ov20_02252E5C(u16 *dst, u32 baseTile);

// clang-format off
extern const PoketchTask poketchTasks[19];
// clang-format on

void PoketchGraphics_StartTask(PoketchGraphics_TaskData *taskData, u32 taskId);

BOOL PoketchGraphics_TaskIsNotActive(PoketchGraphics_TaskData *taskData, u32 taskId);

BOOL PoketchGraphics_NoActiveTasks(PoketchGraphics_TaskData *taskData);

void ov20_02252EBC(PoketchTaskManager *taskMan);

extern const BgTemplate bgTemplateLayer4;

extern const BgTemplate bgTemplateLayer5;

void ov20_02252ED0(SysTask *task, void *taskMan)
{
    PoketchGraphics_TaskData *taskData = PoketchTask_GetTaskData(taskMan);

    GXS_SetGraphicsMode(GX_BGMODE_0);
    GX_SetBankForSubBG(GX_VRAM_SUB_BG_32_H);
    GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_16_I);
    GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);

    GXLayers_DisableEngineBLayers();
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, TRUE);
    Bg_InitFromTemplate(taskData->bgConfig, BG_LAYER_SUB_0, &bgTemplateLayer4, BG_TYPE_STATIC);
    Bg_InitFromTemplate(taskData->bgConfig, BG_LAYER_SUB_1, &bgTemplateLayer5, BG_TYPE_STATIC);

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, poketch_border_NCGR_lz, taskData->bgConfig, BG_LAYER_SUB_0, 64, 0, TRUE, HEAP_ID_POKETCH_MAIN);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__POKETCH, poketch_border_NSCR_lz, taskData->bgConfig, BG_LAYER_SUB_0, 0, 0, TRUE, HEAP_ID_POKETCH_MAIN);
    Graphics_LoadPaletteWithSrcOffset(NARC_INDEX_GRAPHIC__POKETCH, poketch_border_NCLR, PAL_LOAD_SUB_BG, PLTT_OFFSET(PoketchSystem_GetBorderColor(taskData->poketchSys)), PLTT_OFFSET(15), PALETTE_SIZE_BYTES, HEAP_ID_POKETCH_MAIN);

    Bg_FillTilemapRect(taskData->bgConfig, BG_LAYER_SUB_1, 64 + 152, 0, 0, 32, 24, 15);
    Bg_CopyTilemapBufferToVRAM(taskData->bgConfig, BG_LAYER_SUB_1);

    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_OBJ);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);

    ov20_02252EBC(taskMan);
}

void ov20_02252FF0(SysTask *task, void *taskMan)
{
    PoketchGraphics_ExtraTaskData *extraTaskData = PoketchTask_GetExtraData(taskMan);
    PoketchGraphics_TaskData *taskData = PoketchTask_GetTaskData(taskMan);
    u32 state = PoketchTask_GetState(taskMan);

    switch (state) {
    case 0:
        extraTaskData->iterationTracker = 0;
        extraTaskData->heightCounter = 0;
        PoketchTask_IncrementState(taskMan);
    case 1:
        if (++(extraTaskData->iterationTracker) > 0) {
            u32 height, heightRemainder, y;

            extraTaskData->iterationTracker = 0;
            extraTaskData->heightCounter += 12;

            if (extraTaskData->heightCounter > 40) {
                extraTaskData->heightCounter = 40;
            }

            height = extraTaskData->heightCounter / 4;
            heightRemainder = extraTaskData->heightCounter % 4;
            y = 12 - height;

            Bg_FillTilemapRect(taskData->bgConfig, BG_LAYER_SUB_1, 64, 2, y, 24, height * 2, 15);

            if (heightRemainder) {
                Bg_FillTilemapRect(taskData->bgConfig, BG_LAYER_SUB_1, 64 + 152 + heightRemainder, 2, y - 1, 24, 1, 15);
                Bg_FillTilemapRect(taskData->bgConfig, BG_LAYER_SUB_1, 64 + 152 - heightRemainder, 2, y + height * 2, 24, 1, 15);
            }

            Bg_CopyTilemapBufferToVRAM(taskData->bgConfig, BG_LAYER_SUB_1);

            if (extraTaskData->heightCounter == 40) {
                PoketchTask_IncrementState(taskMan);
            }
        }
        break;
    case 2:
        ov20_02252EBC(taskMan);
    }
}

void ov20_02253100(SysTask *task, void *taskMan)
{
    PoketchGraphics_ExtraTaskData *extraTaskData = PoketchTask_GetExtraData(taskMan);
    PoketchGraphics_TaskData *taskData = PoketchTask_GetTaskData(taskMan);
    u32 state = PoketchTask_GetState(taskMan);

    switch (state) {
    case 0:
        extraTaskData->iterationTracker = 0;
        extraTaskData->heightCounter = 0;
        PoketchTask_IncrementState(taskMan);
    case 1:
        if (++(extraTaskData->iterationTracker) > 0) {
            u32 height, heightRemainder, y;

            extraTaskData->iterationTracker = 0;
            extraTaskData->heightCounter += 8;

            if (extraTaskData->heightCounter > 40) {
                extraTaskData->heightCounter = 40;
            }

            height = extraTaskData->heightCounter / 4;
            heightRemainder = extraTaskData->heightCounter % 4;
            y = 22 - height;

            Bg_FillTilemapRect(taskData->bgConfig, BG_LAYER_SUB_1, 64 + 152, 2, 2, 24, height, 15);
            Bg_FillTilemapRect(taskData->bgConfig, BG_LAYER_SUB_1, 64 + 152, 2, y, 24, height, 15);

            if (heightRemainder) {
                heightRemainder--;

                Bg_FillTilemapRect(taskData->bgConfig, BG_LAYER_SUB_1, 64 + 155 - heightRemainder, 2, 0, 24, 1, 15);
                Bg_FillTilemapRect(taskData->bgConfig, BG_LAYER_SUB_1, 64 + 149 + heightRemainder, 2, y - 1, 24, 1, 15);
            }

            Bg_CopyTilemapBufferToVRAM(taskData->bgConfig, BG_LAYER_SUB_1);

            if (extraTaskData->heightCounter == 40) {
                PoketchTask_IncrementState(taskMan);
            }
        }
        break;
    case 2:
        ov20_02252EBC(taskMan);
    }
}

void ov20_02253228(SysTask *task, void *taskMan)
{
    PoketchGraphics_ExtraTaskData *extraTaskData = PoketchTask_GetExtraData(taskMan);
    PoketchGraphics_TaskData *taskData = PoketchTask_GetTaskData(taskMan);
    u32 state = PoketchTask_GetState(taskMan);

    if (state < 4) {
        Bg_FillTilemapRect(taskData->bgConfig, BG_LAYER_SUB_1, 64 + 152 - state - 1, 2, 2, 24, 20, 15);
        Bg_CopyTilemapBufferToVRAM(taskData->bgConfig, BG_LAYER_SUB_1);
        PoketchTask_IncrementState(taskMan);
    } else {
        ov20_02252EBC(taskMan);
    }
}

void PoketchGraphics_UnusedTask_2(SysTask *task, void *taskMan);

void PoketchGraphics_BtnHalfPressed_Task(SysTask *task, void *taskMan);

void ov20_02253338(SysTask *task, void *taskMan);

void ov20_02253378(SysTask *task, void *taskMan);

void ov20_022533C0(SysTask *task, void *taskMan);

void PoketchGraphics_UpdateAppCounterDigitsTask(SysTask *task, void *taskMan);

void PoketchGraphics_UnloadAppCounterAnimTask(SysTask *task, void *taskMan);

void PoketchGraphics_SetupAppCounterData(PoketchGraphics_AppCounterAnimationData *appCounterAnim, PoketchAnimation_AnimationManager *animMan);

void ov20_02253430(PoketchGraphics_TaskData *taskData, PoketchGraphics_AppCounterAnimationData *appCounterAnim);

void PoketchGraphics_LoadAppCounterPalette(PoketchGraphics_TaskData *taskData, u32 offset);

void ov20_0225354C(PoketchGraphics_AppCounterAnimationData *appCounterAnim, const PoketchGraphics_ConstTaskData *constTaskData);

void PoketchGraphics_UnloadAppCounterAnim(PoketchGraphics_AppCounterAnimationData *appCounterAnim);

void ov20_022535CC(SysTask *task, void *taskMan);

void ov20_02253668(SysTask *task, void *taskMan);

void PoketchGraphics_FreeTilemapBufferTask(SysTask *task, void *taskMan);
