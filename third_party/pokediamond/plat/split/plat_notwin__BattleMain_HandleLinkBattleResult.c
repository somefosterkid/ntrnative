/* BattleMain_HandleLinkBattleResult: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_main.h"
#include "comm_manager.h"
#include "communication_system.h"
#include "constants/battle.h"
#include "constants/heap.h"
#include "field_battle_data_transfer.h"
#include "game_overlay.h"
#include "game_records.h"
#include "generated/game_records.h"
#include "heap.h"
#include "nitro/fs/overlay.h"
#include "nitro/mi/memory.h"
#include "nitro/types.h"
#include "overlay010/ov10_0221F800.h"
#include "overlay_manager.h"
#include "trainer_info.h"

FS_EXTERN_OVERLAY(overlay10);

BOOL BattleMain_HandleLinkBattleResult(ApplicationManager *appMan)
{
    FieldBattleDTO *dto = ApplicationManager_Args(appMan);
    u8 netID = CommSys_CurNetId();

    if ((dto->battleType & BATTLE_TYPE_LINK) == FALSE
        || dto->battleType & BATTLE_TYPE_FRONTIER) {
        return FALSE;
    }

    Overlay_LoadByID((u32)(uintptr_t)&SDK_OVERLAY_overlay10_ID, OVERLAY_LOAD_ASYNC);
    TrainerIntroData *trainerIntroData = Heap_Alloc(HEAP_ID_BATTLE, sizeof(TrainerIntroData));

    dto->postBattleData = trainerIntroData;
    MI_CpuClearFast(trainerIntroData, sizeof(TrainerIntroData));
    trainerIntroData->dto = dto;

    switch (dto->resultMask) {
    case BATTLE_RESULT_WIN:
        if (!CommManager_IsConnectedToWifi()) {
            GameRecords_IncrementRecordValue(dto->records, RECORD_LOCAL_LINK_BATTLE_WINS);
        } else {
            GameRecords_IncrementRecordValue(dto->records, RECORD_WIFI_BATTLE_WINS);
        }
        break;
    case BATTLE_RESULT_LOSE:
        if (!CommManager_IsConnectedToWifi()) {
            GameRecords_IncrementRecordValue(dto->records, RECORD_LOCAL_LINK_BATTLE_LOSSES);
        } else {
            GameRecords_IncrementRecordValue(dto->records, RECORD_WIFI_BATTLE_LOSSES);
        }
        break;
    case BATTLE_RESULT_DRAW:
    case BATTLE_RESULT_PLAYER_FLED:
        if (!CommManager_IsConnectedToWifi()) {
            GameRecords_IncrementRecordValue(dto->records, RECORD_UNK_023);
        } else {
            GameRecords_IncrementRecordValue(dto->records, RECORD_UNK_028);
        }
        break;
    }

    if (dto->battleType & BATTLE_TYPE_2vs2) {
        for (int i = 0; i < MAX_BATTLERS; i++) {
            trainerIntroData->party[sub_020362F4(i)] = dto->parties[i];
            trainerIntroData->trainerNames[sub_020362F4(i)] = TrainerInfo_NameNewString(dto->trainerInfo[i], HEAP_ID_BATTLE);
        }

        trainerIntroData->heapID = HEAP_ID_BATTLE;
        trainerIntroData->mode = 2;
        trainerIntroData->playerSide = 1;

        if (dto->resultMask != BATTLE_RESULT_PLAYER_FLED) {
            trainerIntroData->battleResult = dto->resultMask;
        } else {
            trainerIntroData->battleResult = 3;
        }
    } else {
        trainerIntroData->party[sub_020362F4(netID)] = dto->parties[netID];
        trainerIntroData->party[sub_020362F4(netID ^ 1)] = dto->parties[netID ^ 1];
        trainerIntroData->trainerNames[sub_020362F4(netID)] = TrainerInfo_NameNewString(dto->trainerInfo[netID], HEAP_ID_BATTLE);
        trainerIntroData->trainerNames[sub_020362F4(netID ^ 1)] = TrainerInfo_NameNewString(dto->trainerInfo[netID ^ 1], HEAP_ID_BATTLE);
        trainerIntroData->heapID = HEAP_ID_BATTLE;
        trainerIntroData->mode = 2;
        trainerIntroData->playerSide = 0;

        if (dto->resultMask != BATTLE_RESULT_PLAYER_FLED) {
            trainerIntroData->battleResult = dto->resultMask;
        } else {
            trainerIntroData->battleResult = 3;
        }
    }

    ov10_0221F800(trainerIntroData);

    return TRUE;
}
