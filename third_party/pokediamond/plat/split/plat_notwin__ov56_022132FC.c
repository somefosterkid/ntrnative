/* ov56_022132FC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "communication_system.h"
#include "sound.h"

#include "../notwin/ov56_0221257C.h"

s32 sub_02033128(void);
s32 sub_02033250(void);

s32 ov56_022132FC(UnkStruct_ov56_022132FC *arg0, s32 arg1) {
    s32 temp_r1;

    temp_r1 = arg0->unk_3C4;
    if (temp_r1 > 0) {
        arg0->unk_3C4 = (s32) (temp_r1 - 1);
        return arg1;
    }
    if (CommManager_IsLoginBattleWifi() != 0) {
        arg0->unk_3B0 = 0x12;
    } else if ((CommManager_GetMatchmakingState() >= 4) || (sub_02033128() != 0) || (CommSys_IsPlayerConnected(0U) == 0)) {
        CommManager_EndWifiMatch();
        arg0->unk_3B0 = 0x12;
    } else if ((sub_02033250() != 0) || (CommManager_GetMatchmakingState() == 3)) {
        Sound_AdjustVolumeForVoiceChat((s32) arg0);
    }
    return arg1;
}
