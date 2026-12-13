/* WifiBattleTower_State_InitialYesNoMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "menu.h"

#include "../notwin/ov82_0222E264.h"

s32 ov82_0222DF6C(void *, s32, s32);
s32 WifiBattleTower_DisplayMessage(void *, s32, s32, s32, s32);
s32 ov82_0222F700(void *);
u32 sub_020021AC(Menu *menu, u32 heapID);
void CommManager_EndGlobalWifi(void);

s32 WifiBattleTower_State_InitialYesNoMenu(UnkStruct_ov82_0222E574 *arg0) {
    u32 temp_r0;

    temp_r0 = sub_020021AC(arg0->unk_EB0, 0x44U);
    if (temp_r0 != -1U) {
        if (temp_r0 == -2U) {
            CommManager_EndGlobalWifi();
            WifiBattleTower_SetExitMode(arg0, 0, 0);
            arg0->unk_1C = 0x2C;
        } else {
            WifiBattleTower_DisplayMessage(arg0, arg0->unk_B80, 1, 1, 0xF0F);
            ov82_0222DF6C(arg0, 0x2D, 2);
            ov82_0222F700(arg0);
        }
    }
    return 3;
}
