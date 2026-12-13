/* sub_02027A94: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

#include "../notwin/sub_020276A8.h"

void *sub_02027A94(UnkStruct_sub_02027A94 *arg0) {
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
    return arg0->unk_08;
}
