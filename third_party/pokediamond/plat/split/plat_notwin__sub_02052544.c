/* sub_02052544: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "struct_defs/struct_0203330C.h"
#include "struct_defs/union_room_game_info.h"
#include "union_room.h"
#include "unk_02033200.h"

#include "struct_defs/union_room_game_info.h"
static struct {
    int unk_00;
    UnionRoomGameInfo *gameInfo;
} sUnionRoomData;
enum UnionRoomInteraction sub_02052544(UnionRoomManager *manager, int localID, enum UnionRoomInteraction interaction);

enum UnionRoomInteraction sub_02052544(UnionRoomManager *manager, int localID, enum UnionRoomInteraction interaction)
{
    localID--;
    sub_02033FB0(localID);

    UnkStruct_0203330C *userInfo = (UnkStruct_0203330C *)manager->bssDesc[localID]->gameInfo.userGameInfo;
    UnionRoomGameInfo *gameInfo = (UnionRoomGameInfo *)userInfo->unk_30;

    sUnionRoomData.gameInfo = gameInfo;

    switch (gameInfo->activity) {
    case UR_STATUS_UNK_03:
        if (interaction != UR_INTERACTION_JOIN_SPIN_TRADE) {
            return UR_INTERACTION_BUSY;
        }
        manager->peerActivity = UR_ACTIVITY_SPIN_TRADE;
        manager->connectionID = localID;
        manager->pendingConnection = UR_PENDING_CONNECTION_DRAW;
        manager->unused_24 = 0;
        manager->connectState = UR_CONNECT_STATE_NONE;
        return UR_INTERACTION_TALK;
    case UR_STATUS_MIXING_RECORDS:
        if (interaction != UR_INTERACTION_JOIN_MIX_RECORDS) {
            return UR_INTERACTION_BUSY;
        }
        manager->peerActivity = UR_ACTIVITY_MIX_RECORDS;
        manager->connectionID = localID;
        manager->pendingConnection = UR_PENDING_CONNECTION_UNION;
        manager->unused_24 = 0;
        manager->connectState = UR_CONNECT_STATE_NONE;
        return UR_INTERACTION_TALK;
    case UR_STATUS_NONE:
        if (interaction != UR_INTERACTION_TALK) {
            return UR_INTERACTION_BUSY;
        }
        manager->connectionID = localID;
        manager->pendingConnection = UR_PENDING_CONNECTION_UNION;
        manager->unused_24 = 0;
        manager->connectState = UR_CONNECT_STATE_NONE;
        return UR_INTERACTION_TALK;
    case UR_STATUS_DRAWING:
        if (interaction != UR_INTERACTION_JOIN_DRAW) {
            return UR_INTERACTION_BUSY;
        }
        manager->connectionID = localID;
        manager->pendingConnection = UR_PENDING_CONNECTION_DRAW;
        manager->unused_24 = 0;
        manager->connectState = UR_CONNECT_STATE_NONE;
        return UR_INTERACTION_TALK;
    case UR_STATUS_BUSY:
    case UR_STATUS_SHOWING_TRAINER_CASE:
    case UR_STATUS_BATTLING:
    case UR_STATUS_TRADING:
    case UR_STATUS_UNK_08:
    case UR_STATUS_UNK_11:
        return UR_INTERACTION_BUSY;
    }

    ErrorHandling_AssertFail();
    return 0;
}
