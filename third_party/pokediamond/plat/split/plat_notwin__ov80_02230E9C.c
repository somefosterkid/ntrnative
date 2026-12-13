/* GTSSearch_ShowResultsMessage: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_02230B94.h"

s32 GTSSearch_ShowMessage(void *, s32, s32, s32, s32);
BOOL PlaySE(u16 seqID);

s32 GTSSearch_ShowResultsMessage(UnkStruct_ov80_02230E9C *arg0) {
    if (arg0->unk_C0 == 0) {
        GTSSearch_ShowMessage(arg0, 0xE, 1, 0, 0xF0F);
        GTSApplication_SetCurrentAndNextScreenInstruction(arg0, 0x14, 1);
        PlaySE(0x5F3U);
    } else {
        GTSSearch_ShowMessage(arg0, 0x1E, 1, 0, 0xF0F);
        GTSApplication_SetCurrentAndNextScreenInstruction(arg0, 0x14, 0x12);
        arg0->unk_FDC = 0;
    }
    return 3;
}
