/* GTSSearch_WaitForSearchResults: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_02230B94.h"

s32 ov80_0222DB98(void);
s32 ov80_0222DBB8(void);
void sub_020054F0(u16 seqID, int fadeOutFrames);
void NetworkError_DisplayGTSCriticalError(void);

s32 GTSSearch_WaitForSearchResults(UnkStruct_ov80_02230E14 *arg0) {
    s32 temp_r0;
    u32 temp_r0_2;

    if (ov80_0222DB98() != 0) {
        temp_r0 = ov80_0222DBB8();
        temp_r0_2 = temp_r0 + 0xF;
        switch (temp_r0_2) {
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
            arg0->unk_C0 = temp_r0;
            sub_020054F0(0x5FFU, 0);
            GTSAvatar_ShowSearchResults(arg0, temp_r0, 1);
            arg0->unk_2C = 0x11;
            break;
        case 1:
        case 13:
            arg0->unk_2C = 0x1A;
            break;
        case 2:
            NetworkError_DisplayGTSCriticalError();
            break;
        case 0:
        case 3:
            arg0->unk_2C = 0x13;
            break;
        }
    }
    return 3;
}
