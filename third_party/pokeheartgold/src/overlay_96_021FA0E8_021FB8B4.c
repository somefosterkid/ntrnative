#include "global.h"

#include "overlay_96_lane_fx.h"
#include "overlay_96_sprite_res_man.h"

void ov96_021FB8B4(Ov96LaneAnim *param_1, s32 param_2);

void ov96_021FB8B4(Ov96LaneAnim *param_1, s32 param_2) {
    f32 scale;

    if (param_2 < 0) {
        param_2 = 0;
    }
    scale = (f32)((2.0 * (double)param_2 + 100.0) / 100.0);
    ov96_021EB10C(param_1->fx, scale, scale);
    return;
}
