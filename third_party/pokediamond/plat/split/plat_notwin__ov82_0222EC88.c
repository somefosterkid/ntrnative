/* WifiBattleTower_State_UploadPrompt: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov82_0222EB10.h"

s32 ov82_0222DF6C(void *, s32, s32);
s32 WifiBattleTower_DisplayMessage(void *, s32, s32, s32, s32);
s32 ov82_0222F700(void *);

s32 WifiBattleTower_State_UploadPrompt(UnkStruct_ov82_0222EC88 *arg0) {
    WifiBattleTower_DisplayMessage(arg0, arg0->unk_B7C, 7, 1, 0xF0F);
    ov82_0222DF6C(arg0, 0x2D, 0x18);
    ov82_0222F700(arg0);
    return 3;
}
