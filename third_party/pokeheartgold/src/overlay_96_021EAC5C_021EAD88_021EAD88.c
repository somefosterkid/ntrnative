#include "global.h"

#include "sprite.h"
#include "overlay_96_sprite_res_man.h"
#include "field_types_def.h"

u32 ov96_021E92AC(Ov96SpriteResEntry *entry);

void ov96_021EAD88(Ov96SpriteSetElem *param_1, s32 param_2, s32 param_3, s32 param_4);

void ov96_021EAD88(Ov96SpriteSetElem *param_1, s32 param_2, s32 param_3, s32 param_4) {
    Sprite *sprite;
    s32 iVar1;
    VecFx32 VStack_20;
    VecFx32 VStack_2c = { 0, 0, 0 };

    sprite = ov96_021E8BAC(param_1->entry);
    VStack_2c.x = param_2 * 0x1000;
    VStack_2c.y = param_3 * 0x1000;
    param_1->unk_1C[1] = param_2 + param_1->unk_14;
    param_1->unk_1C[2] = param_3 + param_1->unk_18;
    if (param_1->spriteB != NULL) {
        VStack_20 = VStack_2c;
        VStack_20.x += param_1->unk_14 * 0x1000;
        VStack_20.y += (param_1->unk_18 * 2 - param_1->unk_0C) * 0x1000;
        Sprite_SetMatrix(param_1->spriteB, &VStack_20);
    }
    if ((param_4 != 0) && (param_1->spriteA != NULL)) {
        VStack_20 = VStack_2c;
        VStack_20.x += param_1->unk_14 * 0x1000;
        VStack_20.y += (param_1->unk_18 * 2 - param_1->unk_10) * 0x1000;
        Sprite_SetMatrix(param_1->spriteA, &VStack_20);
    }
    iVar1 = ov96_021E92AC(param_1->entry);
    if (iVar1 != 0) {
        VStack_2c.y = VStack_2c.y + 0x8000;
    }
    Sprite_SetMatrix(sprite, &VStack_2c);
    return;
}
