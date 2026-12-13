/* GTSSearch_WaitForResultsReveal: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_02230B94.h"

s32 GTSSearch_ShowMessage(void *, s32, s32, s32, s32);

s32 GTSSearch_WaitForResultsReveal(UnkStruct_ov80_02230EFC *arg0) {
    arg0->unk_FDC = (s32) (arg0->unk_FDC + 1);
    if ((s32) arg0->unk_FDC > 0x2D) {
        GTSSearch_ShowMessage(arg0, 0x20, 1, 0, 0xF0F);
        GTSApplication_SetCurrentAndNextScreenInstruction(arg0, 0x14, 1);
        arg0->unk_FEE = 1;
    }
    return 3;
}
