/* ov56_0221428C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "communication_system.h"
#include "menu.h"

#include "../notwin/ov56_0221428C.h"

s32 ov56_02216120(void *);
s32 ov56_0221617C(void *, s32);
s32 sub_02033128(void);

s32 ov56_0221428C(UnkStruct_ov56_0221428C *arg0, s32 arg1) {
    u32 temp_r0;

    temp_r0 = Menu_ProcessInputAndHandleExit(arg0->unk_17C, 0x36U);
    if (temp_r0 == -1U) {
        if ((CommManager_GetMatchmakingState() >= 4) || (sub_02033128() != 0) || (CommSys_IsPlayerConnected(0U) == 0)) {
            ov56_0221617C(arg0, 0x10);
            Menu_DestroyForExit(arg0->unk_17C, 0x36U);
            arg0->unk_3D8 = -1;
            arg0->unk_3C4 = 0x14;
            arg0->unk_3B0 = 0x40;
        }
        return arg1;
    }
    if (temp_r0 == 0) {
        ov56_0221617C(arg0, 0x10);
        CommManager_EndBattleWifiMatch();
        arg0->unk_3D8 = -1;
        arg0->unk_3C4 = 0x14;
        arg0->unk_3B0 = 0x40;
    } else {
        arg0->unk_3B0 = 0x18;
    }
    ov56_02216120(arg0);
    return arg1;
}
