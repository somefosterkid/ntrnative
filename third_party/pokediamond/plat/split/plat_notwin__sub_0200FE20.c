/* sub_0200FE20: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_0200FE20.h"

s32 sub_0200F1A8(void *, void *, void *, void *, void *, s32);
s32 sub_0200F67C(s32, u8, u8, u8, s32, s32, s32, s32, s32, s32);

void sub_0200FE20(UnkStruct_sub_0200FE20 *arg0, UnkStruct_sub_0200FE20_1 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    sub_0200F1A8(arg0, arg0->unk_20, arg0->unk_10, arg1, arg1->unk_10, arg2);
    arg0->unk_30 = arg4;
    arg0->unk_34 = (s32) arg1->unk_20;
    arg0->unk_38 = arg2;
    arg0->unk_3C = arg3;
    arg0->unk_40 = 0;
    arg0->unk_48 = arg5;
    arg0->unk_44 = (s32) arg1->unk_23;
    sub_0200F67C(arg5, arg1->unk_21, arg1->unk_22, arg1->unk_20, arg4, arg1->unk_00, arg1->unk_04, arg1->unk_08, arg1->unk_0C, arg0->unk_44);
}
