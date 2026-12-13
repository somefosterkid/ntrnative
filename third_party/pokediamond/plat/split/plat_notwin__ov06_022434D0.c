/* ov06_022434D0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "struct_defs/battle_tower.h"
#include "battle_tower_save.h"
#include "battle_tower_trainers.h"
#include "constants/battle_tower.h"
#include "constants/heap.h"
#include "game_records.h"
#include "heap.h"
#include "nitro/mi/memory.h"
#include "save_player.h"
#include "savedata.h"
#include "trainer_info.h"

#include <nitro.h>
#include "constants/battle_tower.h"
#include "constants/heap.h"
#include "struct_defs/battle_tower.h"
#include "battle_tower_save.h"
#include "battle_tower_trainers.h"
#include "game_records.h"
#include "heap.h"
#include "save_player.h"
#include "savedata.h"
#include "trainer_info.h"
u16 BattleTower_GetPartySizeForChallengeMode(u16 challengeMode);

BattleTower *ov06_022434D0(SaveData *saveData, u16 resumingFromSave, u16 challengeMode)
{
    BattleTower *battleTower;
    u16 i;

    Heap_CreateAtEnd(HEAP_ID_MAIN, HEAP_ID_59, 0x4000);
    battleTower = Heap_Alloc(HEAP_ID_59, sizeof(BattleTower));
    MI_CpuFill8(battleTower, 0, sizeof(BattleTower));

    battleTower->heapID = HEAP_ID_59;
    battleTower->towerSave = SaveData_GetBattleTowerSave(saveData);
    battleTower->wifiRecord = SaveData_GetWifiBattleTowerRecord(saveData);
    battleTower->sentinel = 0x12345678;

    BattleTowerSave_RecordSave(battleTower->towerSave, FALSE);

    if (!resumingFromSave) {
        battleTower->challengeMode = challengeMode;
        battleTower->partySize = BattleTower_GetPartySizeForChallengeMode(battleTower->challengeMode);
        battleTower->nextOpponentNum = 1;
        battleTower->currentBattle = 0;

        for (i = 0; i < 4; i++) {
            battleTower->partySlots[i] = 0xFF;
        }

        for (i = 0; i < 14; i++) {
            battleTower->trainerIDs[i] = 0xFFFF;
        }

        BattleTowerSave_Init(battleTower->towerSave);
        {
            u8 mode = battleTower->challengeMode;
            BattleTowerSave_SetField(battleTower->towerSave, BT_WIFI_SAVE_FIELD_CHALLENGE_MODE, &mode);
        }
    } else {
        battleTower->challengeMode = BattleTowerSave_GetField(battleTower->towerSave, BT_WIFI_SAVE_FIELD_CHALLENGE_MODE, NULL);
        battleTower->nextOpponentNum = BattleTowerSave_GetField(battleTower->towerSave, BT_WIFI_SAVE_FIELD_NEXT_OPPONENT_NUM, NULL);
        battleTower->currentBattle = battleTower->nextOpponentNum - 1;
        battleTower->partySize = BattleTower_GetPartySizeForChallengeMode(battleTower->challengeMode);

        BattleTowerSave_GetField(battleTower->towerSave, BT_WIFI_SAVE_FIELD_PARTY_SLOTS, battleTower->partySlots);
        BattleTowerSave_GetField(battleTower->towerSave, BT_WIFI_SAVE_FIELD_TRAINER_IDS, battleTower->trainerIDs);

        battleTower->rng = BattleTowerSave_GetField(battleTower->towerSave, BT_WIFI_SAVE_FIELD_RNG_SEED, NULL);

        if (battleTower->challengeMode == 2) {
            battleTower->partnerID = BattleTowerSave_GetField(battleTower->towerSave, BT_WIFI_SAVE_FIELD_PARTNER_ID, NULL);

            BattleTowerSave_GetField(battleTower->towerSave, BT_WIFI_SAVE_FIELD_PARTNER_DATA, &battleTower->unk_7E8[battleTower->partnerID]);
            BattleTower_RestoreStatTrainer(battleTower, &battleTower->partners[battleTower->partnerID], 300 + battleTower->partnerID, BattleTowerSave_GetField(battleTower->towerSave, BT_WIFI_SAVE_FIELD_UNK_00_0, NULL), &battleTower->unk_7E8[battleTower->partnerID], battleTower->heapID);
        }
    }

    battleTower->playerGender = TrainerInfo_Gender(SaveData_GetTrainerInfo(saveData));

    if (battleTower->challengeMode != 5) {
        GameRecords *records = SaveData_GetGameRecords(saveData);
        u16 streakActive = WifiBattleTowerRecord_UpdateBitFlag(battleTower->wifiRecord, 8 + battleTower->challengeMode, 0);

        if (streakActive) {
            battleTower->startingStreak = GameRecords_GetRecordValue(records, 0x36 + battleTower->challengeMode * 2);
        }

        battleTower->victoryRecord = GameRecords_GetRecordValue(records, 0x1d);
        battleTower->roomNum = WifiBattleTowerRecord_UpdateRoomNum(battleTower->wifiRecord, battleTower->challengeMode, 0);
    }

    return battleTower;
}
