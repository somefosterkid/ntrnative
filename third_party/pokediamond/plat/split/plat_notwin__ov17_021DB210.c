/* ov17_021DB210: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov17_021DB210.h"

s32 ov17_021D7A4C(void);
s32 ov17_021DA0C4(s32, void *, s32);
s32 ov17_021DA178(s32);
s32 ov17_021DA26C(s32, s32, s32);
u8 ov17_021DA608(s32, s32, s32);
s32 ov17_021DA95C(void *, s32, s32);
s32 ov17_021DB534(void *);
s32 ov17_021DB548(void **, s32 *, s32 *, s32 *, s32 *);
s32 ov17_021DB588(void **, s32 *, s32 *, s32 *, s32 *);
s32 ov17_021DB59C(void *, s32, s32, s32, s32, s32);
s32 ov17_021DBBB8(void *, s32 *, s32 *);
s32 ov17_021DBC08(void *, s32 *, s32 *);
s32 ov17_021DCB48(s32, s32, s32, s32);
u32 MTRandom(void);
BOOL PlaySE(u16 seqID);

void ov17_021DB210(void **arg0) {
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    UnkStruct_ov17_021DB210 *temp_r4;
    s32 *temp_r5_4;
    s32 temp_r5;
    s32 temp_r6;

    temp_r4 = *arg0;
    if (temp_r4->unk_10 == NULL) {
        return;
    }
    ov17_021DB588(arg0, &sp24, &sp20, &sp1C, &sp18);
    temp_r5 = ov17_021DA26C(temp_r4->unk_04, sp1C, sp24);
    temp_r5 += ov17_021DA26C(temp_r4->unk_04, sp18, sp24);
    temp_r5 += ov17_021DA26C(temp_r4->unk_04, sp1C, sp20);
    temp_r5 += ov17_021DA26C(temp_r4->unk_04, sp18, sp20);
    if (temp_r5 >= 4) {
        if (ov17_021DA0C4(temp_r4->unk_04, temp_r4->unk_10, temp_r4->unk_00->unk_30) == 0) {
            spC = temp_r4->unk_1C;
            sp8 = temp_r4->unk_1E;
            PlaySE(0x683U);
            ov17_021DCB48(temp_r4->unk_0C, 0x1A, 0x151, 3);
            ov17_021DB59C(temp_r4, 4, spC, sp8, temp_r4->unk_10->unk_04, temp_r4->unk_21);
        } else {
            ov17_021DA178(temp_r4->unk_04);
            ov17_021D7A4C();
            temp_r4->unk_30 = 0;
            PlaySE(0x5EAU);
        }
    } else {
        temp_r5_4 = temp_r4->unk_10->unk_00;
        ov17_021DB548(arg0, &sp24, &sp20, &sp1C, &sp18);
        temp_r6 = ov17_021DA95C(temp_r4->unk_08, sp1C, sp24);
        if ((temp_r6 + ov17_021DA95C(temp_r4->unk_08, sp18, sp20)) < 2) {
            if (temp_r4->unk_20 == 1) {
                ov17_021DBC08(temp_r4->unk_10, &sp14, &sp10);
                spC = (MTRandom() % (u32) (0x6C - sp14)) + 0xA;
                sp8 = (MTRandom() % (u32) (0x7D - sp10)) + 0x12;
            } else {
                spC = temp_r4->unk_1C;
                sp8 = temp_r4->unk_1E;
            }
            PlaySE(0x683U);
        } else {
            ov17_021DBBB8(temp_r4->unk_10, &spC, &sp8);
            PlaySE(0x5EBU);
        }
        if (temp_r4->unk_20 == 1) {
            temp_r4->unk_21 = ov17_021DA608(temp_r4->unk_10->unk_04, *temp_r5_4, temp_r4->unk_08->unk_04);
        }
        ov17_021DB59C(temp_r4, 4, spC, sp8, temp_r4->unk_10->unk_04, temp_r4->unk_21);
    }
    ov17_021DB534(temp_r4);
}
