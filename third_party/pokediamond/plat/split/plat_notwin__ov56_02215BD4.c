/* ov56_02215BD4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "comm_manager.h"
#include "menu.h"
#include "unk_020363E8.h"

#include "../notwin/ov56_02214470.h"

s32 sub_0201BD70(u8);
extern WindowTemplate ov56_02216308;

s32 ov56_02215BD4(UnkStruct_ov56_02215BD4 *arg0, s32 arg1) {
    CommManager_SetErrorHandling(0, 0);
    if (CommTiming_IsSyncState(0x10U) == 0) {
        return arg1;
    }
    if (sub_0201BD70((u8) arg0->unk_178) == 0) {
        arg0->unk_17C = Menu_MakeYesNoChoice(arg0->unk_C0, &ov56_02216308, 0x1D9U, 0xBU, 0x36U);
        arg0->unk_3B0 = 0x3D;
    }
    return arg1;
}
