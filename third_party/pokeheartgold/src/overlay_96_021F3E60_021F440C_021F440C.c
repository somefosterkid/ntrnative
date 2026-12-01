#include "global.h"
#include "sprite_transfer.h"
#include "unk_0200A090.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_ov96_hud.h"

extern u32 ov96_0221BFF4[];
void ov96_021F440C(Ov96SpriteMgr *param_1, Ov96Hud *param_2);

void ov96_021F440C(Ov96SpriteMgr *param_1, Ov96Hud *param_2) {
    SpriteResource **puVar1;
    SpriteResource *charResObj;
    SpriteResource *plttResObj;
    NNSG2dImageProxy *imageProxy;
    NNSG2dImagePaletteProxy *pImg;
    u32 uVar2;
    u32 uVar3;
    u32 uVar4;
    u32 auStack_20[2];

    auStack_20[0] = ov96_0221BFF4[8];
    auStack_20[1] = ov96_0221BFF4[9];
    uVar3 = 0;
    do {
        uVar4 = auStack_20[uVar3];
        puVar1 = ov96_021EB5EC(param_1, uVar4, 0);
        charResObj = *puVar1;
        puVar1 = ov96_021EB5EC(param_1, uVar4, 1);
        plttResObj = *puVar1;
        imageProxy = SpriteTransfer_GetCharProxy(charResObj);
        pImg = SpriteTransfer_GetPaletteProxy(plttResObj, imageProxy);
        uVar2 = NNS_G2dGetImageLocation(imageProxy, NNS_G2D_VRAM_TYPE_2DSUB);
        param_2->sub.charLoc[uVar3] = uVar2;
        uVar2 = NNS_G2dGetImagePaletteLocation(pImg, NNS_G2D_VRAM_TYPE_2DSUB);
        param_2->sub.plttLoc[uVar3] = uVar2;
        uVar3 = uVar3 + 1 & 0xff;
    } while (uVar3 < 2);
}
