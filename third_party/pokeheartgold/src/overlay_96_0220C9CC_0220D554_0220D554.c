#include "global.h"
#include "overlay_96_sprite_res_man.h"

void ov96_0220D554(Ov96SpriteSetElem *elem, s32 flag);

void ov96_0220D554(Ov96SpriteSetElem *elem, s32 flag) {
    Ov96SpriteResEntry *entry;
    Ov96SpriteResDesc *desc;
    u32 uVar2;
    s8 uVar3;
    s32 iVar1;

    entry = ov96_021EAA20(elem);
    uVar2 = ov96_021E90FC(entry);
    VecFx32 VStack_20 = { 0, 0, 0 };
    desc = ov96_021E8BB0(entry);
    if (desc->isLarge != 0) {
        uVar3 = 0x40;
        ov96_021EABE0(elem, 1);
    } else {
        uVar3 = 0x20;
        ov96_021EABE0(elem, 2);
    }
    if (flag != 0) {
        VStack_20.x = uVar3 / 2 << 0xc;
        iVar1 = uVar2 + (s32)(uVar3 - uVar2) / 2;
        VStack_20.y = iVar1 * 0x1000;
    } else {
        VStack_20.x = uVar3 / 2 << 0xc;
        VStack_20.y = (uVar3 - 1) << 0xc;
    }
    ov96_021EABF4(elem, &VStack_20);
}
