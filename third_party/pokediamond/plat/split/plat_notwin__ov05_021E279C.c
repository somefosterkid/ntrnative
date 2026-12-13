/* ov05_021E279C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov05_021E279C.h"

void ov05_021E279C(UnkStruct_ov05_021E279C *arg0, s8 arg1, s8 arg2) {
    arg0->unk_A4 = arg0->unk_B4;
    arg0->unk_A8 = arg0->unk_08;
    arg0->unk_AC = 0;
    arg0->unk_AD = arg1;
    arg0->unk_AE = arg2;
    arg0->unk_AF = (u8) (arg0->unk_AF & ~0xF);
    arg0->unk_AF = (u8) (arg0->unk_AF & ~0x30);
}
