/* sub_0202DE78: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "base/dwc_account.h"
#include "battle_regulation.h"
#include "savedata.h"
#include "trainer_info.h"

#include "../notwin/sub_0202DD08.h"

extern CommunicationInformation *UNK_021C59E4;

void sub_0202DE78(int netId)
{
    TrainerInfo_Init(UNK_021C59E4->trainerInfo[netId]);
    UNK_021C59E4->infoState[netId] = 0;
}
