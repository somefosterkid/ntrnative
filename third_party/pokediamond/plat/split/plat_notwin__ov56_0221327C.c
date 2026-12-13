/* ov56_0221327C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "sound.h"
#include "text.h"

#include "../notwin/ov56_0221257C.h"

s32 ov56_02212E0C(void *, s32);
s32 ov56_02212EFC(void *);
s32 sub_0201BD70(u8);
s32 sub_02033250(void);

s32 ov56_0221327C(UnkStruct_ov56_0221327C *arg0, s32 arg1) {
    s32 temp_r0;

    if (CommManager_IsWifiPlazaError() != 0) {
        temp_r0 = arg0->unk_178;
        if ((temp_r0 != 8) && (sub_0201BD70((u8) temp_r0) != 0)) {
            Text_RemovePrinter((u8) arg0->unk_178);
            arg0->unk_178 = 8;
        }
        if (arg0->unk_3D0 != 0) {
            arg0->unk_3B0 = 0x10;
        } else {
            ov56_02212E0C(arg0, 0x10);
            ov56_02212EFC(arg0);
            arg0->unk_3B0 = 0x12;
        }
    } else if ((sub_02033250() != 0) || (CommManager_GetMatchmakingState() == 3)) {
        Sound_AdjustVolumeForVoiceChat((s32) arg0);
    }
    return arg1;
}
