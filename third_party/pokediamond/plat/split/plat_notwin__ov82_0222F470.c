/* WifiBattleTower_State_WaitTextTimed: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov82_0222F390.h"

s32 sub_0201BD70(u8);

s32 WifiBattleTower_State_WaitTextTimed(UnkStruct_ov82_0222F470 *arg0) {
    if (sub_0201BD70((u8) arg0->unk_B9C) == 0) {
        if ((s32) arg0->unk_EC4 > 0x1E) {
            arg0->unk_1C = (s32) arg0->unk_20;
        }
        arg0->unk_EC4 = (s32) (arg0->unk_EC4 + 1);
    }
    return 3;
}
