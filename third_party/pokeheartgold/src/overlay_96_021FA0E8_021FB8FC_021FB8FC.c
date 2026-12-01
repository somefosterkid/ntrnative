#include "global.h"

#include "overlay_96_lane_fx.h"
#include "overlay_96_sprite_res_man.h"

void ov96_021FB8FC(Ov96LaneAnim *arg0, s32 arg1, u32 arg2);

void ov96_021FB8FC(Ov96LaneAnim *arg0, s32 arg1, u32 arg2) {
    f32 temp_r0;
    f32 temp_r0_2;
    f32 var_r5;

    if (arg1 != 0) {
        var_r5 = (f32)(100.0 - (10.0 * (double)(arg0->unk_38 - (u8)(arg0->frame - 1))));
    } else {
        temp_r0 = (f32)(100.0 - (10.0 * (double)(u8)(arg0->frame - 1)));
        var_r5 = temp_r0;
        if (temp_r0 < 0.0f) {
            var_r5 = 10.0f;
        }
    }
    temp_r0_2 = (f32)((double)var_r5 / 100.0);
    ov96_021EB10C(arg0->fx, temp_r0_2, temp_r0_2);
}
