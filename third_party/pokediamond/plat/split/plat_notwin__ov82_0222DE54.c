/* WifiBattleTower_BuildAffineSpriteTemplate: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov82_0222DD54.h"

void WifiBattleTower_BuildAffineSpriteTemplate(UnkStruct_ov82_0222DE54 *arg0, UnkStruct_ov82_0222DE54_1 *arg1, s32 arg2, s32 arg3) {
    arg0->unk_00 = (s32) arg1->unk_BA0;
    arg0->unk_04 = arg2;
    arg0->unk_10 = 0;
    arg0->unk_14 = 0x1000;
    arg0->unk_18 = 0x1000;
    arg0->unk_1C = 0x1000;
    arg0->unk_20 = 0;
    arg0->unk_24 = 1;
    arg0->unk_28 = arg3;
    arg0->unk_2C = 0x44;
}
