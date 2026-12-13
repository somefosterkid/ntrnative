#include "overlay005/encounter_effect.h"

#include "nitro/fx/fx.h"
#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/graphics.h"
#include "constants/heap.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/encounter_effect.h"
#include "overlay005/encounter_effect_core.h"
#include "overlay005/fieldmap.h"
#include "overlay005/hblank_system.h"
#include "overlay005/linear_interpolation_task_fx32.h"
#include "overlay005/linear_interpolation_task_s32.h"
#include "overlay005/quadratic_interpolation_task_fx32.h"
#include "overlay005/struct_ov5_021DDF24.h"
#include "overlay005/struct_ov5_021DE47C.h"
#include "overlay005/struct_ov5_021DE5A4.h"

#include "bg_window.h"
#include "camera.h"
#include "enc_effects.h"
#include "field_battle_data_transfer.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "narc.h"
#include "palette.h"
#include "particle_system.h"
#include "pokemon.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "sys_task.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"
#include "unk_02054884.h"

enum ScreenFlashState {
    SCREENFLASH_STATE_INIT_OTHER_SCREEN_FADE = 0,
    SCREENFLASH_STATE_TARGET_INIT_SCREEN_FADE,
    SCREENFLASH_STATE_WAIT_FOR_TARGET_SCREEN_FADE,
    SCREENFLASH_STATE_RESET_TARGET_SCREEN_FADE,
    SCREENFLASH_STATE_WAIT_FOR_TARGET_SCREEN_FADE_RESET,
    SCREENFLASH_STATE_FINISH,
};

enum ScreenSliceEffectState {
    SCREENSLICE_STATE_INTERPOLATE = 0,
    SCREENSLICE_STATE_FINISH,
};

enum ScreenSplitEffectState {
    SCREENSPLIT_STATE_INTERPOLATE = 0,
    SCREENSPLIT_STATE_FINISH,
};

typedef struct ScreenFlash {
    enum ScreenFlashState state;
    u32 numFlashes;
    int flashCounter;
    enum Screen screen;
    u32 screenFlashColor;
    u32 otherScreenFlashColor;
    BrightnessFadeTask screenFadeTask;
    BrightnessFadeTask otherScreenFadeTask;
    BOOL *done;
} ScreenFlash;

typedef struct UnkStruct_ov5_02202120 {
    u16 unk_00;
    u8 unk_02;
    u8 unk_03;
    FieldSystem *fieldSystem;
    ParticleSystem *unk_08;
    void *unk_0C;
    u32 unk_10;
    u32 unk_14;
} UnkStruct_ov5_02202120;

void ov5_021DE89C(Window *param0, s32 param1, s32 param2, s32 param3, s32 param4, u8 param5);
void ov5_021DEB04(Window *param0, u16 param1, u16 param2, u8 param3);
void BrightnessFadeTask_SetBrightness(SysTask *task, void *param);
void EncounterEffect_FlashTask(SysTask *task, void *param);
void ScreenSliceEffect_CreateTasks(SysTask *param0, void *param1);
void ScreenSliceSystem_VBlankCallback(SysTask *param0, void *param1);
void ScreenSliceEffect_HBlankCallback(HBlankTask *param0, void *param1);
void ScreenSliceEffect_Finish(ScreenSliceEffect *param0);
void ScreenSplitEffect_SetupTasks(SysTask *param0, void *param1);
void ScreenSplitEffect_VBlankCallback(SysTask *param0, void *param1);
void ScreenSplitEffect_HBlankCallback(HBlankTask *param0, void *param1);
void ScreenSplitEffect_Finish(ScreenSplitEffect *param0);
void ov5_021DEDE8(SysTask *param0, void *param1);
void ov5_021DEE24(SysTask *param0, void *param1);
void ov5_021DEE50(HBlankTask *param0, void *param1);
void ov5_021DEE84(UnkStruct_ov5_021DED04 *param0);
void ov5_021DE67C(Sprite *param0, void *param1, u32 param2);
static void ov5_021DF258(SysTask *param0, void *param1);
static void ov5_021DF28C(SysTask *param0, void *param1);
static void ov5_021DF30C(FieldSystem *fieldSystem);
static void ov5_021DF3D4(FieldSystem *fieldSystem);
static u32 ov5_021DF3E8(u32 param0, BOOL param1);
static u32 ov5_021DF414(u32 param0, BOOL param1);
static void EncounterEffect_UnusedTask(SysTask *dummy1, void *dummy2);
void EncounterEffect_Unused(void);

// "LowerLevel" means the level of the encountered Pokemon is lower
// than the player's first Pokemon, and vice versa
extern const SysTaskFunc sEncounterEffectTaskFuncs[31];

extern const u8 Unk_ov5_021F9988[8];

extern const u16 Unk_ov5_021F9A2C[8][2];

extern UnkStruct_ov5_02202120 *Unk_ov5_02202120;

void EncounterEffect_Start(enum EncEffectCutIn effect, FieldSystem *fieldSystem, BOOL *done);

void EncounterEffect_Finish(EncounterEffect *encEffect, SysTask *effectTask);

void EncounterEffect_Flash(enum Screen screen, u32 screenFlashColor, u32 otherScreenFlashColor, BOOL *done, u32 numFlashes)
{
    ScreenFlash *screenFlash = Heap_Alloc(HEAP_ID_FIELD1, sizeof(ScreenFlash));
    memset(screenFlash, 0, sizeof(ScreenFlash));
    SysTask_Start(EncounterEffect_FlashTask, screenFlash, 5);

    screenFlash->done = done;

    if (screenFlash->done != NULL) {
        *(screenFlash->done) = FALSE;
    }

    screenFlash->screen = screen;
    screenFlash->screenFlashColor = screenFlashColor;
    screenFlash->otherScreenFlashColor = otherScreenFlashColor;
    screenFlash->numFlashes = numFlashes;
}

void EncounterEffect_FlashTask(SysTask *task, void *param)
{
    ScreenFlash *screenFlash = param;

    switch (screenFlash->state) {
    case SCREENFLASH_STATE_INIT_OTHER_SCREEN_FADE:
        if (screenFlash->screen == SCREEN_TOP) {
            BrightnessFadeTask_Init(&screenFlash->otherScreenFadeTask, 0, screenFlash->otherScreenFlashColor, 2, 8);
        } else {
            if (screenFlash->screen == SCREEN_BOTTOM) {
                BrightnessFadeTask_Init(&screenFlash->otherScreenFadeTask, 0, screenFlash->otherScreenFlashColor, 1, 8);
            }
        }

        screenFlash->state++;
        break;
    case SCREENFLASH_STATE_TARGET_INIT_SCREEN_FADE:
        BrightnessFadeTask_Init(&screenFlash->screenFadeTask, 0, screenFlash->screenFlashColor, screenFlash->screen, 3);
        screenFlash->state++;
        break;
    case SCREENFLASH_STATE_WAIT_FOR_TARGET_SCREEN_FADE:
        if (BrightnessFadeTask_Update(&screenFlash->screenFadeTask)) {
            screenFlash->state++;
        }
        break;
    case SCREENFLASH_STATE_RESET_TARGET_SCREEN_FADE:
        BrightnessFadeTask_Init(&screenFlash->screenFadeTask, screenFlash->screenFlashColor, 0, screenFlash->screen, 3);
        screenFlash->state++;
        break;
    case SCREENFLASH_STATE_WAIT_FOR_TARGET_SCREEN_FADE_RESET:
        if (BrightnessFadeTask_Update(&screenFlash->screenFadeTask)) {
            screenFlash->flashCounter++;

            if (screenFlash->flashCounter == screenFlash->numFlashes) {
                screenFlash->state = SCREENFLASH_STATE_FINISH;
            } else {
                screenFlash->state = SCREENFLASH_STATE_TARGET_INIT_SCREEN_FADE;
            }
        }
        break;
    case SCREENFLASH_STATE_FINISH:
        screenFlash->state = SCREENFLASH_STATE_INIT_OTHER_SCREEN_FADE;
        screenFlash->flashCounter = 0;

        if (screenFlash->done != NULL) {
            *(screenFlash->done) = TRUE;
        }

        SysTask_Done(task);
        Heap_Free(screenFlash);

        return;
    }

    BrightnessFadeTask_Update(&screenFlash->otherScreenFadeTask);
}

BOOL EncounterEffect_GetHBlankFlag(EncounterEffect *encEffect)
{
    return encEffect->hBlankFlag;
}

void LinearInterpolationTaskS32_Init(LinearInterpolationTaskS32 *task, int start, int end, int numSteps)
{
    task->currentValue = start;
    task->startValue = start;
    task->delta = end - start;
    task->numSteps = numSteps;
    task->currentStep = 0;
}

BOOL LinearInterpolationTaskS32_Update(LinearInterpolationTaskS32 *task)
{
    int interpolated = (task->delta * task->currentStep) / task->numSteps;

    task->currentValue = interpolated + task->startValue;

    if (task->currentStep + 1 <= task->numSteps) {
        task->currentStep++;
        return FALSE;
    }

    task->currentStep = task->numSteps;
    return TRUE;
}

void LinearInterpolationTaskFX32_Init(LinearInterpolationTaskFX32 *task, fx32 startValue, fx32 endValue, int numSteps)
{
    task->currentValue = startValue;
    task->startValue = startValue;
    task->delta = endValue - startValue;
    task->numSteps = numSteps;
    task->currentStep = 0;
}

BOOL LinearInterpolationTaskFX32_Update(LinearInterpolationTaskFX32 *task)
{
    fx32 interpolated = FX_Mul(task->delta, task->currentStep << FX32_SHIFT);
    interpolated = FX_Div(interpolated, task->numSteps << FX32_SHIFT);

    task->currentValue = interpolated + task->startValue;

    if (task->currentStep + 1 <= task->numSteps) {
        task->currentStep++;
        return FALSE;
    }

    task->currentStep = task->numSteps;
    return TRUE;
}

void QuadraticInterpolationTaskFX32_Init(QuadraticInterpolationTaskFX32 *task, fx32 startValue, fx32 endValue, fx32 initialRate, int numSteps)
{
    fx32 distance = endValue - startValue;
    fx32 tSquared = (numSteps * numSteps) << FX32_SHIFT;
    fx32 v0t = FX_Mul(initialRate, numSteps * FX32_ONE);
    v0t = distance - v0t;
    v0t = FX_Mul(v0t, 2 * FX32_ONE);
    fx32 quadraticCoeff = FX_Div(v0t, tSquared);

    task->currentValue = startValue;
    task->startValue = startValue;
    task->initialRate = initialRate;
    task->quadraticCoeff = quadraticCoeff;
    task->currentStep = 0;
    task->numSteps = numSteps;
}

BOOL QuadraticInterpolationTaskFX32_Update(QuadraticInterpolationTaskFX32 *task)
{
    // Quadratic interpolation
    // delta = linearTerm + ((quadraticCoeff * (currentStep^2)) / 2
    // f(t) = f(0) + v0t + (1/2)at^2
    fx32 linearTerm = FX_Mul(task->initialRate, task->currentStep << FX32_SHIFT);
    fx32 stepSquared = (task->currentStep * task->currentStep) << FX32_SHIFT;
    fx32 quadraticTerm = FX_Mul(task->quadraticCoeff, stepSquared);
    quadraticTerm = FX_Div(quadraticTerm, 2 * FX32_ONE);
    fx32 delta = linearTerm + quadraticTerm;

    task->currentValue = task->startValue + delta;

    if (task->currentStep + 1 <= task->numSteps) {
        task->currentStep++;
        return FALSE;
    }

    task->currentStep = task->numSteps;
    return TRUE;
}

void BrightnessFadeTask_ApplyBrightnessToScreen(enum Screen screen, int brightness)
{
    screen == SCREEN_TOP
        ? GX_SetMasterBrightness(brightness)
        : GXS_SetMasterBrightness(brightness);
}

void BrightnessFadeTask_Init(BrightnessFadeTask *task, s32 startValue, s32 endValue, s32 screen, s32 sync)
{
    task->screen = screen;
    LinearInterpolationTaskS32_Init(&task->interpolationTask, startValue, endValue, sync);
}

BOOL BrightnessFadeTask_Update(BrightnessFadeTask *task)
{
    BOOL finished = LinearInterpolationTaskS32_Update(&task->interpolationTask);
    SysTask_ExecuteAfterVBlank(BrightnessFadeTask_SetBrightness, task, 10);

    return finished;
}

void BrightnessFadeTask_SetBrightness(SysTask *task, void *param)
{
    BrightnessFadeTask *brightnessTask = param;

    BrightnessFadeTask_ApplyBrightnessToScreen(brightnessTask->screen, brightnessTask->interpolationTask.currentValue);
    SysTask_Done(task);
}

ScreenSliceEffect *ScreenSliceEffect_New(void)
{
    ScreenSliceEffect *efx = Heap_Alloc(HEAP_ID_FIELD1, sizeof(ScreenSliceEffect));
    memset(efx, 0, sizeof(ScreenSliceEffect));

    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, TRUE);
    G2_SetWnd1InsidePlane(GX_WND_PLANEMASK_NONE, FALSE);

    return efx;
}

void ScreenSliceEffect_Delete(ScreenSliceEffect *efx)
{
    if (efx->hBlankTask != NULL) {
        ScreenSliceEffect_Finish(efx);
    }

    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    Heap_Free(efx);
}

void EncounterEffect_ScreenSlice(EncounterEffect *encEffect, ScreenSliceEffect *screenSliceEfx, u8 pixelsPerSlice, u32 numSteps, fx32 startX, fx32 endX, fx32 initialSpeed)
{
    GF_ASSERT(screenSliceEfx->hBlankTask == NULL);

    encEffect->hBlankFlag = FALSE;
    screenSliceEfx->hBlankSystem = encEffect->fieldSystem->unk_04->hBlankSystem;
    screenSliceEfx->pixelsPerSlice = pixelsPerSlice;
    screenSliceEfx->state = SCREENSLICE_STATE_INTERPOLATE;
    screenSliceEfx->done = &encEffect->hBlankFlag;

    QuadraticInterpolationTaskFX32_Init(&screenSliceEfx->interpolationTask, startX, endX, initialSpeed, numSteps);

    if (startX >= 0) {
        G2_SetWnd0Position(0, 0, 255 - startX, 192);
        G2_SetWnd1Position(0, 0, 1 + startX, 192);
    } else {
        G2_SetWnd0Position(0, 0, 255 + startX, 192);
        G2_SetWnd1Position(0, 0, 1 - startX, 192);
    }

    SysTask_ExecuteAfterVBlank(ScreenSliceEffect_CreateTasks, screenSliceEfx, 1024);
}

void ScreenSliceEffect_CreateTasks(SysTask *task, void *param)
{
    ScreenSliceEffect *screenSliceEfx = param;

    screenSliceEfx->vBlankTask = SysTask_ExecuteAfterVBlank(ScreenSliceSystem_VBlankCallback, screenSliceEfx, 1024);
    screenSliceEfx->hBlankTask = HBlankSystem_StartTask(screenSliceEfx->hBlankSystem, ScreenSliceEffect_HBlankCallback, screenSliceEfx);

    SysTask_Done(task);
}

void ScreenSliceEffect_Modify(EncounterEffect *encEffect, ScreenSliceEffect *screenSliceEfx, u8 pixelsPerSlice, u32 numSteps, fx32 startX, fx32 endX, fx32 initialSpeed)
{
    GF_ASSERT(EncounterEffect_GetHBlankFlag(encEffect) == FALSE);

    screenSliceEfx->pixelsPerSlice = pixelsPerSlice;
    screenSliceEfx->state = SCREENSLICE_STATE_INTERPOLATE;

    QuadraticInterpolationTaskFX32_Init(&screenSliceEfx->interpolationTask, startX, endX, initialSpeed, numSteps);
}

void ScreenSliceSystem_VBlankCallback(SysTask *task, void *param)
{
    ScreenSliceEffect *screenSliceEfx = param;

    switch (screenSliceEfx->state) {
    case SCREENSLICE_STATE_INTERPOLATE:
        if (QuadraticInterpolationTaskFX32_Update(&screenSliceEfx->interpolationTask)) {
            screenSliceEfx->state++;
        }

        s32 currentX = screenSliceEfx->interpolationTask.currentValue >> FX32_SHIFT;

        if (currentX >= 0) {
            G2_SetWnd0Position(0, 0, 255 - currentX, 192);
            G2_SetWnd1Position(0, 0, 1 + currentX, 192);
        } else {
            G2_SetWnd0Position(0, 0, 255 + currentX, 192);
            G2_SetWnd1Position(0, 0, 1 - currentX, 192);
        }
        break;
    case SCREENSLICE_STATE_FINISH:
        ScreenSliceEffect_Finish(param);
        break;
    }
}

void ScreenSliceEffect_Finish(ScreenSliceEffect *screenSliceEfx)
{
    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, TRUE);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_NONE, FALSE);
    G2_SetWnd0Position(0, 0, 0, 0);
    GX_SetVisibleWnd(GX_WNDMASK_W0);

    *(screenSliceEfx->done) = TRUE;

    HBlankTask_Delete(screenSliceEfx->hBlankTask);
    screenSliceEfx->hBlankTask = NULL;
    SysTask_Done(screenSliceEfx->vBlankTask);
    screenSliceEfx->vBlankTask = NULL;
}

void ScreenSliceEffect_HBlankCallback(HBlankTask *task, void *param)
{
    ScreenSliceEffect *screenSliceEfx = param;
    int vCount;
    int currentX;

    vCount = GX_GetVCount();

    if (((vCount / screenSliceEfx->pixelsPerSlice) % 2) == 0) {
        currentX = screenSliceEfx->interpolationTask.currentValue >> FX32_SHIFT;
    } else {
        currentX = -screenSliceEfx->interpolationTask.currentValue >> FX32_SHIFT;
    }

    G2_SetBG0Offset(currentX, 0);
    G2_SetBG1Offset(currentX, 0);
    G2_SetBG2Offset(currentX, 0);
    G2_SetBG3Offset(currentX, 0);

    if (currentX >= 0) {
        GX_SetVisibleWnd(GX_WNDMASK_W0);
        G2_SetWndOutsidePlane(GX_WND_PLANEMASK_NONE, FALSE);
    } else {
        GX_SetVisibleWnd(GX_WNDMASK_W1);
        G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, TRUE);
    }
}

ScreenSplitEffect *ScreenSplitEffect_New(void)
{
    ScreenSplitEffect *screenSplitEfx = Heap_Alloc(HEAP_ID_FIELD1, sizeof(ScreenSplitEffect));
    memset(screenSplitEfx, 0, sizeof(ScreenSplitEffect));

    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, TRUE);
    G2_SetWnd1InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, TRUE);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_NONE, FALSE);

    return screenSplitEfx;
}

void ScreenSplitEffect_Delete(ScreenSplitEffect *screenSplitEfx)
{
    if (screenSplitEfx->hBlankTask != NULL) {
        ScreenSplitEffect_Finish(screenSplitEfx);
    }

    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    Heap_Free(screenSplitEfx);
}

void EncounterEffect_ScreenSplit(EncounterEffect *encEffect, ScreenSplitEffect *screenSplitEfx, u32 numSteps, fx32 initialSpeedX, fx32 initialSpeedY)
{
    GF_ASSERT(screenSplitEfx->hBlankTask == NULL);

    encEffect->hBlankFlag = FALSE;
    screenSplitEfx->hBlankSystem = encEffect->fieldSystem->unk_04->hBlankSystem;
    screenSplitEfx->splitHeight = 96;
    screenSplitEfx->state = SCREENSPLIT_STATE_INTERPOLATE;
    screenSplitEfx->done = &encEffect->hBlankFlag;

    QuadraticInterpolationTaskFX32_Init(&screenSplitEfx->xInterpolationTask, 0, 255 * FX32_ONE, initialSpeedX, numSteps);
    QuadraticInterpolationTaskFX32_Init(&screenSplitEfx->yInterpolationTask, 0, 96 * FX32_ONE, initialSpeedY, numSteps);

    G2_SetWnd0Position(0, 0, 255, 192);
    G2_SetWnd1Position(0, 0, 255, 192);

    SysTask_ExecuteAfterVBlank(ScreenSplitEffect_SetupTasks, screenSplitEfx, 1024);
}

void ScreenSplitEffect_SetupTasks(SysTask *task, void *param)
{
    ScreenSplitEffect *screenSplitEfx = param;

    screenSplitEfx->vBlankTask = SysTask_ExecuteAfterVBlank(ScreenSplitEffect_VBlankCallback, screenSplitEfx, 1024);
    screenSplitEfx->hBlankTask = HBlankSystem_StartTask(screenSplitEfx->hBlankSystem, ScreenSplitEffect_HBlankCallback, screenSplitEfx);

    SysTask_Done(task);
}

void ScreenSplitEffect_VBlankCallback(SysTask *task, void *param)
{
    ScreenSplitEffect *screenSplitEfx = param;

    switch (screenSplitEfx->state) {
    case SCREENSPLIT_STATE_INTERPOLATE:
        QuadraticInterpolationTaskFX32_Update(&screenSplitEfx->yInterpolationTask);

        if (QuadraticInterpolationTaskFX32_Update(&screenSplitEfx->xInterpolationTask)) {
            screenSplitEfx->state++;
        }

        s32 currentX = screenSplitEfx->xInterpolationTask.currentValue >> FX32_SHIFT;
        s32 currentY = screenSplitEfx->yInterpolationTask.currentValue >> FX32_SHIFT;
        G2_SetWnd0Position(0, 0, 255 - currentX, 96 - currentY);
        G2_SetWnd1Position(currentX, 96 + currentY, 255, 192);
        break;
    case SCREENSPLIT_STATE_FINISH:
        ScreenSplitEffect_Finish(param);
        break;
    }
}

void ScreenSplitEffect_HBlankCallback(HBlankTask *task, void *param)
{
    ScreenSplitEffect *screenSplitEfx = param;
    int vCount;
    int v2;
    int v3;

    vCount = GX_GetVCount();

    if (vCount <= screenSplitEfx->splitHeight) {
        GX_SetVisibleWnd(GX_WNDMASK_W0);
    } else {
        GX_SetVisibleWnd(GX_WNDMASK_W1);
    }
}

void ScreenSplitEffect_Finish(ScreenSplitEffect *screenSplitEfx)
{
    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, TRUE);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_NONE, FALSE);
    G2_SetWnd0Position(0, 0, 0, 0);
    GX_SetVisibleWnd(GX_WNDMASK_W0);

    *(screenSplitEfx->done) = TRUE;

    HBlankTask_Delete(screenSplitEfx->hBlankTask);
    screenSplitEfx->hBlankTask = NULL;
    SysTask_Done(screenSplitEfx->vBlankTask);
    screenSplitEfx->vBlankTask = NULL;
}

void EncounterEffect_Unused(void);

void EncounterEffect_UnusedTask(SysTask *dummy1, void *dummy2);

void ov5_021DE3D0(NARC *param0, u32 param1, u32 param2, u32 param3, u32 param4, u32 param5, BgConfig *param6, u32 param7);

void EncounterEffect_InitSpriteCollection(UnkStruct_ov5_021DE47C *param0, int param1, int param2);

void ov5_021DE4AC(UnkStruct_ov5_021DE47C *param0);

void ov5_021DE4CC(NARC *param0, UnkStruct_ov5_021DE47C *param1, UnkStruct_ov5_021DE5A4 *param2, u32 param3, u32 param4, u32 param5, u32 param6, u32 param7, u32 param8);

void ov5_021DE5A4(UnkStruct_ov5_021DE47C *param0, UnkStruct_ov5_021DE5A4 *param1);

void EncounterEffect_BlendTrainerSpritePltt(Sprite *mugshotSprite, enum HeapID heapID, enum TrainerClass trainerClass, u8 fraction, u16 target);

Sprite *ov5_021DE62C(UnkStruct_ov5_021DE47C *param0, UnkStruct_ov5_021DE5A4 *param1, fx32 param2, fx32 param3, fx32 param4, int param5);

VecFx32 VecFx32_FromXYZ(fx32 x, fx32 y, fx32 z);

void ov5_021DE67C(Sprite *param0, void *param1, u32 param2);

UnkStruct_ov5_021DE6BC *ov5_021DE6A4(u32 heapID);

void ov5_021DE6BC(UnkStruct_ov5_021DE6BC *param0);

void ov5_021DE6C4(UnkStruct_ov5_021DE6BC *param0, int param1, int param2, int param3, int param4, int param5, Window *param6, u32 param7, u32 param8, u8 param9);

BOOL ov5_021DE71C(UnkStruct_ov5_021DE6BC *param0);

UnkStruct_ov5_021DE79C *ov5_021DE784(u32 heapID);

void ov5_021DE79C(UnkStruct_ov5_021DE79C *param0);

void ov5_021DE7A4(UnkStruct_ov5_021DE79C *param0, int param1, int param2, int param3, int param4, int param5, Window *param6, u32 param7, u32 param8, u8 param9);

BOOL ov5_021DE7FC(UnkStruct_ov5_021DE79C *param0);

void ov5_021DE89C(Window *param0, s32 param1, s32 param2, s32 param3, s32 param4, u8 param5);

UnkStruct_ov5_021DE928 *ov5_021DE8F8(u32 heapID);

void ov5_021DE928(UnkStruct_ov5_021DE928 *param0);

void ov5_021DE948(UnkStruct_ov5_021DE928 *param0, u8 param1, u8 param2, Window *param3, u8 param4);

BOOL ov5_021DE988(UnkStruct_ov5_021DE928 *param0);

UnkStruct_ov5_021DEA98 *ov5_021DEA80(u32 heapID);

void ov5_021DEA98(UnkStruct_ov5_021DEA98 *param0);

void ov5_021DEAA0(UnkStruct_ov5_021DEA98 *param0, u8 param1, u16 param2, u16 param3, Window *param4, u8 param5);

BOOL ov5_021DEAC8(UnkStruct_ov5_021DEA98 *param0);

static inline fx32 inline_ov5_021DEB04(u16 param0)
{
    return FX_Div(FX_SinIdx(param0), FX_CosIdx(param0));
}

void ov5_021DEB04(Window *param0, u16 param1, u16 param2, u8 param3);

UnkStruct_ov5_021DEC18 *ov5_021DEBEC(u32 heapID);

void ov5_021DEC18(UnkStruct_ov5_021DEC18 *param0);

void ov5_021DEC38(UnkStruct_ov5_021DEC18 *param0, u8 param1, Window *param2, u8 param3);

BOOL ov5_021DECB8(UnkStruct_ov5_021DEC18 *param0);

UnkStruct_ov5_021DED04 *ov5_021DECEC(void);

void ov5_021DED04(UnkStruct_ov5_021DED04 *param0);

void ov5_021DED20(EncounterEffect *param0, UnkStruct_ov5_021DED04 *param1, u32 param2, u32 param3, u32 param4, u32 param5, u32 param6);

void ov5_021DEDE8(SysTask *param0, void *param1);

void ov5_021DEE24(SysTask *param0, void *param1);

void ov5_021DEE50(HBlankTask *param0, void *param1);

void ov5_021DEE84(UnkStruct_ov5_021DED04 *param0);

u32 CutInEffects_ForBattle(const FieldBattleDTO *param0);

void ov5_021DEF74(SysTask *param0, void *param1);

void ov5_021DEF8C(int *param0);

void ov5_021DEFA0(FieldSystem *fieldSystem);

void ov5_021DF038(void);

BOOL ov5_021DF054(void);

void ov5_021DF070(void);

void ov5_021DF084(void);

void ov5_021DF0CC(NARC *param0, u32 param1);

void ov5_021DF17C(u32 param0);

BOOL ov5_021DF1CC(void);

BOOL ov5_021DF208(void);

void ov5_021DF224(void);

void ov5_021DF258(SysTask *param0, void *param1);

void ov5_021DF28C(SysTask *param0, void *param1);

void ov5_021DF30C(FieldSystem *fieldSystem);

void ov5_021DF3D4(FieldSystem *fieldSystem);

u32 ov5_021DF3E8(u32 param0, BOOL param1);

u32 ov5_021DF414(u32 param0, BOOL param1);
