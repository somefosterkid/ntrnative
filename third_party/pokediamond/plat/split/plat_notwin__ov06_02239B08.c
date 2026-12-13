/* ov06_02239B08: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov06_02239B08.h"

s32 ov06_0223A428(s32);
s32 ov06_0223A644(s32);
s32 ov06_0223AC78(s32, s32);

void ov06_02239B08(s32 arg0, s32 arg1, UnkStruct_ov06_02239B08 *arg2) {
    memset(arg2, 0, 0x74U);
    arg2->unk_44 = ov06_0223AC78(4, arg1);
    arg2->unk_48 = ov06_0223A428(4);
    arg2->unk_4C = ov06_0223A644(4);
    arg2->unk_00 = 0;
}
