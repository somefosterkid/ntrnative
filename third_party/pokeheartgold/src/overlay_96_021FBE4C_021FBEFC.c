#include "global.h"

#include "sprite.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_lane_fx.h"


void ov96_021FBE54(Ov96Digit *, s32);

void ov96_021FBEFC(Ov96Digit *arg0, s32 arg1);

void ov96_021FBEFC(Ov96Digit *arg0, s32 arg1) {
    VecFx32 sp4;
    Sprite *sp0;
    Sprite *temp_r6;
    VecFx32 *temp_r0;

    if (arg0->active != 0) {
        temp_r6 = ov96_021EB5B8(arg0->obj0);
        sp0 = ov96_021EB5B8(arg0->obj1);
        temp_r0 = Sprite_GetMatrixPtr(temp_r6);
        sp4 = *(VecFx32 *)((u8 *)temp_r0);
        sp4.y += arg1 << 0xC;
        Sprite_SetMatrix(temp_r6, &sp4);
        Sprite_SetMatrix(sp0, &sp4);
        if (sp4.y >= 0x208000) {
            ov96_021FBE54(arg0, 0);
        }
    }
}
