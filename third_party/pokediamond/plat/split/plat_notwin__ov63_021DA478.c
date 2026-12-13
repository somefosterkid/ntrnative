#include <nitro.h>
#include <string.h>

#include "notwin/ov63_game_opening_dp.h"

#include "bg_window.h"
#include "gx_layers.h"

extern const u8 ov63_021DBF40[4];
extern const u8 ov63_021DBF44[4];
extern const u8 ov63_021DBF48[4];

void Bg_SetTextDimAndAffineParams(BgConfig *bgConfig, u8 bgLayer, u8 op, fx32 value, MtxFx22 *mtx, fx32 centerX, fx32 centerY);
void ov63_021D9EA8(NNSG2dPaletteData *param0, int param1, int param2, int param3, u8 param4);
void ov63_021DA478(UnkStruct_ov77_021D5308 *param0);
void ov63_021DA504(UnkStruct_ov77_021D5308 *param0);
void ov63_021DA588(UnkStruct_ov77_021D5308_sub1 *param0);
void ov63_021DA5A0(UnkStruct_ov77_021D5308 *param0);

void ov63_021DA478(UnkStruct_ov77_021D5308 *param0)
{
    MtxFx22 v0;
    MtxFx22 v1;
    fx32 v2;
    fx32 v3;

    v2 = FX_Inv(param0->unk_04);
    v3 = FX_Inv(param0->unk_04);
    v0._00 = v2;
    v0._01 = 0;
    v0._10 = 0;
    v0._11 = v3;

    v2 = FX_Inv(param0->unk_08);
    v3 = FX_Inv(param0->unk_08);
    v1._00 = v2;
    v1._01 = 0;
    v1._10 = 0;
    v1._11 = v3;

    OS_WaitVBlankIntr();

    if (param0->unk_04 + 0x400 <= FX32_ONE * 3) {
        param0->unk_04 += 0x400;
        Bg_SetTextDimAndAffineParams(param0->unk_0C, BG_LAYER_MAIN_2, 4, 1, &v0, 128, 90);
        param0->unk_08 += 0x400;
        Bg_SetTextDimAndAffineParams(param0->unk_0C, BG_LAYER_MAIN_3, 4, 1, &v1, 192, 90);
    }
}

void ov63_021DA504(UnkStruct_ov77_021D5308 *param0)
{
    MtxFx22 v0;
    MtxFx22 v1;
    fx32 v2;
    fx32 v3;

    v2 = FX_Inv(param0->unk_04);
    v3 = FX_Inv(param0->unk_04);
    v0._00 = v2;
    v0._01 = 0;
    v0._10 = 0;
    v0._11 = v3;

    v2 = FX_Inv(param0->unk_08);
    v3 = FX_Inv(param0->unk_08);
    v1._00 = v2;
    v1._01 = 0;
    v1._10 = 0;
    v1._11 = v3;

    OS_WaitVBlankIntr();

    param0->unk_04 += 0x800;
    Bg_SetTextDimAndAffineParams(param0->unk_0C, BG_LAYER_MAIN_2, 4, 1, &v0, 128, 90);
    param0->unk_08 += 0x800;
    Bg_SetTextDimAndAffineParams(param0->unk_0C, BG_LAYER_MAIN_3, 4, 1, &v1, 192, 90);
}

void ov63_021DA588(UnkStruct_ov77_021D5308_sub1 *param0)
{
    param0->unk_00 = 1;
    param0->unk_03 = 6;
    param0->unk_01 = 0;

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 1);
}

void ov63_021DA5A0(UnkStruct_ov77_021D5308 *param0);
