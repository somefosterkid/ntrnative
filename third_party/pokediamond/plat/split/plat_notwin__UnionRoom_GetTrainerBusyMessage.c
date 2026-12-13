/* UnionRoom_GetTrainerBusyMessage: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "math_util.h"
#include "struct_defs/struct_0203330C.h"
#include "struct_defs/union_room_game_info.h"
#include "trainer_info.h"
#include "union_room.h"

extern int UnionRoom_GetGroupFromPlayerIndex(int playerIndex);
extern TrainerInfo *sub_0202EF84(int index);
extern const int UNK_020F5894[2];
extern const int UNK_020F58B4[2][2];
extern const int UNK_020F58C4[2][2];
extern const int UNK_020F5964[4][2];
extern const int UNK_020F5984[4][2];
extern const int UNK_020F59A4[4][2];
extern const int UNK_020F59C4[4][2];

int UnionRoom_GetTrainerBusyMessage(UnionRoomManager *manager, int playerIndex)
{
    int gender, index;
    TrainerInfo *trainerInfo;
    UnkStruct_0203330C *userInfo;
    UnionRoomGameInfo *gameInfo;

    if (playerIndex > 9) {
        index = UnionRoom_GetGroupFromPlayerIndex(playerIndex);
        if (playerIndex == -1) {
            ErrorHandling_AssertFail();
        }
    } else {
        index = playerIndex;
    }

    trainerInfo = sub_0202EF84(index);
    userInfo = (UnkStruct_0203330C *)manager->bssDesc[index]->gameInfo.userGameInfo;
    gameInfo = (UnionRoomGameInfo *)userInfo->unk_30;

    if (trainerInfo == NULL) {
        return 40;
    }

    if (playerIndex > 9) {
        gender = gameInfo->appearanceAndGender[(playerIndex - 10) % 4];
        gender = gender >> 7;
    } else {
        gender = TrainerInfo_Gender(trainerInfo);
    }

    switch (gameInfo->activity) {
    case UR_STATUS_BUSY:
    case UR_STATUS_UNK_11:
        return UNK_020F5894[gender];
    case UR_STATUS_SHOWING_TRAINER_CASE:
        return UNK_020F58C4[LCRNG_Next() % 2][gender];
    case UR_STATUS_BATTLING:
        return UNK_020F5984[LCRNG_Next() % 4][gender];
    case UR_STATUS_TRADING:
        return UNK_020F58B4[LCRNG_Next() % 2][gender];
    case UR_STATUS_DRAWING:
    case UR_STATUS_UNK_08:
        return UNK_020F5964[LCRNG_Next() % 4][gender];
    case UR_STATUS_MIXING_RECORDS:
    case UR_STATUS_UNK_09:
        return UNK_020F59A4[LCRNG_Next() % 4][gender];
    case UR_STATUS_UNK_03:
    case UR_STATUS_UNK_10:
        return UNK_020F59C4[LCRNG_Next() % 4][gender];
    }

    return 40;
}
