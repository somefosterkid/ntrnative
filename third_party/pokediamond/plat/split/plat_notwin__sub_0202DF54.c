/* sub_0202DF54: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "base/dwc_account.h"
#include "battle_regulation.h"
#include "communication_information.h"
#include "communication_system.h"
#include "savedata.h"
#include "trainer_info.h"

#include "../notwin/sub_0202DD08.h"

extern CommunicationInformation *UNK_021C59E4;

void sub_0202DF54(void)
{
    int netId;

    if (UNK_021C59E4) {
        if (CommSys_ConnectedCount() == 0) {
            return;
        }
        for (netId = 0; netId < 8; netId++) {
            if (!CommSys_IsPlayerConnected(netId) && !(netId == 0 && CommSys_IsAlone()) && UNK_021C59E4->infoState[netId] != 0) {
                CommInfo_InitPlayer(netId);
            }
        }
    }
}
