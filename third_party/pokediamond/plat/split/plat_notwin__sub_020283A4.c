/* sub_020283A4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

s32 sub_020283A4(s32 arg0, s32 arg1) {
    if (arg1 >= 0x20) {
        ErrorHandling_AssertFail();
    }
    return arg0 + 0x1D0 + (0x30 * arg1);
}
