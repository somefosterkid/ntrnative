/* CalcMonDataRibbon: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

s32 CalcMonDataRibbon(s32 arg0, u32 arg1) {
    switch (arg1) {
    case 0:
        return arg0 + 0x7A;
    case 1:
        return arg0 + 0x7E;
    case 2:
        return arg0 + 0x82;
    case 3:
        return arg0 + 0x86;
    case 4:
        return arg0 + 0x8A;
    default:
        ErrorHandling_AssertFail();
        return 0x7A;
    }
}
