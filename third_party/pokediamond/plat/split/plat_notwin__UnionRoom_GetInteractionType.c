/* UnionRoom_GetInteractionType: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "struct_defs/struct_0203330C.h"
#include "struct_defs/union_room_game_info.h"
#include "trainer_info.h"
#include "union_room.h"
#include "unk_02033200.h"

#include "struct_defs/union_room_game_info.h"
static struct {
    int unk_00;
    UnionRoomGameInfo *gameInfo;
} sUnionRoomData;
enum UnionRoomInteraction UnionRoom_GetInteractionType(UnionRoomManager *manager, int localID);

enum UnionRoomInteraction UnionRoom_GetInteractionType(UnionRoomManager *manager, int localID)
{
    localID--;
    TrainerInfo *trainerInfo = sub_02033FB0(localID);

    UnionRoom_ResetActivity(manager);

    if (trainerInfo == NULL) {
        return UR_INTERACTION_BUSY;
    }

    UnkStruct_0203330C *userInfo = (UnkStruct_0203330C *)manager->bssDesc[localID]->gameInfo.userGameInfo;
    UnionRoomGameInfo *gameInfo = (UnionRoomGameInfo *)userInfo->unk_30;

    sUnionRoomData.gameInfo = gameInfo;

    switch (gameInfo->activity) {
    case UR_STATUS_NONE:
        return UR_INTERACTION_TALK;
    case UR_STATUS_DRAWING:
        return UR_INTERACTION_JOIN_DRAW;
    case UR_STATUS_MIXING_RECORDS:
        return UR_INTERACTION_JOIN_MIX_RECORDS;
    case UR_STATUS_UNK_03:
        return UR_INTERACTION_JOIN_SPIN_TRADE;
    case UR_STATUS_BUSY:
    case UR_STATUS_SHOWING_TRAINER_CASE:
    case UR_STATUS_BATTLING:
    case UR_STATUS_TRADING:
    case UR_STATUS_UNK_08:
    case UR_STATUS_UNK_11:
        return UR_INTERACTION_BUSY;
    }

    return UR_INTERACTION_BUSY;
}
