#include "global.h"

#include "error_handling.h"
#include "overlay_96_ov96_digit_work.h"

u32 ov96_02219940(Ov96DigitWork *work, u32 param_2, u8 param_3);

void ov96_02219DD0(Ov96DigitWork *work, u32, u32);
void ov96_02219F50(Ov96DigitWork *work, u32, s32);
void ov96_0221996C(Ov96DigitWork *work, u32 arg1, u32 arg2, s32 arg3);

u32 ov96_02219940(Ov96DigitWork *work, u32 param_2, u8 param_3) {
    if ((param_2 == 0) || ((3 + 1) <= param_2)) {
        GF_AssertFail();
    }
    work->counters[param_2] = work->counters[param_2] + 1;
    if (0xc < work->counters[param_2]) {
        work->counters[param_2] = 0;
        return 1;
    }
    return 0;
}

void ov96_0221996C(Ov96DigitWork *arg0, u32 arg1, u32 arg2, s32 arg3) {
    if (arg0 == NULL) {
        GF_AssertFail();
    }
    if (arg1 >= 4U) {
        GF_AssertFail();
    }
    if (arg2 >= 3U) {
        GF_AssertFail();
    }
    if (arg3 == 0) {
        ov96_02219DD0(arg0, arg1, arg2);
    }
    ov96_02219F50(arg0, arg1, arg3);
}
