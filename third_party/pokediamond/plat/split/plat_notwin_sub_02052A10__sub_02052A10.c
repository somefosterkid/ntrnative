#include "pch/global_pch.h"
#define ErrorHandling_AssertFail GF_AssertFail
#define TrainerInfo_Gender PlayerProfile_GetTrainerGender
#define sMessagesAskIfYouWantSomething UNK_020F58A4
#define sMessagesAskJoinActivity UNK_020F5900
#define sMessagesDeclinedJoinActivity UNK_020F5930
#define sMessagesDeclinedStartActivity UNK_020F5A44
#define sMessagesDoSomethingElse UNK_020F588C
#define sMessagesJoinedActivity UNK_020F5918
#define sMessagesRequirements UNK_020F58E8
#define sMessagesSomethingElseToDo UNK_020F589C
#define sMessagesThisIsPlayerAskDoSomething UNK_020F58AC
#define sMessagesWaitForAnswer UNK_020F59DC
#define sub_02033FB0 sub_0202EF84
/* sub_02052A10: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/union_room_message_types.h"
#include "global/assert.h"
#include "string_template.h"
#include "trainer_info.h"
#include "union_room.h"
#include "unk_02033200.h"

#include "constants/union_room_message_types.h"
#include "notwin/fwd_decls/GF_AssertFail.h"
extern const int sMessagesThisIsPlayerAskDoSomething[2];
extern const int sMessagesDeclinedStartActivity[][2];
extern const int sMessagesRequirements[][2];
extern const int sMessagesWaitForAnswer[][2];
extern const int sMessagesAskJoinActivity[][2];
extern const int sMessagesJoinedActivity[][2];
extern const int sMessagesDeclinedJoinActivity[][2];
extern const int sMessagesDoSomethingElse[2];
extern const int sMessagesAskIfYouWantSomething[2];
extern const int sMessagesSomethingElseToDo[2];
int UnionRoom_GetTrainerBusyMessage(UnionRoomManager *manager, int localID);
int UnionRoom_GetStartMessage(int activity, int gender, StringTemplate *strTemplate);

int sub_02052A10(UnionRoomManager *manager, int localID, int msgType, StringTemplate *strTemplate)
{
    localID--;

    if (msgType == UR_MSG_TRAINER_BUSY) {
        return UnionRoom_GetTrainerBusyMessage(manager, localID);
    }

    TrainerInfo *trainerInfo = sub_02033FB0(localID);
    int gender = TrainerInfo_Gender(trainerInfo);

    switch (msgType) {
    case UR_MSG_LETS_START:
        return UnionRoom_GetStartMessage(manager->proposedActivity - 1, gender, strTemplate);
        break;
    case UR_MSG_THIS_IS_PLAYER_ASK_DO_SOMETHING:
        return sMessagesThisIsPlayerAskDoSomething[gender];
        break;
    case UR_MSG_WAIT_FOR_ANSWER:
        if (manager->proposedActivity == UR_ACTIVITY_NONE) {
            return 0;
        }
        return sMessagesWaitForAnswer[manager->proposedActivity][gender];
        break;
    case UR_MSG_NEED_TWO_LV_30_POKEMON_TO_BATTLE:
    case UR_MSG_CANT_TRADE_IF_ONE_POKEMON:
    case UR_MSG_NEED_EGG_TO_SPIN_TRADE:
        return sMessagesRequirements[msgType - UR_MSG_NEED_TWO_LV_30_POKEMON_TO_BATTLE][gender];
        break;
    case UR_MSG_DECLINED_GREET:
    case UR_MSG_DECLINED_DRAW:
    case UR_MSG_DECLINED_BATTLE:
    case UR_MSG_DECLINED_TRADE:
    case UR_MSG_DECLINED_UNUSED:
    case UR_MSG_DECLINED_SPIN_TRADE_MIX_RECORDS:
        return sMessagesDeclinedStartActivity[msgType - UR_MSG_DECLINED_GREET][gender];
        break;
    case UR_MSG_ASK_JOIN_DRAW:
    case UR_MSG_ASK_JOIN_MIX_RECORDS:
    case UR_MSG_ASK_JOIN_SPIN_TRADE:
        return sMessagesAskJoinActivity[msgType - UR_MSG_ASK_JOIN_DRAW][gender];
        break;
    case UR_MSG_JOINED_DRAW:
    case UR_MSG_JOINED_MIX_RECORDS:
    case UR_MSG_JOINED_SPIN_TRADE:
        return sMessagesJoinedActivity[msgType - UR_MSG_JOINED_DRAW][gender];
        break;
    case UR_MSG_DECLINED_JOIN_DRAW:
    case UR_MSG_DECLINED_JOIN_MIX_RECORDS:
    case UR_MSG_DECLINED_JOIN_SPIN_TRADE:
        return sMessagesDeclinedJoinActivity[msgType - UR_MSG_DECLINED_JOIN_DRAW][gender];
        break;
    case UR_MSG_DO_SOMETHING_ELSE:
        return sMessagesDoSomethingElse[gender];
        break;
    case UR_MSG_ASK_IF_YOU_WANT_SOMETHING:
        return sMessagesAskIfYouWantSomething[gender];
        break;
    case UR_MSG_SOMETHING_ELSE_TO_DO:
        return sMessagesSomethingElseToDo[gender];
        break;
    }

    GF_ASSERT(FALSE);
    return 40;
}
