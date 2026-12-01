#include "global.h"

#include "constants/heap.h"

#include "filesystem.h"
#include "gf_gfx_loader.h"
#include "gf_gfx_planes.h"
#include "unk_0203A3B0.h"
#include "overlay_102_app_021e937c.h"

void ov102_021E95E0(UnkStruct_ov102_021E978C *arg0, NARC *arg1);

void ov102_021E95E0(UnkStruct_ov102_021E978C *arg0, NARC *arg1) {
    Ov102App_021E937C *var_r4;
    s32 var_r6;

    var_r4 = arg0->unk_0;
    for (var_r6 = 0; var_r6 < 2; var_r6++) {
        NNS_G2dInitImagePaletteProxy(&var_r4->unk_198[var_r6]);
        NNS_G2dInitImageProxy(&var_r4->unk_150[var_r6]);
        GfGfxLoader_LoadImageMappingFromOpenNarc(arg1, 9, 1, GF_BG_LYR_MAIN_FIRST, 0U, (NNS_G2D_VRAM_TYPE)((u32)var_r6 + 1), 0U, HEAP_ID_35, &var_r4->unk_150[var_r6]);
        GfGfxLoader_PartiallyLoadPaletteFromOpenNarc(arg1, 0xA, (NNS_G2D_VRAM_TYPE)(var_r6 + 1), 0U, HEAP_ID_35, &var_r4->unk_198[var_r6]);
        var_r4->unk_1D0[var_r6] = GfGfxLoader_GetCellBankFromOpenNarc(arg1, 7, 1, &var_r4->unk_1C0[var_r6], HEAP_ID_35);
        var_r4->unk_1D8[var_r6] = GfGfxLoader_GetAnimBankFromOpenNarc(arg1, 8, 1, &var_r4->unk_1C8[var_r6], HEAP_ID_35);
    }
    sub_0203A964();
}
