/* GTSNetworkHandler_WaitForSaveComplete: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "savedata.h"

#include "../notwin/ov80_022353F4.h"

s32 ov80_0222E8D8(void *);

s32 GTSNetworkHandler_WaitForSaveComplete(UnkStruct_ov80_02235430 *arg0) {
    if (SaveData_SaveStateMain(arg0->unk_00->unk_20) == 2) {
        arg0->unk_2C = (s32) arg0->unk_FE6;
        ov80_0222E8D8(arg0);
    }
    return 3;
}
