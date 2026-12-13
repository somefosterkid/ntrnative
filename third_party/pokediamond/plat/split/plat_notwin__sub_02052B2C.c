/* sub_02052B2C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "communication_information.h"
#include "struct_defs/species.h"
#include "struct_defs/union_room_game_info.h"
#include "trainer_info.h"
#include "union_room.h"

u32 PlayerProfile_GetTrainerID(const TrainerInfo *info);

void sub_02052B2C(UnionRoomGameInfo *gameInfo, int unused)
{
    for (int i = 1; i < UNION_ROOM_GROUP_SIZE + 1; i++) {
        int index = i - 1;
        TrainerInfo *trainerInfo = CommInfo_TrainerInfo(i);

        if (trainerInfo != NULL) {
            gameInfo->trainerIDs[index] = PlayerProfile_GetTrainerID(trainerInfo);
            gameInfo->appearanceAndGender[index] = TrainerInfo_Appearance(trainerInfo) | (TrainerInfo_Gender(trainerInfo) << 7);
        } else {
            gameInfo->trainerIDs[index] = 0;
            gameInfo->appearanceAndGender[index] = 0;
        }
    }
}
