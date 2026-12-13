/* ov56_0221432C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "system.h"

#include "../notwin/ov56_02213C08.h"

s32 ov56_02216120(void *);
s32 ov56_0221617C(void *, s32);
s32 sub_0201BD70(u8);

s32 ov56_0221432C(UnkStruct_ov56_0221432C *arg0, s32 arg1) {
    if (arg0->unk_04->unk_1B != 0x10) {
        ov56_0221617C(arg0, 0x10);
    }
    if (sub_0201BD70((u8) arg0->unk_178) != 0) {
        arg0->unk_3C4 = 0x1E;
        return arg1;
    }
    arg0->unk_3C4 = (s32) (arg0->unk_3C4 - 1);
    if ((3 & gSystem.pressedKeys) || (arg0->unk_3C4 == 0)) {
        ov56_02216120(arg0);
        CommManager_EndWifiMatch();
        if (arg0->unk_B0 == 0) {
            arg0->unk_3C4 = 0x14;
            arg0->unk_3B0 = 0x40;
        } else {
            arg0->unk_3D8 = -1;
            arg0->unk_3B0 = 0x13;
        }
    }
    return arg1;
}
