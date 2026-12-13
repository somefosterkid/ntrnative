/* ov84_021D7EDC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov84_end_credits.h"

#include "graphics.h"
#include "nnsys/g2d/g2d_Image.h"

extern const u16 ov84_021DA660[][4];
extern const u16 ov84_021DA662[][4];
extern const u16 ov84_021DA664[][4];
extern const u16 ov84_021DA666[][4];
UnkStruct_ov84_021D821C *ov84_021D81DC(int narcID, int cellIdx, int animIdx);

void ov84_021D7EDC(DpEndCreditsApp *app) {
    s32 var_r0;

    NNS_G2dInitImageProxy(&app->imageProxy[0]);
    NNS_G2dInitImageProxy(&app->imageProxy[1]);
    NNS_G2dInitImageProxy(&app->imageProxy[2]);
    NNS_G2dInitImagePaletteProxy(&app->plttProxy[0]);
    NNS_G2dInitImagePaletteProxy(&app->plttProxy[1]);
    NNS_G2dInitImagePaletteProxy(&app->plttProxy[2]);
    if (app->args->unk_00 == 1) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    Graphics_LoadImageMapping(0x7F, ov84_021DA660[var_r0][0], 0, 0, 0, 1, 0x8000, 0x4B, &app->imageProxy[0]);
    Graphics_LoadPartialPalette(0x7F, ov84_021DA662[var_r0][0], 1, 0, 0x4B, &app->plttProxy[0]);
    app->anim = ov84_021D81DC(0x7F, ov84_021DA664[var_r0][0], ov84_021DA666[var_r0][0]);
}
