/* ov73_021D78B8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite.h"

#include "../notwin/ov73_021D769C.h"

s32 ov73_021D97F0(void *);
s32 ov73_021D98B8(void *);
s32 ov73_021D9AB4(void *);
s32 ov73_021D9AF0(void *);
s32 ov73_021D9E24(void *);
s32 ov73_021D9E3C(void *);
s32 ov73_021D9E6C(void *);
s32 ov73_021DA03C(void *);
s32 ov73_021DA1D8(void *, s32);
s32 ov73_021DB26C(void *, s32, s32);
BOOL PlaySE(u16 seqID);
u16 sub_0202022C(const Sprite *sprite);

s32 ov73_021D78B8(void *arg0, UnkStruct_ov73_021D78B8 *arg1, u32 *arg2) {
    s32 temp_r0_4;
    s32 temp_r6;
    u16 temp_r0_3;

    switch (*arg2) {
    case 0:
        ov73_021DB26C(arg1->unk_1418, arg1->unk_00, arg1->unk_20);
        *arg2 += 1;
        break;
    case 1:
        ov73_021D97F0(arg1->unk_35C);
        *arg2 += 1;
        break;
    case 2:
        if (ov73_021D98B8(arg1->unk_35C) == 1) {
            *arg2 += 1;
            ov73_021D9AB4(arg1->unk_54C);
            arg1->unk_1C = 0x18;
        }
        break;
    case 3:
        if (arg1->unk_1C > 0) {
            arg1->unk_1C -= 1;
        } else {
            ov73_021D9E3C(arg1->unk_598);
            *arg2 += 1;
        }
        break;
    case 4:
        if (ov73_021D9E6C(arg1->unk_598) != 0) {
            ov73_021D9AF0(arg1->unk_54C);
            ov73_021D9E24(arg1->unk_580);
            *arg2 += 1;
        }
        break;
    case 5:
        temp_r6 = ov73_021D9E6C(arg1->unk_580);
        temp_r0_3 = sub_0202022C(arg1->unk_588);
        temp_r0_4 = (temp_r0_3 + 1) / 3;
        if (arg1->unk_358 != temp_r0_4) {
            if ((s32)temp_r0_3 < 0xA) {
                PlaySE(0x6BDU);
            } else {
                PlaySE(0x6BEU);
            }
            arg1->unk_358 = temp_r0_4;
        }
        if (temp_r6 != 0) {
            ov73_021DA1D8(arg1->unk_61C, 1);
            ov73_021DA03C(arg1->unk_5A4);
            return arg1->unk_0C + 1;
        }
        break;
    }
    return arg1->unk_0C;
}
