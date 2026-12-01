#include "global.h"

#include "overlay_96_lane_fx.h"

Ov96Digit *ov96_021FBF90(Ov96LaneFx *, s32, s32);

void ov96_021FC0FC(Ov96LaneFx *arg0, s32 arg1, s32 arg2);

void ov96_021FC0FC(Ov96LaneFx *arg0, s32 arg1, s32 arg2) {
    s32 q;
    s32 r;
    s32 idx;

    q = arg1 / 8;
    if (q != 0) {
        r = arg1 - q * 8;
        idx = q - 1;
        if (idx < 0x200) {
            if (arg0->flags[arg2][idx] != 0) {
                if (arg0->last[arg2] < idx) {
                    arg0->last[arg2] = idx;
                    ov96_021FBF90(arg0, arg2, r);
                }
            }
        }
    }
}
