/* ov06_02249F84: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "inlines.h"
#include "overworld_anim_manager.h"

#include "../notwin/ov06_02249E9C.h"

s32 ov06_02249F84(OverworldAnimManager *param0, UnkStruct_ov06_02249F84 *param1) {
    UnkStruct_ov06_02249F84_1 *temp_r0;

    param1->unk_10 = OverworldAnimManager_GetUserInt(param0);
    temp_r0 = OverworldAnimManager_GetUserData(param0);
    param1->unk_14 = (s32) temp_r0->unk_04;
    param1->unk_18 = (s32) temp_r0->unk_08;
    param1->unk_0C = 0x1F;
    param1->unk_10 = (s32) temp_r0->unk_00;
    return 1;
}
