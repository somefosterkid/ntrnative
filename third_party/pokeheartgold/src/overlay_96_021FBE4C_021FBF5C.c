#include "global.h"

#include "sprite.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_lane_fx.h"


void ov96_021FBF5C(Ov96Digit *arg0, s16 *arg1);

void ov96_021FBF5C(Ov96Digit *arg0, s16 *arg1) {
    VecFx32 *vecFx32;
    s32 v0;
    s32 v1;

    vecFx32 = Sprite_GetMatrixPtr(ov96_021EB5B8(arg0->obj0));
    arg1[2] = 0x40;
    arg1[3] = 0x10;
    v1 = vecFx32->x;
    arg1[0] = (s16)(((s32)(v1 + ((u32)(v1 >> 0xB) >> 0x14)) >> 0xC) - 0x20);
    v0 = vecFx32->y;
    arg1[1] = (s16)(((s32)(v0 + ((u32)(v0 >> 0xB) >> 0x14)) >> 0xC) - 0x10);
}
