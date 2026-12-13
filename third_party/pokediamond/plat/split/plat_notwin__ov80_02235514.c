/* GTSNetworkHandler_WaitForText: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_02235470.h"

s32 sub_0201BD70(u8);

s32 GTSNetworkHandler_WaitForText(UnkStruct_ov80_02235514 *arg0) {
    if (sub_0201BD70((u8) arg0->unk_B80) == 0) {
        arg0->unk_2C = (s32) arg0->unk_30;
    }
    return 3;
}
