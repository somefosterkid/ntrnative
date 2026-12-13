/* sub_02027348: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

#include "../notwin/sub_0202729C.h"

s32 sub_02026D34(void *, s32, s32);

void sub_02027348(UnkStruct_sub_02027348 *arg0, s32 arg1, s32 arg2) {
    s32 temp_r1;
    s32 var_r0;

    temp_r1 = arg0->unk_00;
    if ((temp_r1 == 0x1234) || (temp_r1 == 0x2345)) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        ErrorHandling_AssertFail();
    }
    sub_02026D34(arg0->unk_04, arg1, arg2);
}
