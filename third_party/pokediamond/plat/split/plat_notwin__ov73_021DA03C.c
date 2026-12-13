/* ov73_021DA03C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov73_021DA03C.h"

s32 ov73_021D9574(void *, s32, s32, s32);

void ov73_021DA03C(UnkStruct_ov73_021DA03C *arg0) {
    arg0->unk_6C = 1;
    arg0->unk_70 = 0;
    ov73_021D9574(arg0->unk_58, 0x1000, 0xFAE, 4);
}
