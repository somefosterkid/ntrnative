/* ov56_02215350: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "communication_information.h"
#include "unk_020363E8.h"

#include "../notwin/ov56_02214470.h"

s32 ov56_022151B4(void);

s32 ov56_02215350(UnkStruct_ov56_02215350 *arg0, s32 arg1) {
    if ((ov56_022151B4() == 0) && (CommTiming_IsSyncState(0xFU) != 0)) {
        CommInfo_SendPlayerInfo();
        CommManager_SetErrorHandling(1, 1);
        CommTiming_StartSync(0x12U);
        arg0->unk_3B0 = 0x34;
    }
    return arg1;
}
