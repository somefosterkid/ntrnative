/* WifiBattleTower_State_MatchListSelectPrompt: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov82_0222EB10.h"

s32 ov82_0222DF6C(void *, s32, s32);
s32 WifiBattleTower_DisplayMessage(void *, s32, s32, s32, s32);

s32 WifiBattleTower_State_MatchListSelectPrompt(UnkStruct_ov82_0222EF24 *arg0) {
    WifiBattleTower_DisplayMessage(arg0, arg0->unk_B7C, 6, 1, 0xF0F);
    ov82_0222DF6C(arg0, 0x2D, 0x1F);
    return 3;
}
