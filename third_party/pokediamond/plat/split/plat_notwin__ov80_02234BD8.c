/* ov80_02234BD8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_022348CC.h"

s32 ov80_0222DC68(void *);
s32 ov80_02235820(void *, s32, s32);

s32 ov80_02234BD8(UnkStruct_ov80_02234BD8 *arg0) {
    ov80_0222DC68(arg0->unk_D4);
    arg0->unk_2C = 8;
    ov80_02235820(arg0, 9, 0xB);
    return 3;
}
