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
#define BUTTON_TILEMAP_HEIGHT 8
#define BUTTON_TILEMAP_SIZE   (BUTTON_TILEMAP_WIDTH * BUTTON_TILEMAP_HEIGHT)

#define TENS_DIGIT_IDX 0
#define ONES_DIGIT_IDX 1

#define GENERATE_UP_BUTTON_SPRITE(__dst, __value)   PoketchGraphics_GeneratePoketchButtonSprite((__dst), 64 + (__value), 4, 6)
#define GENERATE_DOWN_BUTTON_SPRITE(__dst, __value) PoketchGraphics_GeneratePoketchButtonSprite((__dst), 64 + (__value), 2, 4)

typedef struct PoketchGraphics_AppCounterAnimationData {
    BOOL animationLoaded;
    PoketchAnimation_AnimationManager *animMan;
    PoketchAnimation_SpriteData spriteData;
    PoketchAnimation_AnimatedSpriteData *animatedDigits[2];
} PoketchGraphics_AppCounterAnimationData;

struct PoketchGraphics_TaskData {
    const PoketchGraphics_ConstTaskData *constTaskData;
    u32 activeTasks[POKETCH_TASK_SLOT_BASE + NUM_TASK_SLOTS];
    u16 tilemapUpBtnPressed[BUTTON_TILEMAP_SIZE];
    u16 tilemapUpBtnHalfPressed[BUTTON_TILEMAP_SIZE];
    u16 tilemapUpBtn[BUTTON_TILEMAP_SIZE];
    u16 tilemapDownBtnPressed[BUTTON_TILEMAP_SIZE];
    u16 tilemapDownBtnHalfPressed[BUTTON_TILEMAP_SIZE];
    u16 tilemapDownBtn[BUTTON_TILEMAP_SIZE];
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

static void PoketchGraphics_TaskCallback(SysTask *task, void *data);
static void PoketchGraphics_InitPaletteData(PoketchGraphics_TaskData *taskData);
static void PoketchGraphics_GeneratePoketchButtonSprite(u16 *dst, u32 param1, int param2, int param3);
static void PoketchGraphics_EndTask(PoketchTaskManager *taskMan);
static void PoketchGraphics_SetupBackgroundTask(SysTask *task, void *taskMan);
static void PoketchGraphics_screenRevealAnimationTask(SysTask *task, void *taskMan);
static void PoketchGraphics_screenConcealAnimationTask(SysTask *task, void *taskMan);
static void PoketchGraphics_UnusedTask_1(SysTask *task, void *taskMan);
static void PoketchGraphics_UnusedTask_2(SysTask *task, void *taskMan);
static void PoketchGraphics_LoadBtnTilemap(void *taskMan, u16 *src, enum ButtonDir btnLocation);
static void PoketchGraphics_UpBtnHalfPressed_Task(SysTask *task, void *taskMan);
static void PoketchGraphics_DownBtnHalfPressed_Task(SysTask *task, void *taskMan);
static void PoketchGraphics_UpBtnPressed_Task(SysTask *task, void *taskMan);
static void PoketchGraphics_DownBtnPressed_Task(SysTask *task, void *taskMan);
static void PoketchGraphics_UpBtnReleased_Task(SysTask *task, void *taskMan);
static void PoketchGraphics_DownBtnReleased_Task(SysTask *task, void *taskMan);
static void PoketchGraphics_LoadAppCounterTask(SysTask *task, void *taskMan);
static void PoketchGraphics_UpdateAppCounterDigitsTask(SysTask *task, void *taskMan);
static void PoketchGraphics_UnloadAppCounterAnimTask(SysTask *task, void *taskMan);
static void PoketchGraphics_SetupAppCounterData(PoketchGraphics_AppCounterAnimationData *appCounterAnim, PoketchAnimation_AnimationManager *animMan);
void PoketchGraphics_LoadAppCounter(PoketchGraphics_TaskData *taskData, PoketchGraphics_AppCounterAnimationData *appCounterAnim);
void PoketchGraphics_LoadAppCounterPalette(PoketchGraphics_TaskData *taskData, u32 offset);
static void PoketchGraphics_SetAppCounterDigits(PoketchGraphics_AppCounterAnimationData *appCounterAnim, const PoketchGraphics_ConstTaskData *constTaskData);
static void PoketchGraphics_UnloadAppCounterAnim(PoketchGraphics_AppCounterAnimationData *appCounterAnim);
static void PoketchGraphics_UnusedTask_3(SysTask *task, void *taskMan);
static void PoketchGraphics_UnusedTask_4(SysTask *task, void *taskMan);
static void PoketchGraphics_FreeTilemapBufferTask(SysTask *task, void *taskMan);

BOOL PoketchGraphics_Main(PoketchGraphics_TaskData **taskDataPtr, const PoketchGraphics_ConstTaskData *constTaskData, NNSG2dOamManagerInstance *oamMan, PoketchSystem *poketchSys);

void PoketchGraphics_TaskCallback(SysTask *task, void *data);

PoketchAnimation_AnimationManager *PoketchGraphics_GetAnimationManager(void);

BgConfig *PoketchGraphics_GetBgConfig(void);

void PoketchGraphics_InitPaletteData(PoketchGraphics_TaskData *taskData);

void PoketchGraphics_LoadActivePalette(u32 bgOffset, u32 objOffset);

void PoketchGraphics_LoadActiveBacklightPalette(u32, u32);

void PoketchGraphics_CopyActivePalette(u16 *dest);

void PoketchGraphics_Close(PoketchGraphics_TaskData *taskData);

void PoketchGraphics_GeneratePoketchButtonSprite(u16 *dst, u32 param1, int param2, int param3);

// clang-format off
extern const PoketchTask poketchTasks[19];
// clang-format on

void PoketchGraphics_StartTask(PoketchGraphics_TaskData *taskData, u32 taskId);

BOOL PoketchGraphics_TaskIsNotActive(PoketchGraphics_TaskData *taskData, u32 taskId);

BOOL PoketchGraphics_NoActiveTasks(PoketchGraphics_TaskData *taskData);

void PoketchGraphics_EndTask(PoketchTaskManager *taskMan);

void PoketchGraphics_SetupBackgroundTask(SysTask *task, void *taskMan);

void PoketchGraphics_screenRevealAnimationTask(SysTask *task, void *taskMan);

void PoketchGraphics_screenConcealAnimationTask(SysTask *task, void *taskMan);

void PoketchGraphics_UnusedTask_1(SysTask *task, void *taskMan);

void PoketchGraphics_UnusedTask_2(SysTask *task, void *taskMan);

void PoketchGraphics_LoadBtnTilemap(void *taskMan, u16 *src, enum ButtonDir btnLocation);

void PoketchGraphics_UpBtnHalfPressed_Task(SysTask *task, void *taskMan);

void PoketchGraphics_DownBtnHalfPressed_Task(SysTask *task, void *taskMan);

void PoketchGraphics_UpBtnPressed_Task(SysTask *task, void *taskMan);

void PoketchGraphics_DownBtnPressed_Task(SysTask *task, void *taskMan);

void PoketchGraphics_UpBtnReleased_Task(SysTask *task, void *taskMan);

void PoketchGraphics_DownBtnReleased_Task(SysTask *task, void *taskMan);

void PoketchGraphics_LoadAppCounterTask(SysTask *task, void *taskMan);

void PoketchGraphics_UpdateAppCounterDigitsTask(SysTask *task, void *taskMan);

void PoketchGraphics_UnloadAppCounterAnimTask(SysTask *task, void *taskMan);

void PoketchGraphics_SetupAppCounterData(PoketchGraphics_AppCounterAnimationData *appCounterAnim, PoketchAnimation_AnimationManager *animMan);

void PoketchGraphics_LoadAppCounter(PoketchGraphics_TaskData *taskData, PoketchGraphics_AppCounterAnimationData *appCounterAnim)
{
    if (PoketchAnimation_LoadSpriteFromNARC(&appCounterAnim->spriteData, NARC_INDEX_GRAPHIC__POKETCH, digits_cell_NCER_lz, digits_anim_NANR_lz, HEAP_ID_POKETCH_MAIN)) {
        static const PoketchAnimation_AnimationData animData = {
            .translation = { (176 << FX32_SHIFT), (40 << FX32_SHIFT) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 0,
            .priority = 0,
            .hasAffineTransform = FALSE
        };

        Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, digits_NCGR_lz, DS_SCREEN_SUB, 0, 0, TRUE, HEAP_ID_POKETCH_MAIN);
        Graphics_LoadPalette(NARC_INDEX_GRAPHIC__POKETCH, generic_bg_tiles_NCLR, PAL_LOAD_SUB_OBJ, 0, 0x60, HEAP_ID_POKETCH_MAIN);

        PoketchGraphics_LoadAppCounterPalette(taskData, 15);

        appCounterAnim->animatedDigits[TENS_DIGIT_IDX] = PoketchAnimation_SetupNewAnimatedSprite(appCounterAnim->animMan, &animData, &appCounterAnim->spriteData);

        if (appCounterAnim->animatedDigits[TENS_DIGIT_IDX] == NULL) {
            return;
        }

        appCounterAnim->animatedDigits[ONES_DIGIT_IDX] = PoketchAnimation_SetupNewAnimatedSprite(appCounterAnim->animMan, &animData, &appCounterAnim->spriteData);

        if (appCounterAnim->animatedDigits[ONES_DIGIT_IDX] == NULL) {
            PoketchAnimation_RemoveAnimatedSprite(appCounterAnim->animMan, appCounterAnim->animatedDigits[TENS_DIGIT_IDX]);
            return;
        }

        PoketchAnimation_TranslateSprite(appCounterAnim->animatedDigits[ONES_DIGIT_IDX], 16 * FX32_ONE, 0);
        PoketchAnimation_SetCParam(appCounterAnim->animatedDigits[TENS_DIGIT_IDX], 15);
        PoketchAnimation_SetCParam(appCounterAnim->animatedDigits[ONES_DIGIT_IDX], 15);

        appCounterAnim->animationLoaded = TRUE;
    }
}

void PoketchGraphics_LoadAppCounterPalette(PoketchGraphics_TaskData *taskData, u32 offset);

void PoketchGraphics_SetAppCounterDigits(PoketchGraphics_AppCounterAnimationData *appCounterAnim, const PoketchGraphics_ConstTaskData *constTaskData);

void PoketchGraphics_UnloadAppCounterAnim(PoketchGraphics_AppCounterAnimationData *appCounterAnim);

void PoketchGraphics_UnusedTask_3(SysTask *task, void *taskMan);

void PoketchGraphics_UnusedTask_4(SysTask *task, void *taskMan);

void PoketchGraphics_FreeTilemapBufferTask(SysTask *task, void *taskMan);
