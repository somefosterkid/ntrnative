/* ov56_022152A8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "communication_system.h"
#include "unk_020363E8.h"

#include "../notwin/ov56_02214470.h"

s32 ov56_022151B4(void);

s32 ov56_022152A8(UnkStruct_ov56_022152A8 *arg0, s32 arg1) {
    s16 sp0;

    if ((ov56_022151B4() == 0) && (CommTiming_IsSyncState(0xEU) != 0)) {
        sp0 = (s16) arg0->unk_04->unk_1B;
        sub_02036614((s32) CommSys_CurNetId(), &sp0);
        arg0->unk_3B0 = 0x32;
    }
    return arg1;
}
