#include "global.h"

#include "overlay_96_lane_fx.h"

s32 ov96_021FC164(Ov96LaneFx *arg0, s32 arg1, s32 arg2);

s32 ov96_021FC164(Ov96LaneFx *arg0, s32 arg1, s32 arg2) {
    s32 var_r2;

    var_r2 = (arg2 / 8);
    if (arg0->flags[arg1][var_r2] == 0) {
        var_r2 = -1;
    }
    return var_r2;
}
