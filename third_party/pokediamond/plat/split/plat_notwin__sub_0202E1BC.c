/* sub_0202E1BC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "base/dwc_account.h"
#include "battle_regulation.h"
#include "communication_information.h"
#include "communication_system.h"
#include "error_handling.h"
#include "savedata.h"
#include "struct_defs/wi_fi_list.h"
#include "trainer_info.h"
#include "unk_0203909C.h"
#include "wifi_list.h"

#include "../notwin/sub_0202DD08.h"

extern CommunicationInformation *UNK_021C59E4;

void sub_0202E1BC(SaveData *saveData)
{
    WiFiList *v0 = SaveData_GetWiFiList(saveData);
    int netId, v2, v3;

    for (netId = 0; netId < CommSys_ConnectedCount(); netId++) {
        DWCFriendData *friendData = CommInfo_DWCFriendData(netId);

        if (friendData == NULL) {
            continue;
        }
        v2 = sub_0203909C(saveData, friendData, &v3);
        switch (v2) {
        case 0:
        case 1:
            if (v3 < 0) {
                ErrorHandling_AssertFail();
            }
            sub_0202B174(v0, v3, UNK_021C59E4->playerRecord[netId].win, UNK_021C59E4->playerRecord[netId].lose, UNK_021C59E4->playerRecord[netId].trades);
            break;
        }
    }
    for (netId = 0; netId < 8; netId++) {
        UNK_021C59E4->playerRecord[netId].win = 0;
        UNK_021C59E4->playerRecord[netId].lose = 0;
        UNK_021C59E4->playerRecord[netId].trades = 0;
    }
}
