/* sub_02028404: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "string_gf.h"

void sub_02028404(s32 arg0, s32 arg1, String *arg2) {
    if (arg1 >= 0x20) {
        ErrorHandling_AssertFail();
    }
    String_ToChars(arg2, arg0 + 0x1C0 + (0x30 * arg1), 0x10U);
}
