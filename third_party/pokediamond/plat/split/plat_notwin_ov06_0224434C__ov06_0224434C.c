#include "pch/global_pch.h"
#define SaveData_GetWifiBattleTowerDownloadData SaveStruct23_GetSubstruct4
#define WifiBattleTowerDownloadData_BuildOpponent sub_0202A798
#define WifiBattleTowerDownloadData_HasOpponentData SaveStruct23_Substruct4_GetField_0xFE
/* ov06_0224434C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle_tower_save.h"
#include "nitro/mi/memory.h"
#include "overlay104/frontier_opponents.h"
#include "savedata.h"
#include "struct_defs/wifi_battle_tower_data.h"

s32 BattleTower_CreateDummyWiFiTrainer(FrontierOpponent *, u8);

void ov06_0224434C(SaveData *saveData, FrontierOpponent *oppponent, u8 opponentID) {
    WifiBattleTowerDownloadData *temp_r0;

    MI_CpuFill8(oppponent, 0U, 0x110U);
    temp_r0 = SaveData_GetWifiBattleTowerDownloadData(saveData);
    if (WifiBattleTowerDownloadData_HasOpponentData(temp_r0) == 0) {
        BattleTower_CreateDummyWiFiTrainer(oppponent, opponentID);
        return;
    }
    WifiBattleTowerDownloadData_BuildOpponent(temp_r0, oppponent, opponentID);
}
