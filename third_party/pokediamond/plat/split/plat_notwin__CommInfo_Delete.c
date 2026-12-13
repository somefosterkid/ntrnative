/* CommInfo_Delete: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "dwc.h"
#include "battle_regulation.h"
#include "heap.h"
#include "savedata.h"
#include "trainer_info.h"

#include "../notwin/unk_0202DB14.h"

extern CommunicationInformation *UNK_021C59E4;
void CommInfo_InitPlayer(int netId);

void CommInfo_Delete(void)
{
    int netId;

    if (UNK_021C59E4) {
        for (netId = 0; netId < 8; netId++) {
            UNK_021C59E4->trainerInfo[netId] = NULL;
        }

        if (UNK_021C59E4) {
            Heap_Free(UNK_021C59E4);
        }

        UNK_021C59E4 = NULL;
    }
}
