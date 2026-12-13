/* sub_0202B548: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

s32 sub_0202B548(s32 arg0, u32 arg1) {
    s32 var_r4;

    var_r4 = 0;
    switch (arg1) {
    case 0:
        break;
    case 1:
        var_r4 = arg0 + 0x18C;
        break;
    case 2:
        var_r4 = arg0 + 0xC;
        break;
    case 3:
        var_r4 = arg0 + 0xCC;
        break;
    case 4:
        ErrorHandling_AssertFail();
        break;
    }
    return var_r4;
}
