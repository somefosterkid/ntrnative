/* sub_02026D34: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "overlay022/ov22_02259098.h"

s32 PhotoPokemon_SetDataFromMon(s32, s32, u8, u8, s32);

void sub_02026D34(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp8;
    s32 sp4;
    s32 temp_r4;

    ov22_02259250(arg2, &sp4, &sp8);
    temp_r4 = ov22_022591E0(arg2);
    if (sp4 >= 0x100) {
        ErrorHandling_AssertFail();
    }
    if (sp8 >= 0x100) {
        ErrorHandling_AssertFail();
    }
    if (temp_r4 <= -0x80) {
        ErrorHandling_AssertFail();
    }
    PhotoPokemon_SetDataFromMon(arg0, arg1, (u8) sp4, (u8) sp8, (s32) (s8) temp_r4);
}
