/* GTSWFCInit_FatalError: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_022369F0.h"


s32 GTSWFCInit_FatalError(UnkStruct_ov80_02236B50 *arg0) {
    s32 var_r2;
    u32 temp_r0;

    var_r2 = 0;
    temp_r0 = arg0->unk_3C + 0xF;
    switch (temp_r0) {
    case 16:
        var_r2 = 0x8C;
        break;
    case 14:
    case 17:
        var_r2 = 0x8D;
        break;
    case 1:
    case 13:
        var_r2 = 0x92;
        break;
    case 0:
    case 3:
    case 10:
    case 12:
        var_r2 = 0x91;
        break;
    }
    GTSApplication_DisplayStatusMessage(arg0, arg0->unk_B34, var_r2, 1, 0xF0F);
    GTSApplication_SetCurrentAndNextScreenInstruction(arg0, 0xA, 0x14);
    return 3;
}
