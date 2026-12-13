/* BtlCmd_WaitButtonABTime: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "system.h"
#include "touch_screen.h"

#include "../notwin/ov11_02233598.h"

s32 BattleSystem_GetBattleType(s32);
s32 ov11_0223A404(void *);
s32 ov11_0223A424(void *, s32);

s32 BtlCmd_WaitButtonABTime(s32 arg0, UnkStruct_ov11_02233598 *arg1) {
    s32 temp_r4;
    s32 var_r0;

    ov11_0223A424(arg1, 1);
    temp_r4 = ov11_0223A404(arg1);
    if (!(BattleSystem_GetBattleType(arg0) & 4) && ((0xC03 & gSystem.pressedKeys) || (TouchScreen_Tapped() != 0))) {
        arg1->unk_F0 = temp_r4;
    }
    if (temp_r4 != arg1->unk_F0) {
        ov11_0223A424(arg1, -2);
        var_r0 = arg1->unk_F0 + 1;
    } else {
        var_r0 = 0;
    }
    arg1->unk_F0 = var_r0;
    return 0;
}
