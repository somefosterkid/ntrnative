/* sub_0202E08C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "base/dwc_account.h"
#include "battle_regulation.h"
#include "communication_system.h"
#include "savedata.h"
#include "trainer_info.h"

#include "../notwin/sub_0202DD08.h"

extern CommunicationInformation *UNK_021C59E4;

BOOL sub_0202E08C(void)
{
    int netId, i;

    for (netId = 0; netId < 8 - 1; netId++) {
        if (CommSys_IsPlayerConnected(netId) && (UNK_021C59E4->infoState[netId] != 0)) {
            if (CommSys_IsPlayerConnected(netId + 1) && (UNK_021C59E4->infoState[netId + 1] != 0)) {
                for (i = 0; i < 32; i++) {
                    if (UNK_021C59E4->playerInfo[netId].regulationBuffer[i] != UNK_021C59E4->playerInfo[netId + 1].regulationBuffer[i]) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
