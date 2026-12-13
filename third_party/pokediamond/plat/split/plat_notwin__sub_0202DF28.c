/* sub_0202DF28: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "base/dwc_account.h"
#include "battle_regulation.h"
#include "savedata.h"
#include "trainer_info.h"

#include "../notwin/sub_0202DD08.h"

extern CommunicationInformation *UNK_021C59E4;

int sub_0202DF28(void)
{
    int netId;
    int cnt = 0;

    for (netId = 0; netId < 8; netId++) {
        switch (UNK_021C59E4->infoState[netId]) {
        case 2:
        case 3:
            cnt++;
            break;
        }
    }
    return cnt;
}
