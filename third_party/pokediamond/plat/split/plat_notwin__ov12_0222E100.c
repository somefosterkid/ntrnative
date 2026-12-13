/* ov12_0222E100: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov12_0222E100.h"

s32 ov12_02241050(void *, void *, s32, s32);
s32 ov12_022411F4(void *, u8, u8, u8);

s32 ov12_0222E100(UnkStruct_ov12_0222E100_0 *arg0, u16 *arg1) {
    UnkStruct_ov12_0222E100 *temp_r3;

    if (*arg1 == 0) {
        if (ov12_02241050(arg0->unk_C30, arg0, 2, 0) == 1) {
            *arg1 += 1;
        }
    } else {
        temp_r3 = arg0->unk_00;
        if (ov12_022411F4(arg0->unk_C30, temp_r3->unk_127, temp_r3->unk_123, temp_r3->unk_11C) == 1) {
            return 1;
        }
    }
    return 0;
}
