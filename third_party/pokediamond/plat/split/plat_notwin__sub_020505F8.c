/* CommManUnderground_BaseTransitionEndTaskAlone: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_player_manager.h"
#include "underground/secret_bases.h"

s32 sub_02050094(s32 *, s32);
extern s32 CommManUnderground_CheckForConnectionsTask;

void CommManUnderground_BaseTransitionEndTaskAlone(void) {
    SecretBases_RequestClearTransitioningStatus();
    CommPlayerMan_Restart();
    sub_02050094(&CommManUnderground_CheckForConnectionsTask, 0);
}
