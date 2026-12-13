/* ov05_021DCDA0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov05_021DCBFC.h"

s32 ov05_021DC7B0(s32, s32, s32, s32, s32, s32);

void ov05_021DCDA0(UnkStruct_ov05_021DCDA0_1 *arg0, s32 arg1, UnkStruct_ov05_021DCDA0 *arg2) {
    if (arg1 != -1) {
        arg2->unk_08 = ov05_021DC7B0(arg0->unk_18, 2, arg1, arg0->unk_10, arg0->unk_108, 0);
    }
}
