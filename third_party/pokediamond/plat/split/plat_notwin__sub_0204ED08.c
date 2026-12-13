/* sub_0204ED08: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "comm_player_manager.h"
#include "communication_system.h"
#include "map_object_move.h"
#include "nitro/fs/file.h"
#include "struct_defs/comm_player_location.h"

s32 sub_02059BF4(s32);
s32 sub_02059C00(s32);

extern CommPlayerManager *sCommPlayerManager;

BOOL sub_0204ED08(void)
{
    int connectedPlayers = CommType_MaxPlayers(CommManager_GetCommType());
    int netId = 0, dir;

    for (netId = 0; netId < connectedPlayers; netId++) {
        if (sCommPlayerManager->playerLocationServer[netId].dir == -1) {
            return 0;
        }
    }

    for (netId = 0; netId < connectedPlayers; netId++) {
        CommPlayerLocation *playerLocation = &sCommPlayerManager->playerLocationServer[netId];

        dir = CommPlayer_GetOppositeDir(playerLocation->dir);
        playerLocation->x += sub_02059BF4(dir);
        playerLocation->z += sub_02059C00(dir);
        playerLocation->moveSpeed = 2;
        sCommPlayerManager->movementChanged[netId] = 1;
        CommPlayerMan_SetMovementEnabled(netId, 1);
    }

    return 1;
}
