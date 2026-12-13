#include "pch/global_pch.h"
#define CommManager_StartDrawServer sub_02032888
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

static UnionRoomManager *UnionRoom_New(FieldSystem *fieldSystem);
static void UnionRoom_RunTask(SysTask *task, void *manager);
static void UnionRoomTask_HandleConnection(UnionRoomManager *manager);
static void UnionRoomTask_WaitForRestart(UnionRoomManager *manager);
static void UnionRoom_SetTask(UnionRoomManager *manager, UnionRoomTask task, int timer);
static void UnionRoomTask_Exit(UnionRoomManager *manager);
static void UnionRoomTask_WaitForExit(UnionRoomManager *manager);
static void UnionRoom_Free(UnionRoomManager *manager);
static void UnionRoomTask_WaitForConnectSuccess(UnionRoomManager *manager);
static void UnionRoomTask_WaitForClient(UnionRoomManager *manager);
static void UnionRoomTask_WaitForClientDisconnect(UnionRoomManager *manager);
static void UnionRoomTask_WaitForDisconnect(UnionRoomManager *manager);
static void UnionRoomTask_WaitForPlayerInfo(UnionRoomManager *manager);
static void UnionRoomTask_WaitForFieldTaskEnd(UnionRoomManager *manager);
static void UnionRoom_ResetState(UnionRoomManager *manager);
static BOOL UnionRoom_HasConnectedClients(void);
static int UnionRoom_GetTrainerBusyMessage(UnionRoomManager *manager, int playerIndex);
static int UnionRoom_GetStartMessage(int activityIndex, int gender, StringTemplate *strTemplate);
static void UnionRoomTask_AnnounceEntry(UnionRoomManager *manager);
static void UnionRoom_ClearStatus(UnionRoomGameInfo *gameInfo);

UnionRoomManager *FieldSystem_InitUnionRoom(FieldSystem *fieldSystem);

void FieldSystem_ExitUnionRoom(FieldSystem *fieldSystem);

UnionRoomManager *UnionRoom_New(FieldSystem *fieldSystem);

void UnionRoomTask_AnnounceEntry(UnionRoomManager *manager);

#if defined(SDK_PORT) || defined(NONMATCHING)
int Unk_021C0850 __asm__("dp_plat_union_room_Unk_021C0850") __attribute__((weak));
#else
#if defined(SDK_PORT) || defined(NONMATCHING)
extern int Unk_021C0850 __asm__("dp_plat_union_room_Unk_021C0850");
#else
extern int Unk_021C0850;
#endif
#endif

void UnionRoomTask_HandleConnection(UnionRoomManager *manager);

void UnionRoomTask_WaitForRestart(UnionRoomManager *manager);

BOOL UnionRoom_HasConnectedClients(void);

void UnionRoomTask_WaitForClient(UnionRoomManager *manager);

void UnionRoomTask_WaitForClientDisconnect(UnionRoomManager *manager);

void UnionRoom_SetTask(UnionRoomManager *manager, UnionRoomTask task, int timer);

#if defined(SDK_PORT) || defined(NONMATCHING)
WMBssDesc *Unk_021C085C[16] __asm__("dp_plat_union_room_Unk_021C085C") __attribute__((weak));
#else
#if defined(SDK_PORT) || defined(NONMATCHING)
extern WMBssDesc *Unk_021C085C[16] __asm__("dp_plat_union_room_Unk_021C085C");
#else
extern WMBssDesc *Unk_021C085C[16];
#endif
#endif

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

#if defined(SDK_PORT) || defined(NONMATCHING)
UnionRoomGameInfo *Unk_021C0854 __asm__("dp_plat_union_room_Unk_021C0854") __attribute__((weak));
#else
#if defined(SDK_PORT) || defined(NONMATCHING)
extern UnionRoomGameInfo *Unk_021C0854 __asm__("dp_plat_union_room_Unk_021C0854");
#else
extern UnionRoomGameInfo *Unk_021C0854;
#endif
#endif

enum UnionRoomInteraction UnionRoom_GetInteractionType(UnionRoomManager *manager, int localID);

enum UnionRoomInteraction UnionRoom_StartInteraction(UnionRoomManager *manager, int localID, enum UnionRoomInteraction interaction);

enum UnionRoomConnectState UnionRoom_GetConnectState(UnionRoomManager *manager);

enum UnionRoomActivity UnionRoom_GetActivityAnswer(UnionRoomManager *manager);

enum UnionRoomActivity UnionRoom_GetActivityProposal(UnionRoomManager *manager);

void UnionRoom_SendActivity(UnionRoomManager *manager, enum UnionRoomActivitySendMode mode, u32 value);

void Dummy_0205B988(int param0, int param1, void *param2, void *param3);

void Dummy_0205B98C(int param0, int param1, void *param2, void *param3);

void UnionRoom_RecvRestart(int unused0, int unused1, void *unused2, void *fieldSystemPtr)
{
    FieldSystem *fieldSystem = (FieldSystem *)fieldSystemPtr;

    UnionRoom_SetTask(fieldSystem->unionRoomMan, UnionRoomTask_HandleConnection, 2);
    UnionRoom_ResetState(fieldSystem->unionRoomMan);
}

/* dp81: D/P keeps this TU's statics in one .bss block at UNK_021C5A70 (the unk_ gaps are other statics of D/P's TU) */
extern struct DPStatics_UNK_021C5A70 {
    unsigned char unk_00[8];
    int Unk_021C0858;
} UNK_021C5A70;


void UnionRoom_RecvActivityProposal(int unused0, int unused1, void *data, void *fieldSystemPtr)
{
    FieldSystem *fieldSystem = (FieldSystem *)fieldSystemPtr;
    u8 *buffer = (u8 *)data;

    if (fieldSystem->unionRoomMan->chatEnded == FALSE) {
        fieldSystem->unionRoomMan->peerActivity = *buffer;
        UNK_021C5A70.Unk_021C0858 = *buffer;
    }
}

void UnionRoom_RecvActivityAnswer(int unused0, int unused1, void *data, void *fieldSystemPtr)
{
    FieldSystem *fieldSystem = (FieldSystem *)fieldSystemPtr;
    u8 *buffer = (u8 *)data;

    fieldSystem->unionRoomMan->unused_2C = 1;
    fieldSystem->unionRoomMan->activityAnswer = *buffer;

    if (*buffer == UR_ACTIVITY_DRAW) {
        CommManager_StartDrawServer();
    }
}

void UnionRoom_RecvChatEnded(int unused0, int unused1, void *unused2, void *fieldSystemPtr)
{
    FieldSystem *fieldSystem = (FieldSystem *)fieldSystemPtr;

    fieldSystem->unionRoomMan->chatEnded = TRUE;
}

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
