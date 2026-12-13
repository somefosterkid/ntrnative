/* ov56_022151B4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "sound.h"

#include "../notwin/ov56_02215020.h"

BOOL ov56_022151B4(UnkStruct_ov56_022151B4 *arg0) {
    if (CommManager_GetMatchmakingState() >= 3) {
        ov56_022160E4(arg0, arg0->unk_3D8);
        ov56_02215EA4(arg0, 0xE, 0);
        arg0->unk_3B0 = 0x1B;
    } else if (sub_02033250()) {
        Sound_AdjustVolumeForVoiceChat(arg0);
    } else {
        return 0;
    }
    arg0->unk_3EC = 0;
    return 1;
}
