/* ov11_0223F7CC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov11_0223F770.h"

s32 ov11_022431DC(void *, s32, s32);
u16 LCRandom(void);

void ov11_0223F7CC(s32 arg0, UnkStruct_ov11_0223F7CC *arg1) {
    u8 temp_r1;
    u8 temp_r1_2;

    ov11_022431DC(arg1, 1, 0xE4);
    arg1->unk_64 = 0;
    arg1->unk_6C = 1;
    arg1->unk_08 = 0x15;
    arg1->unk_0C = 0x27;
    arg1->unk_138 = (s32) ((s32) LCRandom() % 10);
    temp_r1 = arg1->unk_311D;
    if (temp_r1 != 0) {
        arg1->unk_311D = (u8) (temp_r1 - 1);
    }
    if (arg1->unk_138 != 0) {
        arg1->unk_130 = 1;
        temp_r1_2 = arg1->unk_311C;
        if (temp_r1_2 != 0) {
            arg1->unk_311C = (u8) (temp_r1_2 - 1);
        }
    }
}
