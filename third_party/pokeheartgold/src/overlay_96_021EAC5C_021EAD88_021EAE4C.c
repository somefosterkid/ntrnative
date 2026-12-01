#include "global.h"

#include "sprite.h"
#include "overlay_96_sprite_res_man.h"
#include "field_types_def.h"

u32 ov96_021E92AC(Ov96SpriteResEntry *entry);

void ov96_021EAE4C(Ov96SpriteSetElem *param_1, s32 param_2, s32 param_3);

void ov96_021EAE4C(Ov96SpriteSetElem *param_1, s32 param_2, s32 param_3) {
    Sprite *sprite;
    s32 iVar1;
    VecFx32 VStack_20 = { 0, 0, 0 };
    sprite = ov96_021E8BAC(param_1->entry);
    VStack_20.x = param_2 << 0xc;
    VStack_20.y = param_3 << 0xc;
    param_1->unk_1C[1] = param_2 + param_1->unk_14;
    param_1->unk_1C[2] = param_3 + param_1->unk_18;
    iVar1 = ov96_021E92AC(param_1->entry);
    if (iVar1 != 0) {
        VStack_20.y = VStack_20.y + 0x8000;
    }
    Sprite_SetMatrix(sprite, &VStack_20);
    return;
}
