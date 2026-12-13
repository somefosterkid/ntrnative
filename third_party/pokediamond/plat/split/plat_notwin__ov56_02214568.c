/* ov56_02214568: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "menu.h"
#include "nintendo_wfc/main.h"

#include "../notwin/ov56_02214470.h"

s32 ov56_02216120(void *);
s32 ov56_0221617C(void *, s32);

s32 ov56_02214568(UnkStruct_ov56_02214568 *arg0, s32 arg1) {
    u32 var_r4;

    var_r4 = Menu_ProcessInputAndHandleExit(arg0->unk_17C, 0x36U);
    if ((arg0->unk_3D8 == -1) && (NintendoWFC_GetVoiceChatEnabled() != -1)) {
        if (var_r4 == -1U) {
            Menu_DestroyForExit(arg0->unk_17C, 0x36U);
        }
        var_r4 = 1;
    }
    if (var_r4 == -1U) {
        return arg1;
    }
    if (var_r4 == 0) {
        ov56_0221617C(arg0, 0x10);
    }
    ov56_02216120(arg0);
    arg0->unk_3B0 = 0x13;
    return arg1;
}
