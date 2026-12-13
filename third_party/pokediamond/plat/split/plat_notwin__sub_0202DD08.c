/* sub_0202DD08: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "base/dwc_account.h"
#include "battle_regulation.h"
#include "communication_system.h"
#include "nitro/mi/memory.h"
#include "savedata.h"
#include "struct_defs/species.h"
#include "trainer_info.h"

#include "../notwin/sub_0202DD08.h"

extern CommunicationInformation *UNK_021C59E4;

void sub_0202DD08(int netId, int param1, void *src, void *unused)
{
    CommPlayerInfo *playerInfo = (CommPlayerInfo *)src;

    if (!UNK_021C59E4) {
        return;
    }
    if (!CommSys_IsPlayerConnected(netId)) {
        return;
    }
    MI_CpuCopy8(src, &UNK_021C59E4->playerInfo[playerInfo->netId], sizeof(CommPlayerInfo));
    UNK_021C59E4->curNetId = playerInfo->netId;
    if (UNK_021C59E4->infoState[UNK_021C59E4->curNetId] < 2) {
        UNK_021C59E4->infoState[UNK_021C59E4->curNetId] = 1;
        if (UNK_021C59E4->curNetId == CommSys_CurNetId()) {
            UNK_021C59E4->infoState[UNK_021C59E4->curNetId] = 3;
        }
    }
}
