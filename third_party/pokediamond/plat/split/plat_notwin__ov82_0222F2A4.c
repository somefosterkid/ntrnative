/* WifiBattleTower_State_ExitMatchListYesNo: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "menu.h"

#include "../notwin/ov82_0222F210.h"

s32 WifiBattleTower_State_ExitMatchListYesNo(UnkStruct_ov82_0222F2A4 *arg0) {
    u32 temp_r0;

    temp_r0 = Menu_ProcessInputAndHandleExit(arg0->unk_EB0, 0x44U);
    if (temp_r0 != -1U) {
        if (temp_r0 == -2U) {
            arg0->unk_1C = 0x1B;
        } else {
            arg0->unk_1C = 0x27;
            arg0->unk_00->unk_20 = 1;
        }
    }
    return 3;
}
