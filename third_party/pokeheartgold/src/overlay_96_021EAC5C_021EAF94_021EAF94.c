#include "global.h"

#include "sprite.h"

#include "overlay_96_sprite_res_man.h"

s32 ov96_021E92AC(void *);


void ov96_021EAF94(Ov96SpriteSetElem *arg0, s32 arg1, s32 arg2) {
    s32 sp10[3];
    VecFx32 sp4 = { 0, 0, 0 };
    Sprite *sp0;
    Sprite *temp_r0;
    Sprite *temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r2;

    sp0 = ov96_021E8BAC(arg0->entry);
    *(VecFx32 *)sp10 = sp4;
    sp10[0] = arg1 << 0xC;
    sp10[1] = arg2 << 0xC;
    temp_r0 = arg0->spriteA;
    if (temp_r0 != NULL) {
        Sprite_SetMatrix(temp_r0, (VecFx32 *)sp10);
    }
    temp_r0_2 = arg0->spriteB;
    if (temp_r0_2 != NULL) {
        Sprite_SetMatrix(temp_r0_2, (VecFx32 *)sp10);
    }
    temp_r0_3 = (arg2 + arg0->unk_10) - (arg0->unk_18 * 2);
    temp_r2 = arg1 - arg0->unk_14;
    arg0->unk_1C[1] = arg1;
    arg0->unk_1C[2] = (s32)(temp_r0_3 + arg0->unk_18);
    sp4.x = temp_r2 << 0xC;
    sp4.y = temp_r0_3 << 0xC;
    if (ov96_021E92AC(arg0->entry) != 0) {
        sp4.y += 0x8000;
    }
    Sprite_SetMatrix(sp0, (VecFx32 *)&sp4);
}
