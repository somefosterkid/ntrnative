/* TouchScreen_CheckPressedHitTableID: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "system.h"

s32 IsTouchInCircle(u8 *, u16, u16);
s32 IsTouchInRectangle(u8 *, u16, u16);

s32 TouchScreen_CheckPressedHitTableID(u8 *arg0) {
    s32 var_r6;
    u8 *var_r4;
    u8 *var_r5;

    var_r5 = arg0;
    if (gSystem.touchPressed != 0) {
        var_r6 = 0;
        var_r4 = var_r5;
loop_2:
        if (*var_r5 == 0xFE) {
            if (IsTouchInCircle(var_r4, gSystem.touchX, gSystem.touchY) != 0) {
                return var_r6;
            }
            goto block_7;
        }
        if (IsTouchInRectangle(var_r4, gSystem.touchX, gSystem.touchY) != 0) {
            return var_r6;
        }
block_7:
        var_r5 += 4;
        var_r4 += 4;
        var_r6 += 1;
        goto loop_2;
    }
    return -1;
}
