/* sub_0202DBE0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "dwc.h"
#include "battle_regulation.h"
#include "communication_system.h"
#include "nitro/mi/memory.h"
#include "nitro/os/common/ownerInfo.h"
#include "record_mixed_rng.h"
#include "save_player.h"
#include "savedata.h"
#include "struct_defs/wi_fi_history.h"
#include "struct_defs/wi_fi_list.h"
#include "trainer_info.h"
#include "underground.h"
#include "wifi_history_save_data.h"
#include "wifi_list.h"

#include "../notwin/unk_0202DB14.h"

extern CommunicationInformation *UNK_021C59E4;
void CommInfo_InitPlayer(int netId);

void sub_0202DBE0(void)
{
    u16 netId = CommSys_CurNetId();
    const u16 *v2;
    RecordMixedRNG *v3 = SaveData_GetRecordMixedRNG(UNK_021C59E4->saveData);
    WiFiList *v4 = SaveData_GetWiFiList(UNK_021C59E4->saveData);
    WiFiHistory *wiFiHistory = SaveData_WiFiHistory(UNK_021C59E4->saveData);

    TrainerInfo *trainerInfo = SaveData_GetTrainerInfo(UNK_021C59E4->saveData);

    TrainerInfo_Copy(trainerInfo, UNK_021C59E4->trainerInfo[netId]);
    OS_GetMacAddress(&UNK_021C59E4->playerInfo[netId].macAddress[0]);

    v2 = RecordMixedRNG_GetEntryName(v3, 1, 0);

    MI_CpuCopy8(v2, UNK_021C59E4->playerInfo[netId].unk_4C, sizeof(UNK_021C59E4->playerInfo[netId].unk_4C));

    UNK_021C59E4->playerInfo[netId].country = WiFiHistory_GetCountry(wiFiHistory);
    UNK_021C59E4->playerInfo[netId].region = WiFiHistory_GetRegion(wiFiHistory);
    UNK_021C59E4->playerInfo[netId].hasGiftPenalty = Underground_CanExchangeGifts(UNK_021C59E4->saveData);
    UNK_021C59E4->playerInfo[netId].hasGiftPenalty = 1 - UNK_021C59E4->playerInfo[netId].hasGiftPenalty;

    DWC_CreateExchangeToken(WiFiList_GetUserData(v4), &UNK_021C59E4->playerInfo[netId].friendData);
    MI_CpuClear8(UNK_021C59E4->playerInfo[netId].regulationBuffer, 32);

    if (UNK_021C59E4->regulation) {
        BattleRegulation_Copy(UNK_021C59E4->regulation, (BattleRegulation *)UNK_021C59E4->playerInfo[netId].regulationBuffer);
    }

    CommSys_SendData(3, &UNK_021C59E4->playerInfo[netId], sizeof(CommPlayerInfo));
}
