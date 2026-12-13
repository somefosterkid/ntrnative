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

void EncounterEffect_Flash(enum Screen screen, u32 screenFlashColor, u32 otherScreenFlashColor, BOOL *done, u32 numFlashes);

void EncounterEffect_FlashTask(SysTask *task, void *param);

BOOL EncounterEffect_GetHBlankFlag(EncounterEffect *encEffect);

void LinearInterpolationTaskS32_Init(LinearInterpolationTaskS32 *task, int start, int end, int numSteps);

BOOL LinearInterpolationTaskS32_Update(LinearInterpolationTaskS32 *task);

void LinearInterpolationTaskFX32_Init(LinearInterpolationTaskFX32 *task, fx32 startValue, fx32 endValue, int numSteps);

BOOL LinearInterpolationTaskFX32_Update(LinearInterpolationTaskFX32 *task);

void QuadraticInterpolationTaskFX32_Init(QuadraticInterpolationTaskFX32 *task, fx32 startValue, fx32 endValue, fx32 initialRate, int numSteps);

BOOL QuadraticInterpolationTaskFX32_Update(QuadraticInterpolationTaskFX32 *task);

void BrightnessFadeTask_ApplyBrightnessToScreen(enum Screen screen, int brightness);

void BrightnessFadeTask_Init(BrightnessFadeTask *task, s32 startValue, s32 endValue, s32 screen, s32 sync);

BOOL BrightnessFadeTask_Update(BrightnessFadeTask *task);

void BrightnessFadeTask_SetBrightness(SysTask *task, void *param);

ScreenSliceEffect *ScreenSliceEffect_New(void);

void ScreenSliceEffect_Delete(ScreenSliceEffect *efx);

void EncounterEffect_ScreenSlice(EncounterEffect *encEffect, ScreenSliceEffect *screenSliceEfx, u8 pixelsPerSlice, u32 numSteps, fx32 startX, fx32 endX, fx32 initialSpeed);

void ScreenSliceEffect_CreateTasks(SysTask *task, void *param);

void ScreenSliceEffect_Modify(EncounterEffect *encEffect, ScreenSliceEffect *screenSliceEfx, u8 pixelsPerSlice, u32 numSteps, fx32 startX, fx32 endX, fx32 initialSpeed);

void ScreenSliceSystem_VBlankCallback(SysTask *task, void *param);

void ScreenSliceEffect_Finish(ScreenSliceEffect *screenSliceEfx);

void ScreenSliceEffect_HBlankCallback(HBlankTask *task, void *param);

ScreenSplitEffect *ScreenSplitEffect_New(void);

void ScreenSplitEffect_Delete(ScreenSplitEffect *screenSplitEfx);

void EncounterEffect_ScreenSplit(EncounterEffect *encEffect, ScreenSplitEffect *screenSplitEfx, u32 numSteps, fx32 initialSpeedX, fx32 initialSpeedY);

void ScreenSplitEffect_SetupTasks(SysTask *task, void *param);

void ScreenSplitEffect_VBlankCallback(SysTask *task, void *param);

void ScreenSplitEffect_HBlankCallback(HBlankTask *task, void *param);

void ScreenSplitEffect_Finish(ScreenSplitEffect *screenSplitEfx);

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

UnkStruct_ov5_021DE6BC *ov5_021DE6A4(u32 heapID)
{
    UnkStruct_ov5_021DE6BC *v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov5_021DE6BC));
    memset(v0, 0, sizeof(UnkStruct_ov5_021DE6BC));

    return v0;
}

void ov5_021DE6BC(UnkStruct_ov5_021DE6BC *param0)
{
    Heap_Free(param0);
}

void ov5_021DE6C4(UnkStruct_ov5_021DE6BC *param0, int param1, int param2, int param3, int param4, int param5, Window *param6, u32 param7, u32 param8, u8 param9)
{
    GF_ASSERT(param0->unk_2E == 0);

    LinearInterpolationTaskS32_Init(&param0->unk_00, param1, param2, param5);
    LinearInterpolationTaskS32_Init(&param0->unk_14, param3, param4, param5);

    param0->unk_28 = param6;
    param0->unk_2C = param7;
    param0->unk_2D = param8;
    param0->unk_2F = param9;
    param0->unk_2E = 1;
}

BOOL ov5_021DE71C(UnkStruct_ov5_021DE6BC *param0)
{
    BOOL v0;
    s16 v1, v2, v3, v4;

    if (param0->unk_2E == 0) {
        return 1;
    }

    v0 = LinearInterpolationTaskS32_Update(&param0->unk_00);
    LinearInterpolationTaskS32_Update(&param0->unk_14);

    v3 = param0->unk_00.currentValue - (param0->unk_2C / 2);
    v1 = param0->unk_14.currentValue - (param0->unk_2D / 2);
    v4 = v3 + param0->unk_2C;
    v2 = v1 + param0->unk_2D;

    ov5_021DE89C(param0->unk_28, v1, v2, v3, v4, param0->unk_2F);

    return v0;
}

UnkStruct_ov5_021DE79C *ov5_021DE784(u32 heapID)
{
    UnkStruct_ov5_021DE79C *v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov5_021DE79C));

    memset(v0, 0, sizeof(UnkStruct_ov5_021DE79C));
    return v0;
}

void ov5_021DE79C(UnkStruct_ov5_021DE79C *param0)
{
    Heap_Free(param0);
}

void ov5_021DE7A4(UnkStruct_ov5_021DE79C *param0, int param1, int param2, int param3, int param4, int param5, Window *param6, u32 param7, u32 param8, u8 param9)
{
    GF_ASSERT(param0->unk_2E == 0);

    LinearInterpolationTaskS32_Init(&param0->unk_00, param1, param2, param5);
    LinearInterpolationTaskS32_Init(&param0->unk_14, param3, param4, param5);

    param0->unk_28 = param6;
    param0->unk_2C = param7;
    param0->unk_2D = param8;
    param0->unk_2F = param9;
    param0->unk_2E = 1;
}

BOOL ov5_021DE7FC(UnkStruct_ov5_021DE79C *param0)
{
    BOOL v0;
    s16 v1, v2, v3, v4;

    if (param0->unk_2E == 0) {
        return 1;
    }

    v3 = param0->unk_00.currentValue - (param0->unk_2C / 2);
    v1 = param0->unk_14.currentValue - (param0->unk_2D / 2);
    v4 = v3 + param0->unk_2C;
    v2 = v1 + param0->unk_2D;

    ov5_021DE89C(param0->unk_28, v1, v2, v3, v4, 0);
    v0 = LinearInterpolationTaskS32_Update(&param0->unk_00);
    LinearInterpolationTaskS32_Update(&param0->unk_14);

    v3 = param0->unk_00.currentValue - (param0->unk_2C / 2);
    v1 = param0->unk_14.currentValue - (param0->unk_2D / 2);
    v4 = v3 + param0->unk_2C;
    v2 = v1 + param0->unk_2D;

    ov5_021DE89C(param0->unk_28, v1, v2, v3, v4, param0->unk_2F);

    return v0;
}

void ov5_021DE89C(Window *param0, s32 param1, s32 param2, s32 param3, s32 param4, u8 param5)
{
    if ((param4 <= 0) || (param2 <= 0)) {
        return;
    }

    if ((param3 == param4) || (param1 == param2)) {
        return;
    }

    if (param3 < 0) {
        param3 = 0;
    }

    if (param4 > 256) {
        param4 = 256;
    }

    if (param1 < 0) {
        param1 = 0;
    }

    if (param2 > 256) {
        param2 = 256;
    }

    Window_FillRectWithColor(param0, param5, param3, param1, param4 - param3, param2 - param1);
}

UnkStruct_ov5_021DE928 *ov5_021DE8F8(u32 heapID)
{
    UnkStruct_ov5_021DE928 *v0;
    int v1;

    v0 = Heap_Alloc(HEAP_ID_FIELD1, sizeof(UnkStruct_ov5_021DE928));
    memset(v0, 0, sizeof(UnkStruct_ov5_021DE928));

    for (v1 = 0; v1 < 48; v1++) {
        v0->unk_04[v1] = ov5_021DE784(heapID);
    }

    return v0;
}

void ov5_021DE928(UnkStruct_ov5_021DE928 *param0)
{
    int v0;

    for (v0 = 0; v0 < 48; v0++) {
        ov5_021DE79C(param0->unk_04[v0]);
    }

    Heap_Free(param0);
}

void ov5_021DE948(UnkStruct_ov5_021DE928 *param0, u8 param1, u8 param2, Window *param3, u8 param4)
{
    param0->unk_00 = param3;
    param0->unk_C9 = param4;
    param0->unk_C6 = param1;
    param0->unk_C7 = param2;
    param0->unk_C4 = 0;
    param0->unk_C5 = 0;
    param0->unk_C8 = 0;
    param0->unk_CA = 1;
}

BOOL ov5_021DE988(UnkStruct_ov5_021DE928 *param0)
{
    int v0, v1, v2;
    int v3;
    BOOL v4;

    if (param0->unk_CA == 0) {
        return 1;
    }

    if (param0->unk_C4 < 48) {
        param0->unk_C8--;

        if (param0->unk_C8 <= 0) {
            param0->unk_C8 = param0->unk_C7;

            v0 = Unk_ov5_021F9988[param0->unk_C4 % 8];
            v0 = (32 / 2) + (v0 * 32);
            v1 = -16 - ((param0->unk_C4 / 8) * 32);
            v2 = (192 + -16) - ((param0->unk_C4 / 8) * 32);

            ov5_021DE7A4(param0->unk_04[param0->unk_C4], v0, v0, v1, v2, param0->unk_C6, param0->unk_00, 32, 32, param0->unk_C9);
            param0->unk_C4++;
        }
    }

    for (v3 = param0->unk_C5; v3 < param0->unk_C4; v3++) {
        v4 = ov5_021DE7FC(param0->unk_04[v3]);

        if (v4 == 1) {
            param0->unk_C5++;
        }
    }

    if ((param0->unk_C5 >= 48) && (v4 == 1)) {
        param0->unk_CA = 0;
        return 1;
    }

    return 0;
}

UnkStruct_ov5_021DEA98 *ov5_021DEA80(u32 heapID)
{
    UnkStruct_ov5_021DEA98 *v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov5_021DEA98));
    memset(v0, 0, sizeof(UnkStruct_ov5_021DEA98));
    return v0;
}

void ov5_021DEA98(UnkStruct_ov5_021DEA98 *param0)
{
    Heap_Free(param0);
}

void ov5_021DEAA0(UnkStruct_ov5_021DEA98 *param0, u8 param1, u16 param2, u16 param3, Window *param4, u8 param5)
{
    param0->unk_00 = param4;
    param0->unk_19 = param5;
    param0->unk_18 = 1;

    LinearInterpolationTaskS32_Init(&param0->unk_04, param2, param3, param1);
}

BOOL ov5_021DEAC8(UnkStruct_ov5_021DEA98 *param0)
{
    BOOL v0;
    u16 v1;

    if (param0->unk_18 == 0) {
        return 1;
    }

    v1 = param0->unk_04.currentValue;
    v0 = LinearInterpolationTaskS32_Update(&param0->unk_04);

    ov5_021DEB04(param0->unk_00, v1, param0->unk_04.currentValue, param0->unk_19);

    if (v0 == 1) {
        param0->unk_18 = 0;
        return 1;
    }

    return 0;
}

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
