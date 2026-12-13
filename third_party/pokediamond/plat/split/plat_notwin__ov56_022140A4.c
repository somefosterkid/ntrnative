/* ov56_022140A4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nintendo_wfc/main.h"

#include "../notwin/ov56_02213C08.h"

s32 ov56_02215EA4(void *, s32, s32);
s32 ov56_022160E4(void *, s32);
s32 ov56_0221617C(void *, s32);

s32 ov56_022140A4(UnkStruct_ov56_022140A4 *arg0, s32 arg1) {
    if (CommManager_GetMatchmakingState() == 1) {
        ov56_022160E4(arg0, NintendoWFC_GetHostFriendIdx());
        ov56_02215EA4(arg0, 0xA, 0);
        ov56_0221617C(arg0, 1);
        arg0->unk_3B0 = 0x17;
    }
    return arg1;
}
