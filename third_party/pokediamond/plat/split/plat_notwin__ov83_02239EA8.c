/* ov83_02239EA8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov83_02239EA8.h"

extern s32 ov83_0223CADC;

void ov83_02239EA8(UnkStruct_ov83_02239EA8 *arg0, s32 *arg1, s32 arg2) {
    ov83_0223CADC = 0;
    arg0->unk_15F4 = arg2;
    *arg1 = 0x1011;
}
