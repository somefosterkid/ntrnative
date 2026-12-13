/* ov56_022152E0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "communication_system.h"
#include "gs/nonport.h"
#include "inlines.h"
#include "nintendo_wfc/main.h"
#include "unk_020363E8.h"

#include "../notwin/ov56_022152E0.h"

u32 ov56_02211F10(u8 param0);

s32 ov56_022152E0(UnkStruct_ov56_022152E0 *arg0, s32 arg1) {
    u16 *recv = sub_0203664C(1 - CommSys_CurNetId());

    if (ov56_022151B4(arg0) == 0 && recv != NULL) {
        u16 id = ov56_02211F10(arg0->unk_04->unk_1B);
        if (*recv == id || *recv == arg0->unk_04->unk_1B) {
            CommTiming_StartSync(0xF);
            arg0->unk_3B0 = 0x33;
        } else {
            ov56_022160E4(arg0, NintendoWFC_GetHostFriendIdx());
            ov56_02215EA4(arg0, 0xC, 0);
            arg0->unk_3B0 = 0x1B;
        }
    }
    return arg1;
}
