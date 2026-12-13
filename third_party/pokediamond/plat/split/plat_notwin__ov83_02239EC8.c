/* ov83_02239EC8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov83_02239EA8.h"

s32 DWC_NdCleanupAsync(s32 *);
extern s32 ov83_02239F28;
extern UnkStruct_ov83_02239EC8 ov83_0223CADC;

void ov83_02239EC8(UnkStruct_ov83_02239EC8_1 *arg0, s32 arg1, s32 *arg2, s32 arg3) {
    ov83_0223CADC.unk_08 = 0;
    ov83_0223CADC.unk_04 = arg1;
    arg0->unk_15F4 = arg3;
    *arg2 = 0x1012;
    DWC_NdCleanupAsync(&ov83_02239F28);
}
