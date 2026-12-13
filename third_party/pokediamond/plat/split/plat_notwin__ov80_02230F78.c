/* GTSSearch_ShowServerMaintenanceMessage: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_02230B94.h"

s32 GTSSearch_ShowMessage(void *, s32, s32, s32, s32);
BOOL PlaySE(u16 seqID);

s32 GTSSearch_ShowServerMaintenanceMessage(UnkStruct_ov80_02230F78 *arg0) {
    GTSSearch_ShowMessage(arg0, 0x8F, 4, 0, 0xF0F);
    GTSApplication_SetCurrentAndNextScreenInstruction(arg0, 0x15, 0x1B);
    arg0->unk_FDC = 0;
    PlaySE(0x5F3U);
    return 3;
}
