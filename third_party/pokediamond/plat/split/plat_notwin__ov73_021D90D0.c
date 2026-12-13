/* ov73_021D90D0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "communication_system.h"

#include "../notwin/ov73_021D90D0.h"

s32 ov73_021D91D4(s32, s32, void *, s32);

void ov73_021D90D0(s32 arg0, void *arg1, s32 arg2, UnkStruct_ov73_021D90D0 *arg3) {
    if (arg3->unk_00 == 1) {
        CommSys_SendData(arg0, arg1, arg2);
        return;
    }
    ov73_021D91D4(arg3->unk_04, arg0, arg1, arg2);
}
