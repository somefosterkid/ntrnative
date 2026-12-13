/* GTSSearchListing_HandleInput: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "system.h"

#include "../notwin/ov80_022302F8.h"

s32 ov80_0222E7A8(void *, s32, s32);
s32 GTSSearchListing_ShowMessage(void *, s32, s32, s32, s32);
BOOL PlaySE(u16 seqID);

s32 GTSSearchListing_HandleInput(UnkStruct_ov80_022302F8 *arg0) {
    if (gSystem.pressedKeys & 1) {
        GTSSearchListing_ShowMessage(arg0, 0x10, 1, 0, 0xF0F);
        GTSApplication_SetCurrentAndNextScreenInstruction(arg0, 3, 4);
        PlaySE(0x5DCU);
    } else if (gSystem.pressedKeys & 2) {
        arg0->unk_2C = 2;
        ov80_0222E7A8(arg0, 4, 0);
        PlaySE(0x5DCU);
    } else if (0x10 & gSystem.pressedKeys) {
        if (arg0->unk_B6 == 0) {
            arg0->unk_B6 = 1U;
            arg0->unk_2C = 6;
            PlaySE(0x5DCU);
        }
    } else if ((0x20 & gSystem.pressedKeys) && (arg0->unk_B6 != 0)) {
        arg0->unk_B6 = 0U;
        arg0->unk_2C = 6;
        PlaySE(0x5DCU);
    }
    return 3;
}
