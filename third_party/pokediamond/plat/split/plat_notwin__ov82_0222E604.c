/* WifiBattleTower_State_ConnectedYesNoMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "menu.h"

#include "../notwin/ov82_0222E264.h"

s32 ov04_021DDD7C(void);
u32 sub_020021AC(Menu *menu, u32 heapID);

s32 WifiBattleTower_State_ConnectedYesNoMenu(UnkStruct_ov82_0222E604 *arg0) {
    s32 var_r0;
    u32 temp_r0;

    temp_r0 = sub_020021AC(arg0->unk_EB0, 0x44U);
    if (temp_r0 != -1U) {
        if (temp_r0 == -2U) {
            if (ov04_021DDD7C() == 0) {
                arg0->unk_1C = 0;
            } else {
                arg0->unk_1C = 0x27;
            }
        } else {
            if (ov04_021DDD7C() == 0) {
                WifiBattleTower_SetExitMode(arg0, 0, 0);
                var_r0 = 0x2C;
            } else {
                var_r0 = 0x27;
            }
            arg0->unk_1C = var_r0;
            arg0->unk_00->unk_20 = 1;
        }
    }
    return 3;
}
