/* sub_0202787C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "inlines.h"
#include "struct_defs/struct_02029C88.h"

void sub_0202787C(UnkStruct_02029C88 *param0, u8 param1) {
    s32 var_r0;
    u32 temp_r1;

    temp_r1 = param0->integrity;
    if ((temp_r1 == 0x1234) || (temp_r1 == 0x2345)) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        ErrorHandling_AssertFail();
    }
    param0->unk_94 = param1;
}
