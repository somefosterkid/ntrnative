/* GTSNetworkHandler_WaitForSaveProceed: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "savedata.h"

#include "../notwin/ov80_022353F4.h"

s32 GTSNetworkHandler_WaitForSaveProceed(UnkStruct_ov80_02235410 *arg0) {
    if (SaveData_SaveStateMain(arg0->unk_00->unk_20) == 1) {
        arg0->unk_2C = (s32) arg0->unk_FE4;
    }
    return 3;
}
