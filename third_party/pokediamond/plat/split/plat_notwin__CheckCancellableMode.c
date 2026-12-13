/* CheckCancellableMode: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/NewPartyMenuApplication.h"

void CheckCancellableMode(UnkStruct_CheckCancellableMode *arg0) {
    UnkStruct_CheckCancellableMode_2 *temp_r1;

    if (arg0->unk_5A4->unk_20 & 0x80) {
        arg0->unk_B23 = (u8) (arg0->unk_B23 | 0x80);
        temp_r1 = (struct UnkStruct_CheckCancellableMode_2 *)arg0->unk_5A4;
        temp_r1->unk_20 = (u8) (temp_r1->unk_20 ^ 0x80);
        return;
    }
    arg0->unk_B23 = (u8) (arg0->unk_B23 & ~0x80);
}
