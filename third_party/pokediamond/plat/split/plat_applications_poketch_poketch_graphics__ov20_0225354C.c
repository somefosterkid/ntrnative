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

void PoketchGraphics_TaskCallback(SysTask *task, void *data);
void PoketchGraphics_InitPaletteData(PoketchGraphics_TaskData *taskData);
void PoketchGraphics_GeneratePoketchButtonSprite(u16 *dst, u32 param1, int param2, int param3);
void PoketchGraphics_EndTask(PoketchTaskManager *taskMan);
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
void PoketchGraphics_LoadAppCounterTask(SysTask *task, void *taskMan);
void PoketchGraphics_UpdateAppCounterDigitsTask(SysTask *task, void *taskMan);
void PoketchGraphics_UnloadAppCounterAnimTask(SysTask *task, void *taskMan);
void PoketchGraphics_SetupAppCounterData(PoketchGraphics_AppCounterAnimationData *appCounterAnim, PoketchAnimation_AnimationManager *animMan);
void PoketchGraphics_LoadAppCounter(PoketchGraphics_TaskData *taskData, PoketchGraphics_AppCounterAnimationData *appCounterAnim);
void PoketchGraphics_LoadAppCounterPalette(PoketchGraphics_TaskData *taskData, u32 offset);
void PoketchGraphics_SetAppCounterDigits(PoketchGraphics_AppCounterAnimationData *appCounterAnim, const PoketchGraphics_ConstTaskData *constTaskData);
void PoketchGraphics_UnloadAppCounterAnim(PoketchGraphics_AppCounterAnimationData *appCounterAnim);
void PoketchGraphics_UnusedTask_3(SysTask *task, void *taskMan);
void PoketchGraphics_UnusedTask_4(SysTask *task, void *taskMan);
void PoketchGraphics_FreeTilemapBufferTask(SysTask *task, void *taskMan);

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

void PoketchGraphics_LoadAppCounter(PoketchGraphics_TaskData *taskData, PoketchGraphics_AppCounterAnimationData *appCounterAnim);

void PoketchGraphics_LoadAppCounterPalette(PoketchGraphics_TaskData *taskData, u32 offset);

void PoketchGraphics_SetAppCounterDigits(PoketchGraphics_AppCounterAnimationData *appCounterAnim, const PoketchGraphics_ConstTaskData *constTaskData)
{
    if (appCounterAnim->animationLoaded) {
        u32 tensDigit, onesDigit;

        CP_SetDiv32_32(constTaskData->lastAppID + 1, 10);

        tensDigit = CP_GetDivResult32();
        onesDigit = CP_GetDivRemainder32();

        PoketchAnimation_UpdateAnimationIdx(appCounterAnim->animatedDigits[TENS_DIGIT_IDX], tensDigit);
        PoketchAnimation_UpdateAnimationIdx(appCounterAnim->animatedDigits[ONES_DIGIT_IDX], onesDigit);
    }
}

void PoketchGraphics_UnloadAppCounterAnim(PoketchGraphics_AppCounterAnimationData *appCounterAnim)
{
    if (appCounterAnim->animationLoaded) {
        PoketchAnimation_RemoveAnimatedSprite(appCounterAnim->animMan, appCounterAnim->animatedDigits[TENS_DIGIT_IDX]);
        PoketchAnimation_RemoveAnimatedSprite(appCounterAnim->animMan, appCounterAnim->animatedDigits[ONES_DIGIT_IDX]);
        PoketchAnimation_FreeSpriteData(&appCounterAnim->spriteData);

        appCounterAnim->animationLoaded = FALSE;
    }
}

void PoketchGraphics_UnusedTask_3(SysTask *task, void *taskMan);

void PoketchGraphics_UnusedTask_4(SysTask *task, void *taskMan);

void PoketchGraphics_FreeTilemapBufferTask(SysTask *task, void *taskMan);
