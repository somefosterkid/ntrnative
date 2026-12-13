/* ov06_0224345C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle_frontier_save.h"
#include "battle_tower_save.h"
#include "savedata.h"
#include "struct_defs/battle_frontier.h"
#include "struct_defs/wifi_battle_tower_data.h"
#include "unk_0206B9D8.h"
#include "dpcall/SaveStruct23_GetSubstruct1.h"

u8 ov06_0224345C(SaveData *arg0) {
    BattleFrontierSave *temp_r4_2;
    WifiBattleTowerRecord *temp_r6;
    u8 temp_r4;

    temp_r4_2 = SaveStruct23_GetSubstruct1(arg0);
    temp_r6 = SaveData_GetWifiBattleTowerRecord(arg0);
    temp_r4 = (u8) BattleTowerSave_GetField((BattleTowerSave *) temp_r4_2, 0, NULL);
    if (temp_r4 == 5) {
        return temp_r4;
    }
    WifiBattleTowerRecord_UpdateBitFlag(temp_r6, (u16) (temp_r4 + 8), 2);
    WifiBattleTowerRecord_UpdateRoomNum(temp_r6, (u16) temp_r4, 2);
    if (temp_r4 != 4) {
        sub_0206C02C(arg0);
    }
    return temp_r4;
}
