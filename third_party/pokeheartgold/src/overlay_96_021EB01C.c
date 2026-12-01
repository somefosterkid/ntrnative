#include "global.h"

#include "overlay_96_sprite_res_man.h"

void ov96_021EB01C(Ov96SpriteSetElem *param_1, s32 param_2, s32 param_3, s32 param_4);

void ov96_021EB03C(Ov96SpriteSetElem *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4);

void ov96_021EB01C(Ov96SpriteSetElem *param_1, s32 param_2, s32 param_3, s32 param_4) {
    ov96_021EAD88(param_1, param_2 - param_1->unk_14, param_3 - (param_1->unk_28 + (param_1->unk_18 * 2 - param_1->unk_28) / 2), param_4);
    return;
}

void ov96_021EB03C(Ov96SpriteSetElem *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4) {
    int new_var;
    int v1;
    s32 v2;
    u32 v0;
    v1 = arg0->unk_28;
    v2 = arg0->unk_18 * 2;
    v0 = v2 - v1;
    new_var = (arg2 - ((v1 + (((s32)(v0 + (v0 >> 0x1F))) >> 1)) << 0xC)) + ((v2 - arg0->unk_2C[0]) << 0xC);
    *arg3 = arg1;
    *arg4 = new_var;
}
