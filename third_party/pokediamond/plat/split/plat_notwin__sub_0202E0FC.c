/* sub_0202E0FC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "base/dwc_account.h"
#include "battle_regulation.h"
#include "communication_system.h"
#include "inlines.h"
#include "savedata.h"
#include "trainer_info.h"

#include "../notwin/sub_0202DD08.h"

extern CommunicationInformation *UNK_021C59E4;

void sub_0202E0FC(int param0, int val)
{
    int netId;
    int v1, v2;

    if (UNK_021C59E4 == NULL) {
        return;
    }
    if (param0 != 2) {
        v1 = sub_020362F4(CommSys_CurNetId()) & 0x1;
    }
    for (netId = 0; netId < CommSys_ConnectedCount(); netId++) {
        if (CommSys_IsPlayerConnected(netId) && (UNK_021C59E4->infoState[netId] != 0)) {
            if (param0 == 0) {
                v2 = sub_020362F4(netId) & 0x1;
                if (v1 != v2) {
                    UNK_021C59E4->playerRecord[netId].win += val;
                }
            } else if (param0 == 1) {
                v2 = sub_020362F4(netId) & 0x1;
                if (v1 != v2) {
                    UNK_021C59E4->playerRecord[netId].lose += val;
                }
            } else {
                UNK_021C59E4->playerRecord[netId].trades += val;
            }
        }
    }
}
