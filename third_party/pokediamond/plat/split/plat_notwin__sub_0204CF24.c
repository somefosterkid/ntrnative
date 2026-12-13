/* sub_0204CF24: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_player_manager.h"
#include "communication_system.h"

extern CommPlayerManager *sCommPlayerManager;

void sub_0204CF24(void)
{
    if (sCommPlayerManager == NULL) {
        return;
    }

    for (int netID = 0; netID < MAX_CONNECTED_PLAYERS; netID++) {
        CommPlayer_Destroy(netID, FALSE, FALSE);
        CommPlayerMan_RemovePlayerFromHole(netID);
    }

    sCommPlayerManager->isDisabled = TRUE;
}
