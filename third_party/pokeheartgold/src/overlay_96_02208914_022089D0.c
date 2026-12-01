#include "global.h"

#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_ov96hurdle_hud.h"
#include "sprite_transfer.h"
#include "unk_0200A090.h"

extern s32 ov96_0221CBCC[];

void ov96_022089D0(Ov96SpriteMgr *arg0, Ov96HurdleHud *hud);

void ov96_022089D0(Ov96SpriteMgr *arg0, Ov96HurdleHud *hud) {
    Ov96HurdleHud *sp0;
    s32 spC[2];
    NNSG2dImagePaletteProxy *sp8;
    NNSG2dImagePaletteProxy *temp_r0_2;
    s32 var_r5;
    SpriteResource *charRes;
    SpriteResource *palRes;
    NNSG2dImageProxy *charProxy;
    Ov96SpriteMgr *var_r7;
    u8 var_r4;

    var_r7 = arg0;
    sp0 = hud;
    spC[0] = ov96_0221CBCC[6];
    spC[1] = ov96_0221CBCC[7];
    var_r4 = 0;
    do {
        var_r5 = spC[var_r4];
        charRes = *ov96_021EB5EC(var_r7, var_r5, 0);
        palRes = *ov96_021EB5EC(var_r7, var_r5, 1);
        charProxy = SpriteTransfer_GetCharProxy(charRes);
        temp_r0_2 = SpriteTransfer_GetPaletteProxy(palRes, charProxy);
        sp8 = temp_r0_2;
        sp0->charLoc[var_r4] = NNS_G2dGetImageLocation(charProxy, NNS_G2D_VRAM_TYPE_2DSUB);
        sp0->palLoc[var_r4] = NNS_G2dGetImagePaletteLocation(sp8, NNS_G2D_VRAM_TYPE_2DSUB);
        var_r4 += 1;
    } while ((u32)var_r4 < 2U);
}

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_02208914(Ov96SpriteMgr *mgr, Ov96HurdleHud *hud);

void ov96_02208914(Ov96SpriteMgr *mgr, Ov96HurdleHud *hud) {
    s32 resIds[2];
    s32 groups[2];
    VecFx32 pos;
    Sprite *sprite;
    s32 i;

    resIds[0] = ov96_0221CBCC[0];
    resIds[1] = ov96_0221CBCC[1];
    groups[0] = ov96_0221CBCC[4];
    groups[1] = ov96_0221CBCC[5];
    for (i = 0; i < 2; i++) {
        ov96_021EB408(mgr, 3, 2, (u8)resIds[i], (u8)groups[i]);
    }
    for (i = 0; i < 2; i++) {
        hud->unk_130[i] = ov96_021EB4F4(mgr, (u8)resIds[i], (u8)groups[i]);
        sprite = ov96_021EB5B8(hud->unk_130[i]);
        pos.z = 0;
        pos.x = 0x28000;
        pos.y = (((1 - i) * 0x58 + 0x30) << 12) + 0x2BC000;
        Sprite_SetMatrix(sprite, &pos);
        ov96_021EB52C(hud->unk_130[i], 1, 1);
    }
    ov96_022089D0(mgr, hud);
}
#endif
