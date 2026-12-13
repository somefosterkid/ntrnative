/* ov06_02243E74: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle_tower_save.h"
#include "savedata.h"
#include "struct_defs/wifi_battle_tower_data.h"

#include "../notwin/ov06_02243E74.h"

extern u8 ov06_02250C50[];

u8 ov06_02243E74(UnkStruct_ov06_02243E74 *arg0, SaveData *arg1, s32 arg2) {
    WifiBattleTowerRecord *temp_r0;
    WifiBattleTowerRecord *temp_r4;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r5;

    temp_r0 = SaveData_GetWifiBattleTowerRecord(arg1);
    temp_r4 = temp_r0;
    switch (arg2) {                                 /* irregular */
    case 0:
        return WifiBattleTowerRecord_UpdateRank(temp_r0, 0);
    case 1:
        WifiBattleTowerRecord_UpdateBitFlag(temp_r0, 4U, 2);
        temp_r0_2 = WifiBattleTowerRecord_UpdateRank(temp_r4, 0);
        if (temp_r0_2 == 0xA) {
            return 0U;
        }
        WifiBattleTowerRecord_UpdateRank(temp_r4, 3);
        if ((s32) (temp_r0_2 + 1) >= 5) {
            arg0->unk_10 = (u8) (0x10 | arg0->unk_10);
        }
        return 1U;
    case 2:
        temp_r5 = WifiBattleTowerRecord_UpdateLossStreak(temp_r0, 3);
        temp_r0_3 = WifiBattleTowerRecord_UpdateRank(temp_r4, 0);
        if (temp_r0_3 == 1) {
            return 0U;
        }
        if ((u32) temp_r5 >= (u32) ov06_02250C50[temp_r0_3 - 1]) {
            WifiBattleTowerRecord_UpdateRank(temp_r4, 4);
            WifiBattleTowerRecord_UpdateLossStreak(temp_r4, 2);
            WifiBattleTowerRecord_UpdateBitFlag(temp_r4, 4U, 2);
            return 1U;
        }
        return 0U;
    default:
        return 0U;
    }
}
