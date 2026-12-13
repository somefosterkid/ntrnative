/* ov56_02215C30: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "comm_manager.h"
#include "menu.h"
#include "render_window.h"
#include "sound.h"

#include "../notwin/ov56_02215C30.h"

s32 ov56_02215C30(UnkStruct_ov56_02215C30 *arg0, s32 arg1) {
    u32 temp_r0;
    UnkStruct_ov56_02215C30_1 *temp_r0_2;

    if (sub_0201BD70((u8) arg0->unk_178) != 0) {
        return arg1;
    }
    if ((CommManager_IsWifiPlazaError() != 0) || (sub_02033128() != 0) || (CommManager_GetMatchmakingState() >= 3)) {
        Menu_DestroyForExit(arg0->unk_17C, 0x36U);
        ov56_02215EA4(arg0, 0x40, 0);
        arg0->unk_3B0 = 0x1C;
    } else if (sub_02033250() != 0) {
        Menu_DestroyForExit(arg0->unk_17C, 0x36U);
        Sound_AdjustVolumeForVoiceChat(arg0);
    } else {
        temp_r0 = Menu_ProcessInputAndHandleExit(arg0->unk_17C, 0x36U);
        if (temp_r0 == -1U) {
            return arg1;
        }
        if (temp_r0 == 0) {
            ov56_02215EA4(arg0, 0x48, 0);
            arg0->unk_180 = Window_AddWaitDial(&arg0->unk_33C, 0x1E2U);
            arg0->unk_3EC = 1;
            arg0->unk_3B0 = 0x30;
            arg0->unk_3C4 = 0x1E;
        } else {
            ov56_02216120(arg0);
            CommManager_EndBattleWifiMatch();
            arg0->unk_3C4 = 0x14;
            arg0->unk_3B0 = 0x40;
        }
        temp_r0_2 = CommManager_GetUnk00();
        arg0->unk_04 = temp_r0_2;
        temp_r0_2->unk_21 = (u8) temp_r0_2->unk_22;
    }
    return arg1;
}
