#include <nitro.h>
#include <string.h>

#include "notwin/ov63_game_opening_dp.h"

#include "bg_window.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "narc.h"
#include "screen_fade.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void NARC_Delete(NARC *narc);

void ov63_021D9EA8(NNSG2dPaletteData *param0, int param1, int param2, int param3, u8 param4);
void ov63_021DA158(UnkStruct_ov77_021D5308 *param0);
BOOL ov63_021DA30C(UnkStruct_ov77_021D5308 *param0, int param1);
void ov63_021DA478(UnkStruct_ov77_021D5308 *param0);
void ov63_021DA504(UnkStruct_ov77_021D5308 *param0);
void ov63_021DA588(UnkStruct_ov77_021D5308_sub1 *param0);
void ov63_021DA5A0(UnkStruct_ov77_021D5308 *param0);

void ov63_021DA158(UnkStruct_ov77_021D5308 *param0)
{
    NARC *v0 = NARC_ctor(128, 76);

    param0->unk_10 = NARC_AllocAndReadWholeMember(v0, 53, 76);

    if (param0->unk_10 != NULL) {
        if (NNS_G2dGetUnpackedPaletteData(param0->unk_10, &param0->unk_14) == FALSE) {
            Heap_Free(param0->unk_14);
            GF_ASSERT(FALSE);
        }
    } else {
        GF_ASSERT(FALSE);
    }

    NARC_Delete(v0);

    ov63_021D9EA8(param0->unk_14, 0, 9, 0, 0);
    ov63_021D9EA8(param0->unk_14, 1, 9, 0, 0);

    Graphics_LoadTilesToBgLayer(128, 54, param0->unk_0C, 1, 0, 0, 0, 76);
    GfGfxLoader_LoadScrnData(128, 59, param0->unk_0C, 1, 0, 0, 0, 76);
    Graphics_LoadTilesToBgLayer(128, 56, param0->unk_0C, 2, 0, 0, 0, 76);
    GfGfxLoader_LoadScrnData(128, 61, param0->unk_0C, 2, 0, 0, 0, 76);
    Graphics_LoadTilesToBgLayer(128, 57, param0->unk_0C, 3, 0, 0, 0, 76);
    GfGfxLoader_LoadScrnData(128, 62, param0->unk_0C, 3, 0, 0, 0, 76);
    Graphics_LoadTilesToBgLayer(128, 58, param0->unk_0C, 0, 0, 0, 0, 76);
    GfGfxLoader_LoadScrnData(128, 63, param0->unk_0C, 0, 0, 0, 0, 76);
    Graphics_LoadTilesToBgLayer(128, 55, param0->unk_0C, 5, 0, 0, 0, 76);
    GfGfxLoader_LoadScrnData(128, 60, param0->unk_0C, 5, 0, 0, 0, 76);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3, 1);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, 1);

    Bg_SetOffset(param0->unk_0C, BG_LAYER_MAIN_3, 1, 64);

    {
        MtxFx22 v1;
        fx32 v2 = FX_Inv(FX32_ONE);
        fx32 v3 = FX_Inv(FX32_ONE);

        v1._00 = v2;
        v1._01 = 0;
        v1._10 = 0;
        v1._11 = v3;
        OS_WaitVBlankIntr();
        Bg_SetAffineParams(param0->unk_0C, BG_LAYER_MAIN_2, &v1, 128, 96);
        Bg_SetAffineParams(param0->unk_0C, BG_LAYER_MAIN_3, &v1, 192, 96);
    }

    param0->unk_03 = 1;
}

BOOL ov63_021DA30C(UnkStruct_ov77_021D5308 *param0, int param1)
{
    switch (param0->unk_01) {
    case 0:
        if (param1 >= 0x8E3) {
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 120, 1, 76);
            param0->unk_01++;
        }
        break;
    case 1:
        if (IsScreenFadeDone()) {
            param0->unk_01++;
            param0->unk_04 = FX32_ONE;
            param0->unk_08 = FX32_ONE;
        }
        break;
    case 2:
        if (param1 == 0x97E) {
            ov63_021DA588(&param0->unk_18);
        }

        if (param1 == 0x9D3) {
            ov63_021DA588(&param0->unk_18);
        }

        if (param1 == 0x9F1) {
            ov63_021DA588(&param0->unk_18);
        }

        if (param1 == 0xA1E) {
            ov63_021DA588(&param0->unk_18);
        }

        if (param1 >= 0xA64) {
            ov63_021DA478(param0);
        }

        if (param1 >= 0xA78) {
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 18, 1, 76);
            ov63_021DA504(param0);
            param0->unk_01++;
        }
        break;
    case 3:
        ov63_021DA504(param0);

        if (IsScreenFadeDone()) {
            return TRUE;
        }
        break;
    }

    ov63_021DA5A0(param0);
    return FALSE;
}
