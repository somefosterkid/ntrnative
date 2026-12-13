/* WifiBattleTower_State_DisconnectingPrompt: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov82_0222F324.h"

s32 ov82_0222DF6C(void *, s32, s32);
s32 WifiBattleTower_DisplayMessage(void *, s32, s32, s32, s32);

s32 WifiBattleTower_State_DisconnectingPrompt(UnkStruct_ov82_0222F324 *arg0) {
    WifiBattleTower_DisplayMessage(arg0, arg0->unk_B84, 0x1A, 1, 0xF0F);
    ov82_0222DF6C(arg0, 0x2F, 0x2C);
    arg0->unk_EC4 = 0;
    return 3;
}
