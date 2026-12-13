/* Underground_TryAddGoodPC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_02025D6C.h"

s32 Underground_TryAddGoodPC(s32 arg0, u8 arg1) {
    s32 var_r5;
    UnkStruct_sub_02025D6C *temp_r4;

    var_r5 = 0;
loop_1:
    temp_r4 = arg0 + var_r5;
    if (temp_r4->unk_810 == 0) {
        temp_r4->unk_810 = arg1;
        return 1;
    }
    var_r5 += 1;
    if (var_r5 >= 0xC8) {
        return 0;
    }
    goto loop_1;
}
