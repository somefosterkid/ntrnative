/* sub_020283C0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "string_gf.h"

void sub_020283C0(s32 arg0, s32 arg1, String *arg2) {
    if (arg1 >= 0x20) {
        ErrorHandling_AssertFail();
    }
    String_ToChars(arg2, arg0 + 0x1D0 + (0x30 * arg1), 0x10U);
}
