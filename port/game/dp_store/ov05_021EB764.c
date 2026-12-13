/* ov05_021EB764: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
// the D/P link names (what each piece's names header does in the decomp)
#define GXLayers_EngineAToggleLayers GfGfx_EngineATogglePlanes
#define IsScreenFadeDone IsPaletteFadeFinished
#define Sprite_GetPosition sub_0202011C
#define Sprite_SetPosition sub_02020044
#define StartScreenFade BeginNormalPaletteFade

#include "overlay005/struct_ov5_021DE47C.h"
#include "bg_window.h"
#include "constants/colors.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "enums.h"
#include "field/field_system.h"
#include "generated/fade_types.h"
#include "gx_layers.h"
#include "heap.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_const.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/gx.h"
#include "overlay005/encounter_effect.h"
#include "overlay005/linear_interpolation_task_fx32.h"
#include "overlay005/linear_interpolation_task_s32.h"
#include "overlay005/quadratic_interpolation_task_fx32.h"
#include "overlay005/struct_ov5_021DE5A4.h"
#include "screen_fade.h"
#include "sprite.h"

typedef struct EncounterBgAffine {
    BgConfig *bgConfig;
    MtxFx22 mtx;
    u32 bgLayer;
    fx32 centerX;
    fx32 centerY;
    fx32 value;
} EncounterBgAffine;
typedef struct EncounterWindowRect {
    u8 x1;
    u8 x2;
    u8 y1;
    u8 y2;
    u8 useWnd1;
} EncounterWindowRect;
typedef struct TrainerEncounterParam {
    fx32 unk_00;
    u16 trainerClass;
    u16 unk_06;
} TrainerEncounterParam;
typedef struct TrainerTitleEncounterEffect {
    QuadraticInterpolationTaskFX32 unk_00;
    LinearInterpolationTaskS32 unk_18;
    LinearInterpolationTaskFX32 unk_2C;
    UnkStruct_ov5_021DED04 *unk_40;
    UnkStruct_ov5_021DE47C unk_44;
    UnkStruct_ov5_021DE5A4 unk_180;
    Sprite *unk_1B4;
    EncounterWindowRect unk_1B8;
    EncounterBgAffine unk_1C0;
    BOOL unk_1E4;
    s32 unk_1E8;
    s32 unk_1EC;
} TrainerTitleEncounterEffect;

void sub_0201FDEC(const SpriteList *spriteList);
void sub_0201FFC8(Sprite *sprite);
void ov05_021E3E64(UnkStruct_ov5_021DE47C *spriteCollection, UnkStruct_ov5_021DE5A4 *resources, u32 charIdx, u32 plttCount, u32 plttIdx, u32 cellIdx, u32 animIdx, u32 resourceID);
void ov05_021E3C00(BgConfig *bgConfig);
void ov05_021E3D20(u32 arg0, u32 arg1, u32 arg2, BgConfig *bgConfig);
void ov05_021E3DA0(EncounterBgAffine *affine, BgConfig *bgConfig, u32 bgLayer, fx32 scaleX, fx32 scaleY, u16 angle, fx32 centerX, fx32 centerY, fx32 value);
Sprite *ov05_021E3FC4(UnkStruct_ov5_021DE47C *spriteCollection, UnkStruct_ov5_021DE5A4 *resources, fx32 x, fx32 y, fx32 z, int param5);
void ov05_021E4014(Sprite *mugshotSprite, enum HeapID heapID, u32 trainerClass, u32 fraction, u16 target, u32 unk5);
UnkStruct_ov5_021DED04 *ov05_021E4788(void);
void ov05_021E47A0(UnkStruct_ov5_021DED04 *param0);
void ov05_021E47BC(EncounterEffect *encEffect, UnkStruct_ov5_021DED04 *param1, u32 param2, u32 param3, u32 param4, u32 param5, u32 param6);
void ov05_021E49F0(fx32 centerY, u8 bottomY, fx32 scale, int height, int unused, EncounterWindowRect *rect);
fx32 ov05_021E4A3C(fx32 param0, int param1, int param2);
void ov05_021E4AD0(LinearInterpolationTaskS32 *task);
void ov05_021E3E44(UnkStruct_ov5_021DE47C *spriteCollection);
void ov05_021E3F3C(UnkStruct_ov5_021DE47C *spriteCollection, UnkStruct_ov5_021DE5A4 *resources);

BOOL ov05_021EB764(EncounterEffect *encEffect, enum HeapID heapID, TrainerEncounterParam *param)
{
    TrainerTitleEncounterEffect *effect = encEffect->param;
    FieldSystem *fieldSystem;
    BOOL done;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(heapID, sizeof(TrainerTitleEncounterEffect));
        memset(encEffect->param, 0, sizeof(TrainerTitleEncounterEffect));
        effect = encEffect->param;

        EncounterEffect_InitSpriteCollection(&effect->unk_44, 1, 1);
        ov05_021E3E64(&effect->unk_44, &effect->unk_180, 22, 1, 23, 24, 25, 600000);

        effect->unk_1B4 = ov05_021E3FC4(&effect->unk_44, &effect->unk_180, -32 * FX32_ONE, 68 * FX32_ONE, 0, 0);
        Sprite_SetDrawFlag(effect->unk_1B4, FALSE);
        Sprite_SetAffineOverwriteMode(effect->unk_1B4, AFFINE_OVERWRITE_MODE_DOUBLE);
        ov05_021E4014(effect->unk_1B4, heapID, param->trainerClass, 10, 0, param->unk_06);

        ov05_021E3C00(encEffect->fieldSystem->bgConfig);
        effect->unk_40 = ov05_021E4788();

        encEffect->state++;
        break;

    case 1:
        EncounterEffect_Flash(1, 16, 16, &encEffect->effectComplete, 1);
        encEffect->state++;
        break;

    case 2:
        if (encEffect->effectComplete) {
            encEffect->state++;
        }

        break;

    case 3:
        ov05_021E3D20(13, 12, 11, encEffect->fieldSystem->bgConfig);
        effect->unk_1E4 = TRUE;
        ov05_021E47BC(encEffect, effect->unk_40, 8, 8, 16, 31, 23);
        LinearInterpolationTaskFX32_Init(&effect->unk_2C, FX32_ONE, FX32_ONE, 15);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, 1);

        encEffect->state++;
        break;

    case 4:
        if (EncounterEffect_GetHBlankFlag(encEffect)) {
            encEffect->state++;
            ov05_021E47A0(effect->unk_40);
            effect->unk_1EC = 10;
        }

        break;

    case 5:
        effect->unk_1EC--;

        if (effect->unk_1EC < 0) {
            VecFx32 scale = VecFx32_FromXYZ(2 * FX32_ONE, 2 * FX32_ONE, 0);
            VecFx32 pos;

            Sprite_SetAffineScale(effect->unk_1B4, &scale);
            ov05_021E49F0(68 * FX32_ONE, 98, 2 * FX32_ONE, 64, 0, &effect->unk_1B8);

            G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_ALL, TRUE);
            G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3, TRUE);
            GX_SetVisibleWnd(GX_WNDMASK_W0);

            QuadraticInterpolationTaskFX32_Init(&effect->unk_00, -32 * FX32_ONE, param->unk_00, 4 * 0x10000, 4);
            Sprite_SetDrawFlag(effect->unk_1B4, TRUE);
            Sprite_SetExplicitPriority(effect->unk_1B4, 0);
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);

            pos = VecFx32_FromXYZ(effect->unk_00.currentValue, 68 * FX32_ONE, 0);
            Sprite_SetPosition(effect->unk_1B4, &pos);

            encEffect->state++;
        }

        break;

    case 6:
        done = QuadraticInterpolationTaskFX32_Update(&effect->unk_00);

        {
            VecFx32 pos = VecFx32_FromXYZ(effect->unk_00.currentValue, 68 * FX32_ONE, 0);

            Sprite_SetPosition(effect->unk_1B4, &pos);
        }

        ov05_021E49F0(Sprite_GetPosition(effect->unk_1B4)->y, 98, 2 * FX32_ONE, 64, 0, &effect->unk_1B8);

        if (done == 1) {
            encEffect->state++;
        }

        break;

    case 7:
        LinearInterpolationTaskS32_Init(&effect->unk_18, 0, 16, 3);
        encEffect->state++;
        break;

    case 8:
        done = LinearInterpolationTaskS32_Update(&effect->unk_18);
        ov05_021E4AD0(&effect->unk_18);

        if (done == 1) {
            EncounterEffect_BlendTrainerSpritePltt(effect->unk_1B4, heapID, param->trainerClass, 0, 0);
            encEffect->state++;
        }

        break;

    case 9:
        LinearInterpolationTaskS32_Init(&effect->unk_18, 16, 0, 3);
        encEffect->state++;
        break;

    case 10:
        done = LinearInterpolationTaskS32_Update(&effect->unk_18);
        ov05_021E4AD0(&effect->unk_18);

        if (done == 1) {
            encEffect->state++;
            effect->unk_1EC = 26;
        }

        break;

    case 11:
        effect->unk_1EC--;

        if (effect->unk_1EC < 0) {
            encEffect->state++;
        }

        break;

    case 12:
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 15, 1, HEAP_ID_FIELD1);
        encEffect->state++;
        break;

    case 13:
        LinearInterpolationTaskFX32_Update(&effect->unk_2C);

        {
            VecFx32 scale = VecFx32_FromXYZ(effect->unk_2C.currentValue + FX32_ONE, effect->unk_2C.currentValue + FX32_ONE, 0);

            Sprite_SetAffineScale(effect->unk_1B4, &scale);
            ov05_021E49F0(Sprite_GetPosition(effect->unk_1B4)->y, ov05_021E4A3C(effect->unk_2C.currentValue, 68, 30), scale.y, 64, 0, &effect->unk_1B8);
        }

        if (IsScreenFadeDone()) {
            encEffect->state++;
        }

        break;

    case 14:
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_WHITE);

        if (encEffect->done != NULL) {
            *(encEffect->done) = TRUE;
        }

        sub_0201FFC8(effect->unk_1B4);
        ov05_021E3F3C(&effect->unk_44, &effect->unk_180);
        ov05_021E3E44(&effect->unk_44);
        GX_SetVisibleWnd(GX_WNDMASK_NONE);
        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        return TRUE;
    }

    if (effect->unk_1E4 == TRUE) {
        ov05_021E3DA0(&effect->unk_1C0, encEffect->fieldSystem->bgConfig, 3, effect->unk_2C.currentValue, effect->unk_2C.currentValue, 0, 128, 68, effect->unk_1E8);
        effect->unk_1E8 = (effect->unk_1E8 - 15) % 512;
    }

    if (encEffect->state != 14) {
        sub_0201FDEC(effect->unk_44.unk_00);
    }

    return FALSE;
}
