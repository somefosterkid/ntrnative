#include "global.h"

#include "sprite.h"
#include "overlay_96_sprite_res_man.h"


void ov96_021EAC0C(Ov96SpriteSetElem *elem, s32 param_2);

void ov96_021EAED4(Ov96SpriteSetElem *elem, s32 param_2, s32 param_3, s32 param_4, s32 param_5);

void ov96_021EAED4(Ov96SpriteSetElem *elem, s32 param_2, s32 param_3, s32 param_4, s32 param_5) {
    Sprite *sprite;
    VecFx32 *pVVar1;
    VecFx32 VStack_1c;
    VecFx32 VStack_28;

    elem->unk_1C[1] = elem->unk_1C[1] + param_2;
    elem->unk_1C[2] = elem->unk_1C[2] + param_3;
    VStack_1c.x = param_2 << 0xc;
    VStack_1c.y = param_3 << 0xc;
    VStack_1c.z = 0;
    sprite = ov96_021E8BAC(elem->entry);
    ov96_021EAC0C(elem, param_4);
    pVVar1 = Sprite_GetMatrixPtr(sprite);
    VEC_Add(&VStack_1c, pVVar1, &VStack_28);
    Sprite_SetMatrix(sprite, &VStack_28);
    if (elem->spriteB != NULL) {
        pVVar1 = Sprite_GetMatrixPtr(elem->spriteB);
        VEC_Add(&VStack_1c, pVVar1, &VStack_28);
        Sprite_SetMatrix(elem->spriteB, &VStack_28);
    }
    if ((param_5 != 0) && (elem->spriteA != NULL)) {
        pVVar1 = Sprite_GetMatrixPtr(elem->spriteA);
        VEC_Add(&VStack_1c, pVVar1, &VStack_28);
        Sprite_SetMatrix(elem->spriteA, &VStack_28);
    }
    return;
}
