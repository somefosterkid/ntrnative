/* GTSNetworkHandler_WaitForFrameDelay: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_022353F4.h"

s32 GTSNetworkHandler_WaitForFrameDelay(UnkStruct_ov80_022353F4 *arg0) {
    arg0->unk_FDC = (s32) (arg0->unk_FDC - 1);
    if (arg0->unk_FDC == 0) {
        arg0->unk_2C = 0x20;
    }
    return 3;
}
