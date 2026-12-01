#include "global.h"

#include "overlay_96_sprite_res_man.h"

void ov96_021EABF4(Ov96SpriteSetElem *elem, VecFx32 *scale);

void ov96_02218510(Ov96SpriteSetElem *arg0, s32 arg1);

void ov96_02218510(Ov96SpriteSetElem *arg0, s32 arg1) {
#if defined(SDK_PORT) || defined(NONMATCHING)
    VecFx32 sp0;
    Ov96SpriteResEntry *temp_r7;
    s32 temp_r4;
    u32 temp_r1;
    u32 var_r0;
    fx32 *new_var;

    temp_r7 = ov96_021EAA20(arg0);
    temp_r4 = ov96_021E90FC(temp_r7);
    new_var = &sp0.x;
    new_var[0] = 0;
    new_var[1] = 0;
    new_var[2] = 0;
    if (ov96_021E8BB0(temp_r7)->isLarge != 0) {
        var_r0 = 0x40;
    } else {
        var_r0 = 0x20;
    }
    if (arg1 != 0) {
        sp0.x = (((s32)(var_r0 + (var_r0 >> 0x1F))) >> 1) << 0xC;
        temp_r1 = var_r0 - temp_r4;
        sp0.y = (temp_r4 + (((s32)(temp_r1 + (temp_r1 >> 0x1F))) >> 1)) << 0xC;
    } else {
        sp0.x = (((s32)(var_r0 + (var_r0 >> 0x1F))) >> 1) << 0xC;
        sp0.y = var_r0 << 0xC;
    }
    ov96_021EABF4(arg0, &sp0);
#else
    s32 sp0[3];
    Ov96SpriteResEntry *temp_r7;
    s32 temp_r4;
    u32 temp_r1;
    u8 *new_var;
    u32 var_r0;
    temp_r7 = ov96_021EAA20(arg0);
    temp_r4 = ov96_021E90FC(temp_r7);
    new_var = (u8 *)(&sp0[0]);
    *((s32 *)new_var) = 0;
    *((s32 *)(new_var + 4)) = 0;
    *((s32 *)(new_var + 8)) = 0;
    if (ov96_021E8BB0(temp_r7)->isLarge != 0) {
        var_r0 = 0x40;
    } else {
        var_r0 = 0x20;
    }
    if (arg1 != 0) {
        sp0[0] = (((s32)(var_r0 + (var_r0 >> 0x1F))) >> 1) << 0xC;
        temp_r1 = var_r0 - temp_r4;
        sp0[1] = (temp_r4 + (((s32)(temp_r1 + (temp_r1 >> 0x1F))) >> 1)) << 0xC;
    } else {
        sp0[0] = (((s32)(var_r0 + (var_r0 >> 0x1F))) >> 1) << 0xC;
        sp0[1] = var_r0 << 0xC;
    }
    ov96_021EABF4(arg0, (VecFx32 *)&sp0[0]);
#endif
}
