#include "global.h"

#include "error_handling.h"
#include "overlay_96_ov96hurdle_work.h"

void ov96_02207818(Ov96HurdleRing *);

void ov96_02207870(Ov96HurdleWork *arg0);

void ov96_02207870(Ov96HurdleWork *arg0) {
    s32 temp_r6;
    s32 var_r4;
    var_r4 = 0;
    temp_r6 = 5 - (arg0->ring.count);
    if (temp_r6 > 0) {
        do {
            ov96_02207818(&arg0->ring);
            arg0->ring.count += 1;
            if (((u32)(arg0->ring.count)) > 5U) {
                GF_AssertFail();
            }
            var_r4 += 1;
        } while (var_r4 < temp_r6);
    }
}
