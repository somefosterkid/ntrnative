/* ov56_022140DC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "system.h"

#include "../notwin/ov56_02213C08.h"

s32 ov56_02214120(void *, s32);
s32 ov56_02216120(void *);
s32 sub_0201BD70(u8);

s32 ov56_022140DC(UnkStruct_ov56_022140DC *arg0, s32 arg1) {
    if (sub_0201BD70((u8) arg0->unk_178) == 0) {
        if (3 & gSystem.pressedKeys) {
            ov56_02216120(arg0);
            arg0->unk_3B0 = 0x18;
        } else {
            ov56_02214120(arg0, arg1);
        }
    }
    return arg1;
}
