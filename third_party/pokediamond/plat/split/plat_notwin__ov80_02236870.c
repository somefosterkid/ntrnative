/* ov80_02236870: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "base/dwc_connectinet.h"

#include "../notwin/ov80_02236844.h"

s32 ov04_021DDE7C(s32);
s32 ov04_021DDEE0(void *, s32, s32, s32);

void ov80_02236870(UnkStruct_ov80_02236870 *arg0) {
    ov04_021DDEE0(arg0->unk_50, 2, 1, 0x14);
    ov04_021DDE7C(2);
    DWC_ConnectInetAsync();
    arg0->unk_2C = 3;
}
