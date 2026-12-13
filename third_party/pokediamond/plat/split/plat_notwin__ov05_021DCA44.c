/* ov05_021DCA44: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov05_021DC8BC.h"

void ov05_021DCA44(UnkStruct_ov05_021DC8BC *arg0, s32 arg1, s16 arg2) {
    UnkStruct_ov05_021DC90C *temp_r4;

    temp_r4 = &arg0->unk_00[arg1];
    if (temp_r4->unk_14 == 3) {
        temp_r4->unk_0C->unk_F66 = 5;
        temp_r4->unk_0C->unk_F64 = arg2;
    }
}
