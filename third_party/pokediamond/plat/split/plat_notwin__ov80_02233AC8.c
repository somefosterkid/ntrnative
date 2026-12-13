/* ov80_02233AC8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_0223390C.h"

s32 ov80_02234560(void *, void *, s32);

s32 ov80_02233AC8(UnkStruct_ov80_02233AC8 *arg0) {
    arg0->unk_FD4 = ov80_02234560(arg0->unk_FC8, arg0->unk_ED8, arg0->unk_B34);
    arg0->unk_B0 = 0xFFFF;
    arg0->unk_2C = 9;
    return 3;
}
