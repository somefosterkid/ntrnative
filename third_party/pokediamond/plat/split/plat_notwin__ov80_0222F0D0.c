/* GTSMainMenu_WaitLogoutAnimation: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_0222EEC0.h"

s32 GTSMainMenu_WaitLogoutAnimation(UnkStruct_ov80_0222F0D0 *arg0) {
    if (arg0->unk_FEC != 0) {
        arg0->unk_2C = 9;
    }
    return 3;
}
