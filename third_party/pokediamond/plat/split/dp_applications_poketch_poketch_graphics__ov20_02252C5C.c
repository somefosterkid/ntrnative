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

BOOL ov20_02252C5C(PoketchGraphics_TaskData **taskDataPtr, const PoketchGraphics_ConstTaskData *constTaskData, NNSG2dOamManagerInstance *oamMan, PoketchSystem *poketchSys)
{
    *taskDataPtr = Heap_Alloc(HEAP_ID_POKETCH_MAIN, sizeof(PoketchGraphics_TaskData));

    if (*taskDataPtr != NULL) {
        PoketchGraphics_TaskData *newTaskData = *taskDataPtr;

        newTaskData->oamMan = oamMan;
        NNS_G2dResetOamManagerBuffer(newTaskData->oamMan);
        newTaskData->animMan = PoketchAnimation_SetupAnimationManager(newTaskData->oamMan, HEAP_ID_POKETCH_MAIN);

        if (newTaskData->animMan == NULL) {
            Heap_Free(*taskDataPtr);
            *taskDataPtr = NULL;
            return FALSE;
        }

        newTaskData->constTaskData = constTaskData;
        newTaskData->bgConfig = BgConfig_New(HEAP_ID_POKETCH_MAIN);
        newTaskData->poketchSys = poketchSys;

        ov20_02252D44(newTaskData);
        PoketchGraphics_SetupAppCounterData(&newTaskData->appCounterAnim, newTaskData->animMan);
        PoketchTask_InitActiveTaskList((*taskDataPtr)->activeTasks, NUM_TASK_SLOTS);

        ov20_02252E5C((*taskDataPtr)->tilemapBtnPressed, 128 + 8);
        ov20_02252E5C((*taskDataPtr)->tilemapBtnHalfPressed, 128 + 12);
        ov20_02252E5C((*taskDataPtr)->tilemapBtn, 128 + 16);

        newTaskData->task = SysTask_ExecuteAfterVBlank(ov20_02252D14, newTaskData, 0);

        return TRUE;
    }

    return FALSE;
}

void ov20_02252D14(SysTask *task, void *data)
{
    PoketchGraphics_TaskData *taskData = data;
    PoketchAnimation_UpdateAnimations(taskData->animMan);
}

PoketchAnimation_AnimationManager *ov20_02252D24(void)
{
    PoketchGraphics_TaskData *taskData = PoketchSystem_GetTaskData();
    return taskData->animMan;
}

BgConfig *PoketchGraphics_GetBgConfig(void)
{
    PoketchGraphics_TaskData *taskData = PoketchSystem_GetTaskData();
    return taskData->bgConfig;
}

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
