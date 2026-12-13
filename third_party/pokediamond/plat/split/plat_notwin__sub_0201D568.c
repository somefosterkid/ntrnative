/* sub_0201D568: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_0201D568.h"

s32 TryGetFreeTransferSpace(s32, s32 *, s32 *, s32, s32 *, s32 *);
s32 ReserveTransferRangeByOffsetAndSize(s32, s32, s32, s32, s32);
s32 sub_0201DF44(s32, s32, s32 *, s32 *);
s32 sub_0201DF94(s32, s32);

s32 sub_0201D568(s32 arg0, s32 arg1, s32 arg2, UnkStruct_sub_0201D568 *arg3) {
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 var_r7;

    if (arg1 == 0) {
        var_r7 = sub_0201DF44(arg0, arg2, &sp14, &sp10);
        if (var_r7 != 0) {
            sub_0201DF94(arg0, arg2);
            arg3->unk_08 = arg2;
            arg3->unk_00 = arg0;
            if (arg2 == 1) {
                arg3->unk_04 = sp14;
            } else {
                arg3->unk_04 = sp10;
            }
        }
    } else {
        var_r7 = TryGetFreeTransferSpace(arg2, &sp14, &sp10, arg0, &spC, &sp8);
        if (var_r7 != 0) {
            ReserveTransferRangeByOffsetAndSize(arg2, sp14, sp10, spC, sp8);
            arg3->unk_08 = arg2;
            if (arg2 == 1) {
                arg3->unk_00 = spC;
                arg3->unk_04 = sp14;
            } else {
                arg3->unk_00 = sp8;
                arg3->unk_04 = sp10;
            }
        }
    }
    return var_r7;
}
