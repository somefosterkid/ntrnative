#include "communication_information.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "struct_decls/wi_fi_list.h"
#include "struct_defs/wi_fi_history.h"

#include "battle_regulation.h"
#include "communication_system.h"
#include "heap.h"
#include "record_mixed_rng.h"
#include "save_player.h"
#include "savedata.h"
#include "trainer_info.h"
#include "underground.h"
#include "unk_02033200.h"
#include "unk_0203909C.h"
#include "wifi_history_save_data.h"
#include "wifi_list.h"

typedef struct CommPlayerInfo {
    u8 regulationBuffer[32];
    u8 trainerInfoBuffer[32];
    DWCFriendData friendData;
    u16 unk_4C[8];
    u8 macAddress[6];
    u8 netId;
    u8 country;
    u8 region;
    u8 hasGiftPenalty;
} CommPlayerInfo;

typedef struct CommPlayerRecord {
    u16 win;
    u16 lose;
    u16 trades;
} CommPlayerRecord;

enum InfoState {
    INFO_STATE_EMPTY = 0,
    INFO_STATE_BEGIN_RECIEVE,
    INFO_STATE_RECIEVE,
    INFO_STATE_END_RECIEVE,
    INFO_STATE_MAX
};

typedef struct CommunicationInformation {
    TrainerInfo *personalTrainerInfo;
    const BattleRegulation *regulation;
    SaveData *saveData;
    CommPlayerInfo playerInfo[MAX_CONNECTED_PLAYERS];
    TrainerInfo *trainerInfo[MAX_CONNECTED_PLAYERS];
    CommPlayerRecord playerRecord[MAX_CONNECTED_PLAYERS];
    u8 infoState[MAX_CONNECTED_PLAYERS];
    u8 dataFinishedReading;
    u8 dataRecvFlag;
    u8 curNetId;
} CommunicationInformation;

extern CommunicationInformation *sCommInfo;

void CommInfo_Init(SaveData *saveData, const BattleRegulation *regulation);

void CommInfo_Delete(void);

BOOL CommInfo_IsInitialized(void);

void CommInfo_SendPlayerInfo(void);

int CommPlayerInfo_Size(void);

void CommInfo_FinishReading(int unused0, int unused1, void *unused2, void *unused3);

BOOL CommInfo_IsDataFinishedReading(void);

void CommInfo_RecvPlayerDataArray(int netId, int param1, void *src, void *unused);

void CommInfo_RecvPlayerData(int netId, int param1, void *src, void *param3);

BOOL CommInfo_ServerSendArray(void);

BOOL CommInfo_IsReceivingData(void);

void CommInfo_InitPlayer(int netId);

BOOL sub_02032DC4(int netId);

BOOL sub_02032DE0(int netId);

BOOL sub_02032E00(int netId);

void sub_02032E1C(int netId);

void CommInfo_SetReceiveEnd(int netId);

int CommInfo_NewNetworkId(void);

int CommInfo_CountReceived(void);

BOOL sub_02032E90(void);

TrainerInfo *CommInfo_TrainerInfo(int netId);

DWCFriendData *CommInfo_DWCFriendData(int netId);

int sub_02032F40(int param0);

u16 *sub_02032F54(int netId);

int CommInfo_PlayerCountry(int netId);

int CommInfo_PlayerRegion(int netId);

BOOL CommInfo_PlayerHasGiftPenalty(int netID);

BOOL CommInfo_CheckBattleRegulation(void);

void CommInfo_UpdatePlayerRecord(int param0, int val);

void CommInfo_SavePlayerRecord(SaveData *saveData);

void sub_020331B4(SaveData *saveData, int param1)
{
    if (param1 == 1) {
        CommInfo_UpdatePlayerRecord(0, 1);
    } else if (param1 == -1) {
        CommInfo_UpdatePlayerRecord(1, 1);
    }

    CommInfo_SavePlayerRecord(saveData);
}

void CommInfo_SetTradeResult(SaveData *saveData, int val)
{
    CommInfo_UpdatePlayerRecord(2, val);
    CommInfo_SavePlayerRecord(saveData);
}

void CommInfo_SetPersonalTrainerInfo(TrainerInfo *trainerInfo);
