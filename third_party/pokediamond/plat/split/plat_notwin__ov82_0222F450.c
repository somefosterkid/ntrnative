/* WifiBattleTower_State_WaitText: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov82_0222F390.h"

s32 sub_0201BD70(u8);

s32 WifiBattleTower_State_WaitText(UnkStruct_ov82_0222F450 *arg0) {
    if (sub_0201BD70((u8) arg0->unk_B9C) == 0) {
        arg0->unk_1C = (s32) arg0->unk_20;
    }
    return 3;
}
