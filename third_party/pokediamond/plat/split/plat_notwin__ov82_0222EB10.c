/* WifiBattleTower_State_AlreadyChallengedPrompt: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov82_0222EB10.h"

s32 ov82_0222DF6C(void *, s32, s32);
s32 ov82_0222F4D8(void *, s32, s32, s32, s32);

s32 WifiBattleTower_State_AlreadyChallengedPrompt(UnkStruct_ov82_0222EB10 *arg0) {
    ov82_0222F4D8(arg0, arg0->unk_B7C, 2, 1, 0xF0F);
    ov82_0222DF6C(arg0, 0x2D, 0xB);
    return 3;
}
