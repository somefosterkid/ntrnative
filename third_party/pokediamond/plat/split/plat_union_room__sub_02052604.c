#include "union_room.h"

#include <nitro.h>

#include "constants/union_room_message_types.h"
#include "constants/versions.h"

#include "struct_defs/struct_0203330C.h"
#include "struct_defs/union_room_game_info.h"

#include "field/field_system.h"

#include "appearance.h"
#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "easy_chat_sentence.h"
#include "easy_chat_words.h"
#include "field_system.h"
#include "field_task.h"
#include "heap.h"
#include "journal.h"
#include "math_util.h"
#include "message.h"
#include "save_player.h"
#include "savedata.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "trainer_case.h"
#include "trainer_info.h"
#include "unk_02033200.h"
#include "unk_02095E98.h"
#include "unk_02099500.h"

#include "res/text/bank/country_names.h"
#include "res/text/bank/greetings.h"
#include "res/text/bank/union_room.h"

UnionRoomManager *UnionRoom_New(FieldSystem *fieldSystem);
void UnionRoom_RunTask(SysTask *task, void *manager);
void UnionRoomTask_HandleConnection(UnionRoomManager *manager);
void UnionRoomTask_WaitForRestart(UnionRoomManager *manager);
void UnionRoom_SetTask(UnionRoomManager *manager, UnionRoomTask task, int timer);
void UnionRoomTask_Exit(UnionRoomManager *manager);
void UnionRoomTask_WaitForExit(UnionRoomManager *manager);
void UnionRoom_Free(UnionRoomManager *manager);
void UnionRoomTask_WaitForConnectSuccess(UnionRoomManager *manager);
void UnionRoomTask_WaitForClient(UnionRoomManager *manager);
void UnionRoomTask_WaitForClientDisconnect(UnionRoomManager *manager);
void UnionRoomTask_WaitForDisconnect(UnionRoomManager *manager);
void UnionRoomTask_WaitForPlayerInfo(UnionRoomManager *manager);
void UnionRoomTask_WaitForFieldTaskEnd(UnionRoomManager *manager);
void UnionRoom_ResetState(UnionRoomManager *manager);
BOOL UnionRoom_HasConnectedClients(void);
int UnionRoom_GetTrainerBusyMessage(UnionRoomManager *manager, int playerIndex);
int UnionRoom_GetStartMessage(int activityIndex, int gender, StringTemplate *strTemplate);
void UnionRoomTask_AnnounceEntry(UnionRoomManager *manager);
void UnionRoom_ClearStatus(UnionRoomGameInfo *gameInfo);

UnionRoomManager *FieldSystem_InitUnionRoom(FieldSystem *fieldSystem);

void FieldSystem_ExitUnionRoom(FieldSystem *fieldSystem);

UnionRoomManager *UnionRoom_New(FieldSystem *fieldSystem);

void UnionRoomTask_AnnounceEntry(UnionRoomManager *manager);

extern int Unk_021C0850;

void UnionRoomTask_HandleConnection(UnionRoomManager *manager);

void UnionRoomTask_WaitForRestart(UnionRoomManager *manager);

BOOL UnionRoom_HasConnectedClients(void);

void UnionRoomTask_WaitForClient(UnionRoomManager *manager);

void UnionRoomTask_WaitForClientDisconnect(UnionRoomManager *manager);

void UnionRoom_SetTask(UnionRoomManager *manager, UnionRoomTask task, int timer);

extern WMBssDesc *Unk_021C085C[16];

void UnionRoom_RunTask(SysTask *unused, void *managerPtr);

void UnionRoomTask_Exit(UnionRoomManager *manager);

void UnionRoomTask_WaitForExit(UnionRoomManager *manager);

void UnionRoomTask_WaitForConnectSuccess(UnionRoomManager *manager);

void UnionRoomTask_WaitForFieldTaskEnd(UnionRoomManager *manager);

void UnionRoomTask_WaitForPlayerInfo(UnionRoomManager *manager);

void UnionRoomTask_WaitForDisconnect(UnionRoomManager *manager);

void UnionRoom_Free(UnionRoomManager *manager);

FieldSystem *UnionRoom_GetFieldSystem(UnionRoomManager *manager);

WMBssDesc *UnionRoom_GetBssDesc(UnionRoomManager *manager, int index);

extern UnionRoomGameInfo *Unk_021C0854;

enum UnionRoomInteraction UnionRoom_GetInteractionType(UnionRoomManager *manager, int localID);

enum UnionRoomInteraction UnionRoom_StartInteraction(UnionRoomManager *manager, int localID, enum UnionRoomInteraction interaction);

enum UnionRoomConnectState UnionRoom_GetConnectState(UnionRoomManager *manager)
{
    return manager->connectState;
}

enum UnionRoomActivity UnionRoom_GetActivityAnswer(UnionRoomManager *manager)
{
    if (manager->chatEnded) {
        return UR_ACTIVITY_DECLINED;
    }

    if (CommSys_ConnectedCount() < 2) {
        return UR_ACTIVITY_DECLINED;
    }

    if (CommSys_CurNetId() == 0) {
        // dropping the "==" breaks the checksum
        if (CommManager_IsConnectUnionServer() == TRUE) {
            return manager->activityAnswer;
        }
    } else {
        if (CommManager_IsConnectedUnionClientSuccess() == 1) {
            return manager->activityAnswer;
        }
    }

    return UR_ACTIVITY_DECLINED;
}

enum UnionRoomActivity UnionRoom_GetActivityProposal(UnionRoomManager *manager)
{
    // dropping the "==" breaks the checksum
    if (CommManager_IsConnectUnionServer() == TRUE) {
        return manager->peerActivity;
    }

    return UR_ACTIVITY_DECLINED;
}

void UnionRoom_SendActivity(UnionRoomManager *manager, enum UnionRoomActivitySendMode mode, u32 value)
{
    u8 proposed = (u8)value;

    switch (mode) {
    case UR_ACTIVITY_SEND_PROPOSAL:
        if (manager->chatEnded == FALSE) {
            manager->proposedActivity = proposed;
            CommSys_SendData(99, &proposed, 1);
        }
        break;
    case UR_ACTIVITY_SEND_ANSWER:
        if (value == 0) {
            u8 answer = manager->peerActivity;

            CommSys_SendDataServer(103, &answer, 1);
            manager->answerDeclined = value;
        } else {
            u8 answer = UR_ACTIVITY_DECLINED;

            CommSys_SendDataServer(103, &answer, 1);
            manager->answerDeclined = value;
        }
        break;
    }
}

void Dummy_0205B988(int param0, int param1, void *param2, void *param3)
{
    return;
}

void Dummy_0205B98C(int param0, int param1, void *param2, void *param3)
{
    return;
}

void UnionRoom_RecvRestart(int unused0, int unused1, void *unused2, void *fieldSystemPtr);

extern int Unk_021C0858;

void UnionRoom_RecvActivityProposal(int unused0, int unused1, void *data, void *fieldSystemPtr);

void UnionRoom_RecvActivityAnswer(int unused0, int unused1, void *data, void *fieldSystemPtr);

void UnionRoom_RecvChatEnded(int unused0, int unused1, void *unused2, void *fieldSystemPtr);

BOOL UnionRoom_HasChatEnded(UnionRoomManager *manager);

int UnionRoom_SendChatEnded(UnionRoomManager *manager, int result);

void UnionRoom_RecvTrainerCase(int netId, int unused1, void *data, void *fieldSystemPtr);

u8 *UnionRoom_GetTrainerCaseRecvBuffer(int netId, void *fieldSystemPtr, int unused2);

void UnionRoom_RecvPartySelectionResult(int netId, int unused1, void *data, void *fieldSystemPtr);

u16 UnionRoom_GetPartySelectionCancelState(UnionRoomManager *manager);

void UnionRoom_SendPartySelectionResult(enum UnionRoomPartySelectionResult result);

extern const int sMessagesShowingTrainerCase[2][2];

extern const int sMessagesDrawing[4][2];

extern const int sMessagesBattling[4][2];

extern const int sMessagesTrading[2][2];

extern const int sMessagesMixingRecords[4][2];

extern const int sMessagesSpinTrading[4][2];

extern const int sMessagesStartActivity[7][2];

extern const int sMessagesThisIsPlayerAskDoSomething[2];

extern const int sMessagesTrainerAppearsBusy[2];

extern const int sMessagesDeclinedStartActivity[6][2];

extern const int sMessagesRequirements[3][2];

extern const int sMessagesWaitForAnswer[7][2];

extern const int sMessagesAskJoinActivity[3][2];

extern const int sMessagesJoinedActivity[3][2];

extern const int sMessagesDeclinedJoinActivity[3][2];

extern const int sMessagesDoSomethingElse[2];

extern const int sMessagesAskIfYouWantSomething[2];

extern const int sMessagesSomethingElseToDo[2];

extern const int sMessagesBadEgg[2];

extern const u16 gUnionRoomGroupPlayerIndices[10];

int UnionRoom_GetGroupFromPlayerIndex(int playerIndex);

int UnionRoom_GetTrainerBusyMessage(UnionRoomManager *manager, int playerIndex);

int UnionRoom_GetTrainerCasePlayerMessage(StringTemplate *strTemplate);

int UnionRoom_GetStartMessage(int activityIndex, int gender, StringTemplate *strTemplate);

int UnionRoom_GetMessage(UnionRoomManager *manager, int localID, int msgType, StringTemplate *strTemplate);

u8 UnionRoom_GetCommInfoGameCode(void);

void UnionRoom_UpdateMemberInfo(UnionRoomGameInfo *gameInfo, int unused);

void UnionRoom_SetStatus(enum UnionRoomStatus status);

extern const int sTealaMessages[20];

int UnionRoom_GetTealaMessage(UnionRoomManager *manager, StringTemplate *strTemplate);

void UnionRoom_ClearStatus(UnionRoomGameInfo *gameInfo);

void UnionRoom_SetPendingSentence(UnionRoomManager *manager, EasyChatSentence *sentence);

EasyChatSentence *UnionRoom_TakePendingSentence(UnionRoomManager *manager);

void UnionRoom_DoGreeting(StringTemplate *strTemplate, BOOL useConnectedPlayer, int localID, TrainerInfo *playerTrainerInfo, UnlockedEasyChatWords *unlockedWords);

void UnionRoom_SetSentence(EasyChatSentence *sentence);

void UnionRoom_ResetActivity(UnionRoomManager *manager);

void UnionRoom_ResetState(UnionRoomManager *manager);

TrainerCase *UnionRoom_GetTrainerCase(UnionRoomManager *manager);

void UnionRoom_FreeTrainerCases(UnionRoomManager *manager);

void UnionRoom_SendTrainerCase(UnionRoomManager *manager);
