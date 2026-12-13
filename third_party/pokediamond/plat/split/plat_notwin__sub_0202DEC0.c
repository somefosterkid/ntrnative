/* sub_0202DEC0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "base/dwc_account.h"
#include "battle_regulation.h"
#include "savedata.h"
#include "trainer_info.h"

#include "../notwin/sub_0202DD08.h"

extern CommunicationInformation *UNK_021C59E4;

BOOL sub_0202DEC0(int netId)
{
    return UNK_021C59E4->infoState[netId] == 2 || UNK_021C59E4->infoState[netId] == 1;
}
