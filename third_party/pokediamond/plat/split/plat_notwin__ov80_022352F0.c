/* GTSNetworkHandler_ShowCommsError: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_0223522C.h"


void GTSNetworkHandler_ShowCommsError(UnkStruct_ov80_022352F0 *arg0) {
    s32 var_r2;
    u32 temp_r1;

    var_r2 = 0x90;
    temp_r1 = arg0->unk_3C + 0xF;
    switch (temp_r1) {
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        var_r2 = 0x1A;
        break;
    case 14:
        var_r2 = 0x8D;
        break;
    case 1:
    case 13:
        var_r2 = 0x92;
        break;
    }
    GTSApplication_DisplayStatusMessage(arg0, arg0->unk_B34, var_r2, 1, 0xF0F);
}
