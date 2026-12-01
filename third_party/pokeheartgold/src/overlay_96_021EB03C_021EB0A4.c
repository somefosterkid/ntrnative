#include "global.h"

#include "overlay_96_sprite_res_man.h"

void ov96_021EB0A4(Ov96SpriteSetElem *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4);

void ov96_021EB0A4(Ov96SpriteSetElem *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4) {
    int new_var4;
    s32 temp_r1;
    s32 var_r4;
    u32 temp_r3;
    s32 new_var;
    var_r4 = arg2 + arg0->unk_10;
    new_var = arg0->unk_18;
    new_var4 = new_var * 2;
    *arg3 = arg1;
    temp_r1 = arg0->unk_28;
    temp_r3 = (arg0->unk_18 * 2) - temp_r1;
    *arg4 = temp_r1 + ((var_r4 - new_var4) + (((s32)(temp_r3 + (temp_r3 >> 0x1F))) >> 1));
}
