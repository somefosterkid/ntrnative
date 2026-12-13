/* WifiBattleTower_State_MatchListCompletePrompt: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov82_0222F0C8.h"

s32 ov82_0222DF6C(void *, s32, s32);
s32 WifiBattleTower_DisplayMessage(void *, s32, s32, s32, s32);
s32 ov82_0222F724(void *);

s32 WifiBattleTower_State_MatchListCompletePrompt(UnkStruct_ov82_0222F194 *arg0) {
    WifiBattleTower_DisplayMessage(arg0, arg0->unk_B7C, 3, 1, 0xF0F);
    ov82_0222DF6C(arg0, 0x2D, 0x2B);
    ov82_0222F724(arg0);
    arg0->unk_00->unk_20 = 0;
    return 3;
}
