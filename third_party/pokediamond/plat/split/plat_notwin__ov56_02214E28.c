/* ov56_02214E28: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "communication_information.h"
#include "savedata.h"
#include "sound.h"
#include "system.h"

#include "../notwin/ov56_022145D4.h"

s32 NintendoWFC_GetHostFriendIdx(void);
s32 ov56_02215EA4(void *, s32, s32);
s32 ov56_022160E4(void *, s32);
s32 ov56_02216274(void *);
s32 sub_02033128(void);
s32 sub_02033250(void);

s32 ov56_02214E28(UnkStruct_ov56_02214E28 *arg0, s32 arg1) {
    if (2 & gSystem.pressedKeys) {
        ov56_02215EA4(arg0, 0x43, 0);
        arg0->unk_3B0 = 0x2D;
    } else if (CommManager_GetMatchmakingState() == 3) {
        ov56_022160E4(arg0, NintendoWFC_GetHostFriendIdx());
        ov56_02215EA4(arg0, 0xE, 0);
        arg0->unk_3B0 = 0x1B;
    } else if (CommManager_GetMatchmakingState() == 5) {
        ov56_022160E4(arg0, NintendoWFC_GetHostFriendIdx());
        ov56_02215EA4(arg0, 0xB, 0);
        arg0->unk_3B0 = 0x1B;
    } else if ((CommManager_GetMatchmakingState() == 4) || (sub_02033128() != 0)) {
        ov56_022160E4(arg0, NintendoWFC_GetHostFriendIdx());
        ov56_02215EA4(arg0, 0xE, 0);
        arg0->unk_3B0 = 0x1B;
    } else if (sub_02033250() != 0) {
        Sound_AdjustVolumeForVoiceChat((s32) arg0);
    } else if (CommManager_GetMatchmakingState() == 1) {
        ov56_02216274(arg0);
        CommInfo_Init(arg0->unk_C4, NULL);
        arg0->unk_3C4 = 0x1E;
        arg0->unk_3B0 = 0x30;
    }
    return arg1;
}
