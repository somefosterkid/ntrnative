/* sub_0202B584: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

s32 sub_0202B584(s32 arg0, u32 arg1) {
    s32 var_r4;

    var_r4 = 0;
    switch (arg1) {
    case 0:
        break;
    case 2:
        var_r4 = arg0 + 0x24C;
        break;
    case 3:
        var_r4 = arg0 + 0x6CC;
        break;
    case 1:
        var_r4 = arg0 + 0x90C;
        break;
    case 4:
        ErrorHandling_AssertFail();
        break;
    }
    return var_r4;
}
