#include "battle_anim/battle_anim_helpers.h"

#include "nitro/hw/common/lcd.h"
#include "nitro/types.h"
#include <nitro.h>
#include <string.h>

#include "constants/battle/battle_anim.h"
#include "constants/graphics.h"

#include "battle_anim/battle_anim_helpers.h"
#include "battle_anim/battle_anim_system.h"
#include "battle_anim/battle_anim_util.h"

#include "battle_script_battlers.h"
#include "buffer_manager.h"
#include "heap.h"
#include "inlines.h"
#include "math_util.h"
#include "palette.h"
#include "pltt_transfer.h"
#include "pokemon_sprite.h"
#include "spl_internal.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#define MAX_CYCLES_PER_SHAKE 4

void BattleAnimUtil_ConvertColorsToGrayscale(u16 *colors, u16 colorCount);

extern const Point2D sBattleAnimBattlerPositions[2][6];

void BattleAnimUtil_GetBattlerTypeDefaultPos2(int isDoubles, int battlerType, s16 *px, s16 *py);

void BattleAnimUtil_GetBattlerDefaultPos2(BattleAnimSystem *system, int battler, s16 *px, s16 *py);

s16 BattleAnimUtil_GetBattlerPos(BattleAnimSystem *system, int battler, enum BattleAnimPositionType posType);

u8 BattleAnimUtil_GetSpritePalette(ManagedSprite *sprite);

int BattleAnimUtil_GetTransformDirectionX(BattleAnimSystem *system, int battler);

int BattleAnimUtil_GetTransformDirectionY(BattleAnimSystem *system, int battler);

fx32 BattleAnimMath_GetStepSize(fx32 start, fx32 end, u32 steps);

u32 BattleAnimUtil_GetRequiredSteps(fx32 a, fx32 b, fx32 stepSize);

void XYTransformContext_ApplyPosOffsetToSprite(XYTransformContext *ctx, ManagedSprite *sprite, s16 cx, s16 cy);

void ScaleLerpContext_ApplyToSprite(XYTransformContext *ctx, ManagedSprite *sprite);

void XYTransformContext_ApplyPosOffsetToMon(XYTransformContext *ctx, PokemonSprite *sprite, s16 cx, s16 cy);

void ScaleLerpContext_ApplyToMon(XYTransformContext *ctx, PokemonSprite *sprite);

void RevolutionContext_Init(XYTransformContext *ctx, u16 sx, u16 ex, u16 sy, u16 ey, fx32 rx, fx32 ry, int steps);

void RevolutionContext_InitWithStepSize(XYTransformContext *ctx, u16 sx, u16 ex, u16 sy, u16 ey, fx32 rx, fx32 ry, u16 stepSizeX);

BOOL RevolutionContext_Update(XYTransformContext *ctx);

BOOL RevolutionContext_UpdateAndApplyToSprite(XYTransformContext *ctx, s16 cx, s16 cy, ManagedSprite *sprite);

BOOL RevolutionContext_UpdateAndApplyToMon(XYTransformContext *ctx, s16 cx, s16 cy, PokemonSprite *sprite);

void PosLerpContext_Init(XYTransformContext *ctx, s16 sx, s16 ex, s16 sy, s16 ey, u16 steps);

BOOL PosLerpContext_Update(XYTransformContext *ctx);

BOOL PosLerpContext_UpdateAndApplyToSprite(XYTransformContext *ctx, ManagedSprite *sprite);

BOOL PosLerpContext_UpdateAndApplyToMon(XYTransformContext *ctx, PokemonSprite *sprite);

void XYTransformContext_InitParabolic(XYTransformContext *linear, XYTransformContext *revs, s16 sx, s16 ex, s16 sy, s16 ey, u16 frames, fx32 arcRadius);

BOOL XYTransformContext_UpdateParabolic(XYTransformContext *linear, XYTransformContext *revs);

BOOL XYTransformContext_UpdateAndApplyParabolic(XYTransformContext *linear, XYTransformContext *revs, ManagedSprite *sprite);

void ValueLerpContext_Init(ValueLerpContext *ctx, s32 start, s32 end, u32 steps);

void ValueLerpContext_InitFX32(ValueLerpContext *ctx, s16 start, s16 end, u32 steps);

BOOL ValueLerpContext_Update(ValueLerpContext *ctx);

BOOL ValueLerpContext_UpdateFX32(ValueLerpContext *ctx);

void ValueLerpContext_InitSinusoidal(ValueLerpContext *ctx, u16 start, u16 end, fx32 amplitude, u32 steps);

BOOL ValueLerpContext_UpdateSinusoidal(ValueLerpContext *ctx);

// SCALE and REFERENCE are percentages, e.g. 100 for "normal" scale
#define RELATIVE_SCALE(SCALE, REFERENCE) ((SCALE * MON_AFFINE_SCALE(1)) / REFERENCE)

void ScaleLerpContext_Init(XYTransformContext *ctx, s16 startScale, s16 refScale, s16 endScale, u32 steps);

BOOL ScaleLerpContext_Update(XYTransformContext *ctx);

void ScaleLerpContext_InitXY(XYTransformContext *ctx, s16 sx, s16 ex, s16 sy, s16 ey, s16 ref, u32 steps);

BOOL ScaleLerpContext_UpdateXY(XYTransformContext *ctx);

void ScaleLerpContext_GetAffineScale(XYTransformContext *ctx, f32 *px, f32 *py);

// This function calculates a vertical offset to be applied to a pokemon sprites
// Y position when the sprite is scaled, to ensure that the sprite appears
// anchored to the ground. This is necessary because scaling a sprite
// scales it from its center, which would otherwise cause the sprite to
// appear to float above the ground when scaled up, or sink below the ground
// when scaled down.
s16 BattleAnimUtil_GetGroundAnchoredScaleOffset(s16 baseY, int height, fx32 scaleY);

void BattleAnimUtil_SetPokemonSpriteAnchoredPosition(PokemonSprite *sprite, s16 y, s16 height, fx32 scale, enum BattleAnimAnchorType anchor);

void BattleAnimUtil_SetSpriteAnchoredPosition(ManagedSprite *sprite, s16 y, s16 height, fx32 scale, enum BattleAnimAnchorType anchor);

BOOL ScaleLerpContext_UpdateAndApplyToSprite(XYTransformContext *ctx, ManagedSprite *sprite);

BOOL ScaleLerpContext_UpdateAndApplyToMon(XYTransformContext *ctx, PokemonSprite *sprite);

BOOL ScaleLerpContext_UpdateXYAndApplyToMon(XYTransformContext *ctx, PokemonSprite *sprite);

static inline void ShakeContext_FlipPosition(s16 *cur, s32 *prev, s32 unused)
{
    s32 prevVal = *prev;

    *prev = *cur;

    if (prevVal == 0) {
        *cur = 0;
    } else {
        *cur = -prevVal;
    }
}

void ShakeContext_Init(XYTransformContext *ctx, s16 extentX, s16 extentY, u32 interval, u32 amount);

BOOL ShakeContext_Update(XYTransformContext *ctx);

BOOL ShakeContext_UpdateAndApplyToMon(XYTransformContext *ctx, s16 cx, s16 cy, PokemonSprite *sprite);

void Afterimage_Init(AfterimageContext *ctx, XYTransformContext *transformCtx, XYTransformFunc transformFunc, s16 x, s16 y, u16 delay, u8 count, u8 mode, ManagedSprite *sprite0, ManagedSprite *sprite1, ManagedSprite *sprite2, ManagedSprite *sprite3);

BOOL Afterimage_Update(AfterimageContext *ctx)
{
    int i;
    BOOL active[MAX_AFTERIMAGES];

    for (i = 0; i < MAX_AFTERIMAGES; i++) {
        active[i] = TRUE;
    }

    if (ctx->delay <= ctx->delayCounter) {
        ManagedSprite_SetDrawFlag(ctx->sprites[ctx->activeCount], TRUE);
        ctx->activeCount++;
        ctx->delayCounter = 0;
    }

    if (ctx->activeCount < ctx->count) {
        ctx->delayCounter++;
    }

    for (i = 0; i < ctx->activeCount; i++) {
        active[i] = ctx->transformFunc(&ctx->transforms[i]);

        if (active[i]) {
            if (ctx->mode == AFTERIMAGE_TRANSFORM_POSITION) {
                ManagedSprite_SetPositionXY(ctx->sprites[i], ctx->x + ctx->transforms[i].x, ctx->y + ctx->transforms[i].y);
            } else {
                f32 x, y;
                ScaleLerpContext_GetAffineScale(&ctx->transforms[i], &x, &y);
                ManagedSprite_SetAffineScale(ctx->sprites[i], x, y);
            }
        } else {
            ManagedSprite_SetDrawFlag(ctx->sprites[i], FALSE);
        }
    }

    for (i = 0; i < ctx->count; i++) {
        if (active[i] == TRUE) {
            return TRUE;
        }
    }

    return FALSE;
}

void RevolutionContext_InitOvalRevolutions(XYTransformContext *ctx, int revs, int stepsPerRev)
{
    RevolutionContext_Init(
        ctx,
        DEG_TO_IDX(0),
        DEG_TO_IDX(360),
        DEG_TO_IDX(0),
        DEG_TO_IDX(360),
        REVOLUTION_CONTEXT_OVAL_RADIUS_X,
        REVOLUTION_CONTEXT_OVAL_RADIUS_Y,
        stepsPerRev);

    ctx->data[0] *= revs;
}

void AlphaFadeContext_Update(SysTask *task, void *param)
{
    AlphaFadeContext *ctx = param;

    if (PosLerpContext_Update(&ctx->lerp) == FALSE) {
        ctx->done = TRUE;
        SysTask_Done(task);
    } else {
        if (ctx->lerp.x < 0) {
            ctx->lerp.x = 0;
        }

        if (ctx->lerp.y < 0) {
            ctx->lerp.y = 0;
        }

        G2_ChangeBlendAlpha(ctx->lerp.x, ctx->lerp.y);
    }
}

void AlphaFadeContext_Init(AlphaFadeContext *ctx, s16 startEv1, s16 endEv1, s16 startEv2, s16 endEv2, int steps)
{
    PosLerpContext_Init(&ctx->lerp, startEv1, endEv1, startEv2, endEv2, steps);

    ctx->done = FALSE;
    SysTask_Start(AlphaFadeContext_Update, ctx, 0);
}

BOOL AlphaFadeContext_IsDone(const AlphaFadeContext *ctx)
{
    return ctx->done;
}

void VBlankDMAController_PostVBlank(SysTask *task, void *param)
{
    VBlankDMAController *dmaController = param;

    if (dmaController->doDMA) {
        dmaController->swapBuffers = TRUE;
        dmaController->dmaFunc(dmaController->param);
    } else {
        BufferManager_StopDMA();
    }
}

void VBlankDMAController_OnVBlank(SysTask *task, void *param)
{
    VBlankDMAController *dmaController = param;

    if (dmaController->doDMA && dmaController->swapBuffers) {
        dmaController->swapBufferFunc(dmaController->param);
        dmaController->swapBuffers = FALSE;
    }
}

void VBlankDMAController_Init(VBlankDMAController *dmaController, void *param, VBlankDMAFunc dmaFunc, VBlankDMAFunc swapBuffersFunc)
{
    GF_ASSERT(dmaController);

    dmaController->doDMA = TRUE;
    dmaController->swapBuffers = FALSE;
    dmaController->param = param;
    dmaController->dmaFunc = dmaFunc;
    dmaController->swapBufferFunc = swapBuffersFunc;
    dmaController->postVBlankTask = SysTask_ExecuteAfterVBlank(VBlankDMAController_PostVBlank, dmaController, 0);
    dmaController->onVBlankTask = SysTask_ExecuteOnVBlank(VBlankDMAController_OnVBlank, dmaController, 0);
}

void VBlankDMAController_Deinit(VBlankDMAController *dmaController)
{
    GF_ASSERT(dmaController);

    if (dmaController->postVBlankTask != NULL) {
        SysTask_Done(dmaController->postVBlankTask);
    }

    if (dmaController->onVBlankTask != NULL) {
        SysTask_Done(dmaController->onVBlankTask);
    }

    BufferManager_StopDMA();
}

void VBlankDMAController_DisableDMA(VBlankDMAController *dmaController)
{
    GF_ASSERT(dmaController);
    dmaController->doDMA = FALSE;
}

void CustomBgScrollContext_DoDMAImpl(CustomBgScrollContext *ctx)
{
    const void *buffer = BufferManager_GetReadBuffer(ctx->bufferManager);

    BufferManager_StopDMA();
    BufferManager_StartDMA(buffer, (void *)ctx->offsetReg, sizeof(u32), BUFFER_MANAGER_DMA_TYPE_32BIT);
}

void CustomBgScrollContext_SwapBuffers(void *param)
{
    CustomBgScrollContext *ctx = param;

    BufferManager_SwapBuffers(ctx->bufferManager);
    CustomBgScrollContext_DoDMAImpl(ctx);
}

void CustomBgScrollContext_DoDMA(void *param)
{
    CustomBgScrollContext *ctx = param;
    CustomBgScrollContext_DoDMAImpl(ctx);
}

CustomBgScrollContext *CustomBgScrollContext_New(u32 offsetReg, u32 initValue, enum HeapID heapID)
{
    CustomBgScrollContext *ctx = Heap_Alloc(heapID, sizeof(CustomBgScrollContext));
    memset(ctx, 0, sizeof(CustomBgScrollContext));

    GF_ASSERT(ctx);
    ctx->bufferManager = BufferManager_New(heapID, ctx->buffer1, ctx->buffer2);

    GF_ASSERT(ctx->bufferManager);
    ctx->offsetReg = offsetReg;

    MI_CpuFill32(ctx->buffer1, initValue, sizeof(u32) * HW_LCD_HEIGHT);
    MI_CpuFill32(ctx->buffer2, initValue, sizeof(u32) * HW_LCD_HEIGHT);

    VBlankDMAController_Init(&ctx->dmaController, ctx, CustomBgScrollContext_SwapBuffers, CustomBgScrollContext_DoDMA);

    return ctx;
}

void CustomBgScrollContext_Free(CustomBgScrollContext *ctx)
{
    GF_ASSERT(ctx);

    VBlankDMAController_Deinit(&ctx->dmaController);

    if (ctx->bufferManager != NULL) {
        BufferManager_Delete(ctx->bufferManager);
    }

    Heap_Free(ctx);
}

void *CustomBgScrollContext_GetWriteBuffer(const CustomBgScrollContext *ctx)
{
    GF_ASSERT(ctx);
    return BufferManager_GetWriteBuffer(ctx->bufferManager);
}

void CustomBgScrollContext_Stop(CustomBgScrollContext *ctx)
{
    GF_ASSERT(ctx);
    VBlankDMAController_DisableDMA(&ctx->dmaController);
}

void BgScrollContext_SwapBuffers(void *param)
{
    BgScrollContext *ctx = param;

    ScreenScrollManager_SwapBuffers(ctx->screenScrollMgr);
    ScreenScrollManager_RestartDMA(ctx->screenScrollMgr);
}

void BgScrollContext_DoDMA(void *param)
{
    BgScrollContext *ctx = param;
    ScreenScrollManager_RestartDMA(ctx->screenScrollMgr);
}

BgScrollContext *BgScrollContext_New(u8 startY, u8 endY, u16 angleIncrement, fx32 amplitude, s16 speed, u32 bgID, u32 priority, u32 initValue, enum HeapID heapID)
{
    BgScrollContext *ctx = Heap_Alloc(heapID, sizeof(BgScrollContext));
    GF_ASSERT(ctx);

    memset(ctx, 0, sizeof(BgScrollContext));

    u32 offsetReg = BattleAnimUtil_GetHOffsetRegisterForBg(bgID);
    ctx->screenScrollMgr = ScreenScrollManager_New(heapID);

    ScreenScrollManager_ScrollX(ctx->screenScrollMgr, startY, endY, angleIncrement, amplitude, speed, offsetReg, initValue, priority);
    VBlankDMAController_Init(&ctx->dmaController, ctx, BgScrollContext_SwapBuffers, BgScrollContext_DoDMA);

    return ctx;
}

void BgScrollContext_Free(BgScrollContext *ctx)
{
    GF_ASSERT(ctx);

    VBlankDMAController_Deinit(&ctx->dmaController);

    if (ctx->screenScrollMgr) {
        ScreenScrollManager_Delete(ctx->screenScrollMgr);
    }

    Heap_Free(ctx);
}

void *BgScrollContext_GetWriteBuffer(const BgScrollContext *ctx)
{
    GF_ASSERT(ctx);
    return ScreenScrollManager_GetWriteBuffer(ctx->screenScrollMgr);
}

void BgScrollContext_Stop(BgScrollContext *ctx)
{
    GF_ASSERT(ctx);
    VBlankDMAController_DisableDMA(&ctx->dmaController);
}

u32 BattleAnimUtil_MakeBgOffsetValue(u16 x, u16 y)
{
    return (y << BG_OFFSET_Y_SHIFT) | x;
}

u32 BattleAnimUtil_GetHOffsetRegisterForBg(int bgID)
{
    switch (bgID) {
    case BATTLE_BG_INTERNAL_ID_UNUSED:
        return REG_BG0HOFS_ADDR;
    case BATTLE_BG_INTERNAL_ID_WINDOW:
        return REG_BG1HOFS_ADDR;
    case BATTLE_BG_INTERNAL_ID_BASE:
        return REG_BG2HOFS_ADDR;
    case BATTLE_BG_INTERNAL_ID_EFFECT:
        return REG_BG3HOFS_ADDR;
    }
}

void BattleAnimUtil_GetXYMean(s16 x1, s16 y1, s16 x2, s16 y2, s16 *mx, s16 *my)
{
    *mx = (x1 + x2) / 2;
    *my = (y1 + y2) / 2;
}

void BattleAnimUtil_DistanceBetween(s16 x1, s16 y1, s16 x2, s16 y2, fx32 *distance)
{
    s16 dx = x1 - x2;
    s16 dy = -(y1 - y2);

    *distance = FX_Sqrt((dy * dy + dx * dx) * FX32_ONE);
}

// DO NOT USE THIS FUNCTION, it sucks and is wrong
void BattleAnimUtil_CalcAngleFromPoints(s16 x1, s16 y1, s16 x2, s16 y2, u16 *angle)
{
    s16 dx = x1 - x2;
    s16 ndy = -(y1 - y2);

    *angle = FX_Atan2Idx(ndy * FX32_ONE, dx * FX32_ONE);

    if (*angle > 0 && ndy < 0) {
        *angle = (*angle - DEG_TO_IDX(180)) * 0xFFFF;
    }
}

BOOL BattleAnimUtil_StepValue(int *value, int target, s32 step)
{
    if (step < 0) {
        if (*value + step > target) {
            *value += step;
            return FALSE;
        } else {
            *value = target;
            return TRUE;
        }
    } else {
        if (*value + step < target) {
            *value += step;
            return FALSE;
        } else {
            *value = target;
            return TRUE;
        }
    }

    return TRUE;
}

void PaletteFadeContext_FadeTask(SysTask *task, void *param)
{
    PaletteFadeContext *ctx = param;

    if (ctx->active == FALSE) {
        return;
    }

    if (++ctx->timer >= ctx->stepFrames) {
        ctx->timer = 0;
        PaletteData_Blend(ctx->paletteData, ctx->bufferID, ctx->index, ctx->count, ctx->fraction, ctx->color);

        if (ctx->fraction == ctx->endFrac) {
            ctx->active = FALSE;
        } else {
            s8 newFrac = ctx->fraction + ctx->step;

            if (ctx->step > 0) {
                if (newFrac > ctx->endFrac) {
                    ctx->fraction = ctx->endFrac;
                } else {
                    ctx->fraction += ctx->step;
                }
            } else {
                if (newFrac < ctx->endFrac) {
                    ctx->fraction = ctx->endFrac;
                } else {
                    ctx->fraction += ctx->step;
                }
            }
        }
    }
}

BOOL PaletteFadeContext_IsActive(PaletteFadeContext *ctx)
{
    GF_ASSERT(ctx != NULL);
    return ctx->active;
}

void PaletteFadeContext_Free(PaletteFadeContext *ctx)
{
    GF_ASSERT(ctx != NULL);

    SysTask_Done(ctx->task);
    Heap_Free(ctx);
}

PaletteFadeContext *PaletteFadeContext_New(PaletteData *paletteData, enum HeapID heapID, enum PaletteBufferID bufferID, u16 index, u16 count, s8 stepFrames, s8 step, u8 startFrac, u8 endFrac, u16 color, int priority)
{
    PaletteFadeContext *ctx = Heap_Alloc(heapID, sizeof(PaletteFadeContext));
    GF_ASSERT(ctx != NULL);

    ctx->paletteData = paletteData;
    ctx->bufferID = bufferID;
    ctx->index = index;
    ctx->count = count;
    ctx->color = color;
    ctx->startFrac = startFrac;
    ctx->endFrac = endFrac;
    ctx->fraction = startFrac;
    ctx->stepFrames = stepFrames;
    ctx->timer = stepFrames;

    if (ctx->startFrac < ctx->endFrac) {
        ctx->step = step;
    } else {
        ctx->step = -step;
    }

    ctx->active = TRUE;
    ctx->task = SysTask_Start(PaletteFadeContext_FadeTask, ctx, priority);

    return ctx;
}

void BattleAnimUtil_ConvertColorsToGrayscale(u16 *colors, u16 colorCount)
{
    for (int i = 0; i < colorCount; i++) {
        int r = GX_RGB_R(*colors);
        int g = GX_RGB_G(*colors);
        int b = GX_RGB_B(*colors);
        u32 y = RGB_TO_GRAYSCALE(r, g, b);
        *colors = (u16)((y << 10) | (y << 5) | y);
        colors++;
    }
}

void BattleAnimUtil_MakeBgPalsGrayscale(BattleAnimSystem *system)
{
    PaletteData *paletteData = BattleAnimSystem_GetPaletteData(system);
    u16 *buffer = PaletteData_GetFadedBuffer(paletteData, PLTTBUF_MAIN_BG);

    if (BattleAnimSystem_IsContest(system) == TRUE) {
        BattleAnimUtil_ConvertColorsToGrayscale(buffer, PALETTE_SIZE * 3);
    } else {
        BattleAnimUtil_ConvertColorsToGrayscale(buffer, PALETTE_SIZE * BATTLE_BG_PALETTE_MON_SPRITE);
    }
}

void BattleAnimUtil_ReturnBgPalsToNormal(BattleAnimSystem *system)
{
    PaletteData *paletteData = BattleAnimSystem_GetPaletteData(system);

    if (BattleAnimSystem_IsContest(system) == TRUE) {
        PaletteData_CopyBuffer(paletteData, PLTTBUF_MAIN_BG, 0, PLTTBUF_MAIN_BG, 0, PALETTE_SIZE_BYTES * 3);
    } else {
        PaletteData_CopyBuffer(paletteData, PLTTBUF_MAIN_BG, 0, PLTTBUF_MAIN_BG, 0, PALETTE_SIZE_BYTES * BATTLE_BG_PALETTE_MON_SPRITE);
    }
}
