/* GTSNetworkHandler_ShowAlreadyTradedError: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_0223522C.h"

s32 ov80_0222E7A8(void *, s32, s32);
s32 ov80_0222E8D8(void *);
s32 ov80_02235C40(void *);

s32 GTSNetworkHandler_ShowAlreadyTradedError(UnkStruct_ov80_022352AC *arg0) {
    GTSApplication_DisplayStatusMessage(arg0, arg0->unk_B34, 0x89, 1, 0xF0F);
    GTSApplication_SetCurrentAndNextScreenInstruction(arg0, 0x25, 0x24);
    ov80_0222E7A8(arg0, 1, 0);
    ov80_0222E8D8(arg0);
    ov80_02235C40(arg0);
    return 3;
}
