/* ov80_02236A00: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_022369F0.h"

s32 ov80_0222DB98(void);
s32 ov80_0222DBB8(void);
s32 ov80_0222E7A8(void *, s32, s32);
s32 ov80_0222E8D8(void *);
void NetworkError_DisplayGTSCriticalError(void);

s32 ov80_02236A00(UnkStruct_ov80_02236A00 *arg0) {
    s32 temp_r0;
    u32 temp_r1;

    if (ov80_0222DB98() != 0) {
        temp_r0 = ov80_0222DBB8();
        temp_r1 = temp_r0 + 0xF;
        switch (temp_r1) {
        case 15:
            ov80_0222E7A8(arg0, 1, 0);
            arg0->unk_2C = 9;
            break;
        case 16:
            arg0->unk_3C = temp_r0;
            arg0->unk_2C = 0x13;
            break;
        case 14:
        case 17:
            arg0->unk_3C = temp_r0;
            arg0->unk_2C = 0x13;
            break;
        case 0:
        case 3:
            arg0->unk_3C = temp_r0;
            arg0->unk_2C = 0x13;
            break;
        case 1:
        case 13:
            arg0->unk_3C = temp_r0;
            arg0->unk_2C = 0x13;
            break;
        case 2:
            ov80_0222E8D8(arg0);
            NetworkError_DisplayGTSCriticalError();
            break;
        }
    }
    ov80_0222E8D8(arg0);
    return 3;
}
