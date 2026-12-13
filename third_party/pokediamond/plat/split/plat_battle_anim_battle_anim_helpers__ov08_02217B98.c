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

static void BattleAnimUtil_ConvertColorsToGrayscale(u16 *colors, u16 colorCount);

extern const Point2D sBattleAnimBattlerPositions[2][6];

void BattleAnimUtil_GetBattlerTypeDefaultPos2(int isDoubles, int battlerType, s16 *px, s16 *py);

void BattleAnimUtil_GetBattlerDefaultPos2(BattleAnimSystem *system, int battler, s16 *px, s16 *py);

s16 BattleAnimUtil_GetBattlerPos(BattleAnimSystem *system, int battler, enum BattleAnimPositionType posType)
{
    int isDoubles;
    int battlerType = BattleAnimUtil_GetBattlerType(system, battler);

    if (BattleAnimSystem_IsDoubleBattle(system) == TRUE) {
        isDoubles = TRUE;
    } else {
        isDoubles = FALSE;
    }

    if (BattleAnimSystem_IsContest(system) == TRUE) {
        battlerType += 2;
    }

    switch (posType) {
    case BATTLE_ANIM_POSITION_MON_X:
    case BATTLE_ANIM_POSITION_PARTICLE_X:
        return sBattleAnimBattlerPositions[isDoubles][battlerType].x;
    case BATTLE_ANIM_POSITION_MON_Y:
    case BATTLE_ANIM_POSITION_PARTICLE_Y:
        return sBattleAnimBattlerPositions[isDoubles][battlerType].y;
    }

    GF_ASSERT(FALSE);
    return 0;
}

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
