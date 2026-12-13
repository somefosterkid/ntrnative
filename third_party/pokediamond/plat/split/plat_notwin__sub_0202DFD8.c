/* sub_0202DFD8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "base/dwc_account.h"
#include "battle_regulation.h"
#include "savedata.h"
#include "trainer_info.h"

#include "../notwin/sub_0202DFD8.h"

extern CommunicationInformation *UNK_021C59E4;

DWCFriendData *sub_0202DFD8(int netId)
{
    if (UNK_021C59E4->infoState[netId] != 0) {
        return &UNK_021C59E4->playerInfo[netId].friendData;
    }
    return NULL;
}
