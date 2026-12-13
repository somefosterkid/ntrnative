/* CommManUnderground_CloseSecretBaseTask: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_player_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "underground/manager.h"
#include "underground/secret_bases.h"
#include "underground/traps.h"

#include "../notwin/sub_020504D8.h"

s32 sub_02050094(s32 *, s32);
extern UnkStruct_sub_020504D8 *sFieldCommMan;
extern s32 CommManUnderground_ClosedBaseTask;

void CommManUnderground_CloseSecretBaseTask(void) {
    if (CommSys_CurNetId() == 0) {
        UndergroundMan_ResetResources(sFieldCommMan->unk_18);
        CommInfo_SendPlayerInfo();
        CommPlayer_SendPos(0);
        Traps_SendPlacedTraps();
        SecretBases_SendBaseInfo();
        sub_02050094(&CommManUnderground_ClosedBaseTask, 0);
    }
}
