/* sub_0202DB14: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "dwc.h"
#include "battle_regulation.h"
#include "heap.h"
#include "save_player.h"
#include "savedata.h"
#include "trainer_info.h"

#include "../notwin/unk_0202DB14.h"

extern CommunicationInformation *UNK_021C59E4;
void CommInfo_InitPlayer(int netId);

void sub_0202DB14(SaveData *saveData, const BattleRegulation *regulation)
{
    int netId;
    TrainerInfo *trainerInfo = SaveData_GetTrainerInfo(saveData);

    if (UNK_021C59E4) {
        return;
    }

    UNK_021C59E4 = Heap_Alloc(15, sizeof(CommunicationInformation));
    MI_CpuClear8(UNK_021C59E4, sizeof(CommunicationInformation));

    for (netId = 0; netId < 8; netId++) {
        UNK_021C59E4->trainerInfo[netId] = (TrainerInfo *)&UNK_021C59E4->playerInfo[netId].trainerInfoBuffer[0];
        CommInfo_InitPlayer(netId);
    }

    UNK_021C59E4->dataFinishedReading = FALSE;
    UNK_021C59E4->dataRecvFlag = FALSE;
    UNK_021C59E4->curNetId = 0;
    UNK_021C59E4->saveData = saveData;
    UNK_021C59E4->regulation = regulation;

    TrainerInfo_Copy(trainerInfo, UNK_021C59E4->trainerInfo[0]);
}
