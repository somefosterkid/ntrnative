/* sub_0202DDE8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "base/dwc_account.h"
#include "battle_regulation.h"
#include "communication_system.h"
#include "nitro/mi/memory.h"
#include "savedata.h"
#include "trainer_info.h"

#include "../notwin/sub_0202DD08.h"

int PlayerProfile_sizeof(void);

extern CommunicationInformation *UNK_021C59E4;

BOOL sub_0202DDE8(void)
{
    int netId;

    if (!UNK_021C59E4->dataRecvFlag) {
        return 0;
    }
    if (!CommSys_IsCmdQueuedServer(5)) {
        for (netId = 0; netId < 8; netId++) {
            if (UNK_021C59E4->infoState[netId] != 0) {
                UNK_021C59E4->playerInfo[netId].netId = netId;
                MI_CpuCopy8(UNK_021C59E4->trainerInfo[netId], UNK_021C59E4->playerInfo[netId].trainerInfoBuffer, PlayerProfile_sizeof());
                CommSys_WriteToQueueServer(4, &UNK_021C59E4->playerInfo[netId], sizeof(CommPlayerInfo));
            }
        }
        CommSys_WriteToQueueServer(5, NULL, 0);
        UNK_021C59E4->dataRecvFlag = 0;
        return 1;
    }
    return 0;
}
