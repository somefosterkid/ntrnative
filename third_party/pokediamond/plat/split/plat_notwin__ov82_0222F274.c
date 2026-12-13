/* WifiBattleTower_State_ExitMatchListPrompt: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov82_0222F210.h"

s32 ov82_0222DF6C(void *, s32, s32);
s32 WifiBattleTower_DisplayMessage(void *, s32, s32, s32, s32);

s32 WifiBattleTower_State_ExitMatchListPrompt(UnkStruct_ov82_0222F274 *arg0) {
    WifiBattleTower_DisplayMessage(arg0, arg0->unk_B7C, 9, 1, 0xF0F);
    ov82_0222DF6C(arg0, 0x2E, 0x16);
    return 3;
}
