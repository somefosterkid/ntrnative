#include "global.h"

#include "sprite.h"
#include "overlay_96_sprite_res_man.h"




void ov96_021EAE9C(Ov96SpriteSetElem *param_1, s32 *param_2, s32 *param_3);

void ov96_021EAE9C(Ov96SpriteSetElem *param_1, s32 *param_2, s32 *param_3) {
    Ov96SpriteResEntry *iVar1;
    Sprite *sprite;
    VecFx32 *pVVar2;

    iVar1 = ov96_021EAA20(param_1);
    sprite = ov96_021E8BAC(iVar1);
    pVVar2 = Sprite_GetMatrixPtr(sprite);
    *param_2 = (s32)(pVVar2->x + ((u32)(pVVar2->x >> 0xb) >> 0x14)) >> 0xc;
    *param_3 = (s32)(pVVar2->y + ((u32)(pVVar2->y >> 0xb) >> 0x14)) >> 0xc;
    return;
}

void ov96_021EAEC8(Ov96SpriteSetElem *arg0, s32 *arg1, s32 *arg2);

void ov96_021EAEC8(Ov96SpriteSetElem *arg0, s32 *arg1, s32 *arg2) {
    *arg1 = arg0->unk_1C[1];
    *arg2 = arg0->unk_1C[2];
}
