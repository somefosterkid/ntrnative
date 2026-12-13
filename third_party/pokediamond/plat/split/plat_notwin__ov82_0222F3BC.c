/* WifiBattleTower_State_ShowError: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov82_0222F390.h"

s32 ov82_0222DF6C(void *, s32, s32);
s32 WifiBattleTower_DisplayMessage(void *, s32, s32, s32, s32);
s32 ov82_0222F724(void *);

s32 WifiBattleTower_State_ShowError(UnkStruct_ov82_0222F3BC *arg0) {
    s32 var_r4;
    u32 temp_r0;

    var_r4 = 0;
    temp_r0 = arg0->unk_EC0 + 7;
    switch (temp_r0) {
    case 1:
    case 5:
        var_r4 = 0xD;
        break;
    case 8:
        var_r4 = 0xB;
        break;
    case 6:
    case 9:
        var_r4 = 0xC;
        break;
    case 0:
    case 3:
        var_r4 = 0xE;
        break;
    case 4:
        var_r4 = 0xF;
        break;
    }
    ov82_0222F724(arg0);
    WifiBattleTower_DisplayMessage(arg0, arg0->unk_B7C, var_r4, 1, 0xF0F);
    ov82_0222DF6C(arg0, 0x2D, 0x34);
    return 3;
}
