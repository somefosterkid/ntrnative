/* sub_0202DD80: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "base/dwc_account.h"
#include "battle_regulation.h"
#include "communication_system.h"
#include "nitro/mi/memory.h"
#include "savedata.h"
#include "trainer_info.h"
#include "unk_02033200.h"

#include "../notwin/sub_0202DD08.h"

extern CommunicationInformation *UNK_021C59E4;

void sub_0202DD80(int netId, int param1, void *src, void *param3)
{
    if (!UNK_021C59E4) {
        return;
    }
    MI_CpuCopy8(src, &UNK_021C59E4->playerInfo[netId], sizeof(CommPlayerInfo));
    sub_02033FDC(&UNK_021C59E4->playerInfo[netId].macAddress[0], netId);
    UNK_021C59E4->infoState[netId] = 1;
    if (netId == CommSys_CurNetId()) {
        UNK_021C59E4->infoState[netId] = 3;
    } else {
        UNK_021C59E4->dataRecvFlag = 1;
    }
}
