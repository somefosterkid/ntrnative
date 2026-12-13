/* sub_02027448: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

#include "../notwin/sub_02027380.h"

void sub_02027448(UnkStruct_sub_02027448 *arg0, s8 arg1) {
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
    arg0->unk_70 = arg1;
}
