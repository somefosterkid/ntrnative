#include "global.h"

#include "error_handling.h"
#include "overlay_96_sprite_res_man.h"

void ov96_021EB06C(Ov96SpriteSetElem *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4);

void ov96_021EB06C(Ov96SpriteSetElem *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4) {
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r5;
    u32 temp_r2;

    if (arg0->spriteA == NULL) {
        GF_AssertFail();
        return;
    }
    temp_r5 = arg0->unk_18 * 2;
    temp_r3 = arg0->unk_28;
    temp_r2 = temp_r5 - temp_r3;
    temp_r4 = arg2 - (temp_r3 + ((s32)(temp_r2 + (temp_r2 >> 0x1F)) >> 1));
    temp_r3 = (temp_r4 + temp_r5) - arg0->unk_10;
    *arg3 = arg1;
    *arg4 = temp_r3;
}
