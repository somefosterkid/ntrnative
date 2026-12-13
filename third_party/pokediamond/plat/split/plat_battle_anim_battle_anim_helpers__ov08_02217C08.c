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

u8 BattleAnimUtil_GetSpritePalette(ManagedSprite *sprite)
{
    return PlttTransfer_GetPlttOffset(Sprite_GetPaletteProxy(sprite->sprite), NNS_G2D_VRAM_TYPE_2DMAIN);
}

int BattleAnimUtil_GetTransformDirectionX(BattleAnimSystem *system, int battler)
{
    int dir = 1;

    enum Battler side = BattleAnimUtil_GetBattlerSide(system, battler);
    if (BattleAnimSystem_IsContest(system)) {
        if (side == BTLSCR_PLAYER) {
            dir = -1;
        }
    } else {
        if (side == BTLSCR_ENEMY) {
            dir = -1;
        }
    }

    return dir;
}

int BattleAnimUtil_GetTransformDirectionY(BattleAnimSystem *system, int battler)
{
    int dir = 1;

    enum Battler side = BattleAnimUtil_GetBattlerSide(system, battler);
    if (side == BTLSCR_ENEMY) {
        dir = -1;
    }

    return dir;
}

fx32 BattleAnimMath_GetStepSize(fx32 start, fx32 end, u32 steps)
{
    return FX_Div(end - start, steps << FX32_SHIFT);
}

u32 BattleAnimUtil_GetRequiredSteps(fx32 a, fx32 b, fx32 stepSize)
{
    fx32 steps = FX_Div(b - a, stepSize);
    fx32 fractional = FX_Modf(steps, &steps);

    if (fractional) {
        steps += FX32_ONE;
    }

    steps = MATH_ABS(steps);

    return steps >> FX32_SHIFT;
}

void XYTransformContext_ApplyPosOffsetToSprite(XYTransformContext *ctx, ManagedSprite *sprite, s16 cx, s16 cy)
{
    ManagedSprite_SetPositionXY(sprite, cx + ctx->x, cy + ctx->y);
}

void ScaleLerpContext_ApplyToSprite(XYTransformContext *ctx, ManagedSprite *sprite)
{
    f32 scaleX, scaleY;
    ScaleLerpContext_GetAffineScale(ctx, &scaleX, &scaleY);
    ManagedSprite_SetAffineScale(sprite, scaleX, scaleY);
}

void XYTransformContext_ApplyPosOffsetToMon(XYTransformContext *ctx, PokemonSprite *sprite, s16 cx, s16 cy)
{
    PokemonSprite_SetAttribute(sprite, MON_SPRITE_X_CENTER, cx + ctx->x);
    PokemonSprite_SetAttribute(sprite, MON_SPRITE_Y_CENTER, cy + ctx->y);
}

void ScaleLerpContext_ApplyToMon(XYTransformContext *ctx, PokemonSprite *sprite)
{
    PokemonSprite_SetAttribute(sprite, MON_SPRITE_SCALE_X, ctx->x);
    PokemonSprite_SetAttribute(sprite, MON_SPRITE_SCALE_Y, ctx->y);
}

void RevolutionContext_Init(XYTransformContext *ctx, u16 sx, u16 ex, u16 sy, u16 ey, fx32 rx, fx32 ry, int steps)
{
    ctx->data[XY_PARAM_REV_STEPS] = steps;
    ctx->data[XY_PARAM_REV_CUR_X] = sx;
    ctx->data[XY_PARAM_REV_RADIUS_X] = rx;
    ctx->data[XY_PARAM_REV_CUR_Y] = sy;
    ctx->data[XY_PARAM_REV_RADIUS_Y] = ry;
    ctx->data[XY_PARAM_REV_STEP_SIZE_X] = (ex - sx) / steps;
    ctx->data[XY_PARAM_REV_STEP_SIZE_Y] = (ey - sy) / steps;
}

void RevolutionContext_InitWithStepSize(XYTransformContext *ctx, u16 sx, u16 ex, u16 sy, u16 ey, fx32 rx, fx32 ry, u16 stepSizeX)
{
    s16 stepSizeSigned;

    GF_ASSERT(ctx);

    if (sx > ex) {
        stepSizeX = -stepSizeX;
    }

    stepSizeSigned = stepSizeX;

    ctx->data[XY_PARAM_REV_STEPS] = BattleAnimUtil_GetRequiredSteps(sx * FX32_ONE, ex * FX32_ONE, stepSizeSigned * FX32_ONE);
    ctx->data[XY_PARAM_REV_CUR_X] = sx;
    ctx->data[XY_PARAM_REV_RADIUS_X] = rx;
    ctx->data[XY_PARAM_REV_CUR_Y] = sy;
    ctx->data[XY_PARAM_REV_RADIUS_Y] = ry;
    ctx->data[XY_PARAM_REV_STEP_SIZE_X] = stepSizeSigned;
    ctx->data[XY_PARAM_REV_STEP_SIZE_Y] = (ey - sy) / ctx->data[XY_PARAM_REV_STEPS];
}

BOOL RevolutionContext_Update(XYTransformContext *ctx)
{
    GF_ASSERT(ctx);

    if (ctx->data[XY_PARAM_REV_STEPS]) {
        ctx->data[XY_PARAM_REV_CUR_X] += ctx->data[XY_PARAM_REV_STEP_SIZE_X];
        ctx->data[XY_PARAM_REV_CUR_Y] += ctx->data[XY_PARAM_REV_STEP_SIZE_Y];

        ctx->data[XY_PARAM_REV_CUR_X] &= 0xFFFF;
        ctx->data[XY_PARAM_REV_CUR_Y] &= 0xFFFF;

        ctx->data[XY_PARAM_REV_STEPS]--;

        ctx->x = FX_Mul(FX_SinIdx(ctx->data[XY_PARAM_REV_CUR_X]), ctx->data[XY_PARAM_REV_RADIUS_X]) >> FX32_SHIFT;
        ctx->y = FX_Mul(FX_CosIdx(ctx->data[XY_PARAM_REV_CUR_Y]), ctx->data[XY_PARAM_REV_RADIUS_Y]) >> FX32_SHIFT;

        return TRUE;
    }

    return FALSE;
}

BOOL RevolutionContext_UpdateAndApplyToSprite(XYTransformContext *ctx, s16 cx, s16 cy, ManagedSprite *sprite)
{
    if (RevolutionContext_Update(ctx)) {
        XYTransformContext_ApplyPosOffsetToSprite(ctx, sprite, cx, cy);
        return TRUE;
    }

    return FALSE;
}

BOOL RevolutionContext_UpdateAndApplyToMon(XYTransformContext *ctx, s16 cx, s16 cy, PokemonSprite *sprite)
{
    if (RevolutionContext_Update(ctx)) {
        RevolutionContext_Apply(ctx, sprite, cx, cy);
        return TRUE;
    }

    return FALSE;
}

void PosLerpContext_Init(XYTransformContext *ctx, s16 sx, s16 ex, s16 sy, s16 ey, u16 steps)
{
    GF_ASSERT(ctx);

    ctx->x = sx;
    ctx->y = sy;
    ctx->data[XY_PARAM_STEPS] = steps;
    ctx->data[XY_PARAM_STEP_SIZE_X] = BattleAnimMath_GetStepSize(sx * FX32_ONE, ex * FX32_ONE, steps);
    ctx->data[XY_PARAM_STEP_SIZE_Y] = BattleAnimMath_GetStepSize(sy * FX32_ONE, ey * FX32_ONE, steps);
    ctx->data[XY_PARAM_CUR_X] = sx * FX32_ONE;
    ctx->data[XY_PARAM_CUR_Y] = sy * FX32_ONE;
}

BOOL PosLerpContext_Update(XYTransformContext *ctx)
{
    GF_ASSERT(ctx);

    if (ctx->data[XY_PARAM_STEPS]) {
        ctx->data[XY_PARAM_CUR_X] += ctx->data[XY_PARAM_STEP_SIZE_X];
        ctx->data[XY_PARAM_CUR_Y] += ctx->data[XY_PARAM_STEP_SIZE_Y];
        ctx->x = ctx->data[XY_PARAM_CUR_X] >> FX32_SHIFT;
        ctx->y = ctx->data[XY_PARAM_CUR_Y] >> FX32_SHIFT;
        ctx->data[XY_PARAM_STEPS]--;

        return TRUE;
    }

    return FALSE;
}

BOOL PosLerpContext_UpdateAndApplyToSprite(XYTransformContext *ctx, ManagedSprite *sprite)
{
    if (PosLerpContext_Update(ctx)) {
        XYTransformContext_ApplyPosOffsetToSprite(ctx, sprite, 0, 0);
        return TRUE;
    }

    return FALSE;
}

BOOL PosLerpContext_UpdateAndApplyToMon(XYTransformContext *ctx, PokemonSprite *sprite)
{
    if (PosLerpContext_Update(ctx)) {
        XYTransformContext_ApplyPosOffsetToMon(ctx, sprite, 0, 0);
        return TRUE;
    }

    return FALSE;
}

void XYTransformContext_InitParabolic(XYTransformContext *linear, XYTransformContext *revs, s16 sx, s16 ex, s16 sy, s16 ey, u16 frames, fx32 arcRadius)
{
    PosLerpContext_Init(linear, sx, ex, sy, ey, frames);
    revs->x = 0;
    revs->y = 0;
    RevolutionContext_Init(revs, 0, 0, DEG_TO_IDX(90), DEG_TO_IDX(270), 0, arcRadius, frames);
}

BOOL XYTransformContext_UpdateParabolic(XYTransformContext *linear, XYTransformContext *revs)
{
    GF_ASSERT(linear);
    GF_ASSERT(revs);

    BOOL linearActive = PosLerpContext_Update(linear);
    BOOL revsActive = RevolutionContext_Update(revs);

    linear->x += revs->x;
    linear->y += revs->y;

    if (linearActive == revsActive && linearActive == FALSE) {
        return FALSE;
    }

    return TRUE;
}

BOOL XYTransformContext_UpdateAndApplyParabolic(XYTransformContext *linear, XYTransformContext *revs, ManagedSprite *sprite)
{
    if (XYTransformContext_UpdateParabolic(linear, revs)) {
        XYTransformContext_ApplyPosOffsetToSprite(linear, sprite, 0, 0);
        return TRUE;
    }

    return FALSE;
}

void ValueLerpContext_Init(ValueLerpContext *ctx, s32 start, s32 end, u32 steps)
{
    GF_ASSERT(ctx);

    ctx->value = start;
    ctx->data[VALUE_PARAM_STEPS] = steps;
    ctx->data[VALUE_PARAM_STEP_SIZE] = BattleAnimMath_GetStepSize(start * FX32_ONE, end * FX32_ONE, steps) >> FX32_SHIFT;
}

void ValueLerpContext_InitFX32(ValueLerpContext *ctx, s16 start, s16 end, u32 steps)
{
    GF_ASSERT(ctx);

    ctx->value = start;
    ctx->data[VALUE_PARAM_FX32_STEPS] = steps;
    ctx->data[VALUE_PARAM_FX32_STEP_SIZE] = BattleAnimMath_GetStepSize(start * FX32_ONE, end * FX32_ONE, steps);
    ctx->data[VALUE_PARAM_FX32_CUR_ANGLE] = start * FX32_ONE;
}

BOOL ValueLerpContext_Update(ValueLerpContext *ctx)
{
    GF_ASSERT(ctx);

    if (ctx->data[VALUE_PARAM_STEPS]) {
        ctx->value += ctx->data[VALUE_PARAM_STEP_SIZE];
        ctx->data[VALUE_PARAM_STEPS]--;

        return TRUE;
    }

    return FALSE;
}

BOOL ValueLerpContext_UpdateFX32(ValueLerpContext *ctx)
{
    GF_ASSERT(ctx);

    if (ctx->data[VALUE_PARAM_FX32_STEPS]) {
        ctx->data[VALUE_PARAM_FX32_CUR_ANGLE] += ctx->data[VALUE_PARAM_FX32_STEP_SIZE];
        ctx->value = ctx->data[VALUE_PARAM_FX32_CUR_ANGLE] >> FX32_SHIFT;
        ctx->data[VALUE_PARAM_FX32_STEPS]--;

        return TRUE;
    }

    return FALSE;
}

void ValueLerpContext_InitSinusoidal(ValueLerpContext *ctx, u16 start, u16 end, fx32 amplitude, u32 steps)
{
    ctx->data[VALUE_PARAM_COS_STEPS] = steps;
    ctx->data[VALUE_PARAM_COS_CUR_ANGLE] = start;
    ctx->data[VALUE_PARAM_COS_AMPLITUDE] = amplitude;
    ctx->data[VALUE_PARAM_COS_STEP_SIZE] = (end - start) / steps;
}

BOOL ValueLerpContext_UpdateSinusoidal(ValueLerpContext *ctx)
{
    GF_ASSERT(ctx);

    if (ctx->data[VALUE_PARAM_COS_STEPS]) {
        ctx->data[VALUE_PARAM_COS_CUR_ANGLE] += ctx->data[VALUE_PARAM_COS_STEP_SIZE];
        ctx->data[VALUE_PARAM_COS_CUR_ANGLE] &= 0xFFFF;
        ctx->data[VALUE_PARAM_COS_STEPS]--;
        ctx->value = FX_Mul(FX_CosIdx(ctx->data[VALUE_PARAM_COS_CUR_ANGLE]), ctx->data[VALUE_PARAM_COS_AMPLITUDE]) >> FX32_SHIFT;

        return TRUE;
    }

    return FALSE;
}

// SCALE and REFERENCE are percentages, e.g. 100 for "normal" scale
#define RELATIVE_SCALE(SCALE, REFERENCE) ((SCALE * MON_AFFINE_SCALE(1)) / REFERENCE)

void ScaleLerpContext_Init(XYTransformContext *ctx, s16 startScale, s16 refScale, s16 endScale, u32 steps)
{
    GF_ASSERT(ctx);

    ctx->data[XY_PARAM_STEPS] = steps;
    ctx->data[XY_PARAM_STEP_SIZE] = BattleAnimMath_GetStepSize(
        RELATIVE_SCALE(startScale, refScale) * FX32_ONE,
        RELATIVE_SCALE(endScale, refScale) * FX32_ONE,
        steps);

    ctx->x = RELATIVE_SCALE(startScale, refScale);
    ctx->y = RELATIVE_SCALE(startScale, refScale);
    ctx->data[XY_PARAM_CUR_X] = ctx->x * FX32_ONE;
    ctx->data[XY_PARAM_CUR_Y] = ctx->y * FX32_ONE;
}

BOOL ScaleLerpContext_Update(XYTransformContext *ctx)
{
    GF_ASSERT(ctx);

    if (ctx->data[XY_PARAM_STEPS]) {
        ctx->data[XY_PARAM_STEPS]--;
        ctx->data[XY_PARAM_CUR_X] += ctx->data[XY_PARAM_STEP_SIZE];
        ctx->data[XY_PARAM_CUR_Y] += ctx->data[XY_PARAM_STEP_SIZE];
        ctx->x = (ctx->data[XY_PARAM_CUR_X] >> FX32_SHIFT);
        ctx->y = (ctx->data[XY_PARAM_CUR_Y] >> FX32_SHIFT);

        return TRUE;
    }

    return FALSE;
}

void ScaleLerpContext_InitXY(XYTransformContext *ctx, s16 sx, s16 ex, s16 sy, s16 ey, s16 ref, u32 steps)
{
    GF_ASSERT(ctx);

    ctx->data[XY_PARAM_STEPS] = steps;
    ctx->data[XY_PARAM_STEP_SIZE_X] = BattleAnimMath_GetStepSize(
        RELATIVE_SCALE(sx, ref) * FX32_ONE,
        RELATIVE_SCALE(ex, ref) * FX32_ONE,
        steps);
    ctx->data[XY_PARAM_STEP_SIZE_Y] = BattleAnimMath_GetStepSize(
        RELATIVE_SCALE(sy, ref) * FX32_ONE,
        RELATIVE_SCALE(ey, ref) * FX32_ONE,
        steps);

    ctx->x = RELATIVE_SCALE(sx, ref);
    ctx->y = RELATIVE_SCALE(sy, ref);
    ctx->data[XY_PARAM_CUR_X] = ctx->x * FX32_ONE;
    ctx->data[XY_PARAM_CUR_Y] = ctx->y * FX32_ONE;
}

BOOL ScaleLerpContext_UpdateXY(XYTransformContext *ctx)
{
    GF_ASSERT(ctx);

    if (ctx->data[XY_PARAM_STEPS]) {
        ctx->data[XY_PARAM_STEPS]--;
        ctx->data[XY_PARAM_CUR_X] += ctx->data[XY_PARAM_STEP_SIZE_X];
        ctx->data[XY_PARAM_CUR_Y] += ctx->data[XY_PARAM_STEP_SIZE_Y];
        ctx->x = (ctx->data[XY_PARAM_CUR_X] >> FX32_SHIFT);
        ctx->y = (ctx->data[XY_PARAM_CUR_Y] >> FX32_SHIFT);

        return TRUE;
    }

    return FALSE;
}

void ScaleLerpContext_GetAffineScale(XYTransformContext *ctx, f32 *px, f32 *py)
{
    *px = (1.0f * ctx->x) / MON_AFFINE_SCALE(1);
    *py = (1.0f * ctx->y) / MON_AFFINE_SCALE(1);
}

// This function calculates a vertical offset to be applied to a pokemon sprites
// Y position when the sprite is scaled, to ensure that the sprite appears
// anchored to the ground. This is necessary because scaling a sprite
// scales it from its center, which would otherwise cause the sprite to
// appear to float above the ground when scaled up, or sink below the ground
// when scaled down.
s16 BattleAnimUtil_GetGroundAnchoredScaleOffset(s16 baseY, int height, fx32 scaleY)
{
    // Calculate the available height for the sprite to scale within
    // The 2x multiplier accounts for the fact that scaling goes
    // in both directions (up and down)
    fx32 availableHeight = (MON_SPRITE_FRAME_HEIGHT - (height * 2)) * FX32_ONE;

    // Base scale (reference scale) is 1.0, i.e. 100%
    fx32 baseScale = FX32_CONST(MON_AFFINE_SCALE(1));

    // Scales the available height by the scale factor
    fx32 scaledAvailableHeight = FX_Mul(availableHeight, scaleY);

    // Calculates the scaled height relative to the base scale
    fx32 relativeScaledHeight = FX_Div(scaledAvailableHeight, baseScale);

    // The difference between the available height and the scaled height
    fx32 scaledHeightDiff = (availableHeight - relativeScaledHeight);

    fx32 fractionalPart;
    fx32 integerPart = FX_Modf(scaledHeightDiff, &fractionalPart);

    // Adjust the integer part to ensure proper rounding
    if (integerPart) {
        integerPart += FX32_HALF;
    }

    scaledHeightDiff = fractionalPart + integerPart;

    // Finally, divide by half the height difference to get the offset
    return (scaledHeightDiff >> FX32_SHIFT) / 2;
}

void BattleAnimUtil_SetPokemonSpriteAnchoredPosition(PokemonSprite *sprite, s16 y, s16 height, fx32 scale, enum BattleAnimAnchorType anchor)
{
    s16 offset = BattleAnimUtil_GetGroundAnchoredScaleOffset(y, height, scale);

    if (anchor == BATTLE_ANIM_ANCHOR_TOP) {
        offset *= -1;
        y -= height;
    }

    PokemonSprite_SetAttribute(sprite, MON_SPRITE_Y_CENTER, y + offset);
}

void BattleAnimUtil_SetSpriteAnchoredPosition(ManagedSprite *sprite, s16 y, s16 height, fx32 scale, enum BattleAnimAnchorType anchor)
{
    s16 offset = BattleAnimUtil_GetGroundAnchoredScaleOffset(y, height, scale);

    if (anchor == BATTLE_ANIM_ANCHOR_TOP) {
        offset *= -1;
        y -= height;
    }

    s16 curX, curY;
    ManagedSprite_GetPositionXY(sprite, &curX, &curY);
    ManagedSprite_SetPositionXY(sprite, curX, y + offset);
}

BOOL ScaleLerpContext_UpdateAndApplyToSprite(XYTransformContext *ctx, ManagedSprite *sprite)
{
    if (ScaleLerpContext_Update(ctx)) {
        ScaleLerpContext_ApplyToSprite(ctx, sprite);
        return TRUE;
    }

    return FALSE;
}

BOOL ScaleLerpContext_UpdateAndApplyToMon(XYTransformContext *ctx, PokemonSprite *sprite)
{
    if (ScaleLerpContext_Update(ctx)) {
        ScaleLerpContext_ApplyToMon(ctx, sprite);
        return TRUE;
    }

    return FALSE;
}

BOOL ScaleLerpContext_UpdateXYAndApplyToMon(XYTransformContext *ctx, PokemonSprite *sprite)
{
    if (ScaleLerpContext_UpdateXY(ctx)) {
        ScaleLerpContext_ApplyToMon(ctx, sprite);
        return TRUE;
    }

    return FALSE;
}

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

void ShakeContext_Init(XYTransformContext *ctx, s16 extentX, s16 extentY, u32 interval, u32 amount)
{
    GF_ASSERT(ctx);

    ctx->data[XY_PARAM_SHAKE_COUNTER] = interval;
    ctx->data[XY_PARAM_SHAKE_INTERVAL] = interval;
    ctx->data[XY_PARAM_SHAKE_REMAINING] = amount;
    ctx->data[XY_PARAM_SHAKE_CYCLE] = 0;
    ctx->data[XY_PARAM_SHAKE_EXTENT_X] = extentX;
    ctx->data[XY_PARAM_SHAKE_EXTENT_Y] = extentY;
    ctx->data[XY_PARAM_SHAKE_PREV_X] = -extentX;
    ctx->data[XY_PARAM_SHAKE_PREV_Y] = -extentY;
    ctx->x = 0;
    ctx->y = 0;
}

BOOL ShakeContext_Update(XYTransformContext *ctx)
{
    GF_ASSERT(ctx);

    if (ctx->data[XY_PARAM_SHAKE_REMAINING]) {
        ctx->data[XY_PARAM_SHAKE_COUNTER]++;

        if (ctx->data[XY_PARAM_SHAKE_COUNTER] >= ctx->data[XY_PARAM_SHAKE_INTERVAL]) {
            ctx->data[XY_PARAM_SHAKE_COUNTER] = 0;

            ShakeContext_FlipPosition(&ctx->x, &ctx->data[XY_PARAM_SHAKE_PREV_X], ctx->data[XY_PARAM_SHAKE_EXTENT_X]);
            ShakeContext_FlipPosition(&ctx->y, &ctx->data[XY_PARAM_SHAKE_PREV_Y], ctx->data[XY_PARAM_SHAKE_EXTENT_Y]);

            if (++ctx->data[XY_PARAM_SHAKE_CYCLE] >= MAX_CYCLES_PER_SHAKE) {
                ctx->data[XY_PARAM_SHAKE_CYCLE] = 0;
                ctx->data[XY_PARAM_SHAKE_REMAINING]--;
            }
        }

        return TRUE;
    }

    return FALSE;
}

BOOL ShakeContext_UpdateAndApplyToMon(XYTransformContext *ctx, s16 cx, s16 cy, PokemonSprite *sprite)
{
    if (ShakeContext_Update(ctx)) {
        XYTransformContext_ApplyPosOffsetToMon(ctx, sprite, cx, cy);
        return TRUE;
    }

    return FALSE;
}

void Afterimage_Init(AfterimageContext *ctx, XYTransformContext *transformCtx, XYTransformFunc transformFunc, s16 x, s16 y, u16 delay, u8 count, u8 mode, ManagedSprite *sprite0, ManagedSprite *sprite1, ManagedSprite *sprite2, ManagedSprite *sprite3);

BOOL Afterimage_Update(AfterimageContext *ctx);

void RevolutionContext_InitOvalRevolutions(XYTransformContext *ctx, int revs, int stepsPerRev);

void AlphaFadeContext_Update(SysTask *task, void *param);

void AlphaFadeContext_Init(AlphaFadeContext *ctx, s16 startEv1, s16 endEv1, s16 startEv2, s16 endEv2, int steps);

BOOL AlphaFadeContext_IsDone(const AlphaFadeContext *ctx);

void VBlankDMAController_PostVBlank(SysTask *task, void *param);

void VBlankDMAController_OnVBlank(SysTask *task, void *param);

void VBlankDMAController_Init(VBlankDMAController *dmaController, void *param, VBlankDMAFunc dmaFunc, VBlankDMAFunc swapBuffersFunc);

void VBlankDMAController_Deinit(VBlankDMAController *dmaController);

void VBlankDMAController_DisableDMA(VBlankDMAController *dmaController);

void CustomBgScrollContext_DoDMAImpl(CustomBgScrollContext *ctx);

void CustomBgScrollContext_SwapBuffers(void *param);

void CustomBgScrollContext_DoDMA(void *param);

CustomBgScrollContext *CustomBgScrollContext_New(u32 offsetReg, u32 initValue, enum HeapID heapID);

void CustomBgScrollContext_Free(CustomBgScrollContext *ctx);

void *CustomBgScrollContext_GetWriteBuffer(const CustomBgScrollContext *ctx);

void CustomBgScrollContext_Stop(CustomBgScrollContext *ctx);

void BgScrollContext_SwapBuffers(void *param);

void BgScrollContext_DoDMA(void *param);

BgScrollContext *BgScrollContext_New(u8 startY, u8 endY, u16 angleIncrement, fx32 amplitude, s16 speed, u32 bgID, u32 priority, u32 initValue, enum HeapID heapID);

void BgScrollContext_Free(BgScrollContext *ctx);

void *BgScrollContext_GetWriteBuffer(const BgScrollContext *ctx);

void BgScrollContext_Stop(BgScrollContext *ctx);

u32 BattleAnimUtil_MakeBgOffsetValue(u16 x, u16 y);

u32 BattleAnimUtil_GetHOffsetRegisterForBg(int bgID);

void BattleAnimUtil_GetXYMean(s16 x1, s16 y1, s16 x2, s16 y2, s16 *mx, s16 *my);

void BattleAnimUtil_DistanceBetween(s16 x1, s16 y1, s16 x2, s16 y2, fx32 *distance);

// DO NOT USE THIS FUNCTION, it sucks and is wrong
void BattleAnimUtil_CalcAngleFromPoints(s16 x1, s16 y1, s16 x2, s16 y2, u16 *angle);

BOOL BattleAnimUtil_StepValue(int *value, int target, s32 step);

void PaletteFadeContext_FadeTask(SysTask *task, void *param);

BOOL PaletteFadeContext_IsActive(PaletteFadeContext *ctx);

void PaletteFadeContext_Free(PaletteFadeContext *ctx);

PaletteFadeContext *PaletteFadeContext_New(PaletteData *paletteData, enum HeapID heapID, enum PaletteBufferID bufferID, u16 index, u16 count, s8 stepFrames, s8 step, u8 startFrac, u8 endFrac, u16 color, int priority);

void BattleAnimUtil_ConvertColorsToGrayscale(u16 *colors, u16 colorCount);

void BattleAnimUtil_MakeBgPalsGrayscale(BattleAnimSystem *system);

void BattleAnimUtil_ReturnBgPalsToNormal(BattleAnimSystem *system);
