/* ov56_02215200: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "communication_system.h"
#include "unk_020363E8.h"

#include "../notwin/ov56_02215020.h"

s32 ov56_022151B4(void *);
s32 ov56_02215EA4(void *, s32, s32);
s32 ov56_022160E4(void *, s32);
s32 sub_02033128(void);

s32 ov56_02215200(UnkStruct_ov56_02215200 *arg0, s32 arg1) {
    s32 temp_r1;

    if ((CommManager_GetMatchmakingState() >= 4) || (sub_02033128() != 0) || (CommSys_IsPlayerConnected(0U) == 0)) {
        if (arg0->unk_3EC != 0) {
            ov56_02215EA4(arg0, 0x40, 0);
        } else {
            ov56_022160E4(arg0, arg0->unk_3D8);
            ov56_02215EA4(arg0, 0xE, 0);
        }
        arg0->unk_3EC = 0;
        arg0->unk_3B0 = 0x1B;
    } else if (ov56_022151B4(arg0) == 0) {
        temp_r1 = arg0->unk_3C4;
        if (temp_r1 == 0) {
            if (CommTiming_IsSyncState(0xDU) != 0) {
                CommTool_ClearReceivedTempDataAllPlayers();
                CommTiming_StartSync(0xEU);
                arg0->unk_3EC = 0;
                arg0->unk_3B0 = 0x31;
            }
        } else {
            arg0->unk_3C4 = (s32) (temp_r1 - 1);
            if (arg0->unk_3C4 == 0) {
                CommTiming_StartSync(0xDU);
            }
        }
    }
    return arg1;
}
