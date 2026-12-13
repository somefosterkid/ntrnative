#include "pch/global_pch.h"

#include <nitro.h>

#include "generated/battle_tower_modes.h"

#include "struct_defs/battle_tower.h"

#include "field/field_system.h"

#include "battle_tower_save.h"
#include "game_records.h"
#include "journal.h"
#include "savedata.h"

u16 CheckIfRibbonsEarned(BattleTower *battleTower);
void sub_0204A5EC(BattleTower *battleTower, SaveData *saveData, BOOL param2, u16 streak);

void BattleTower_UpdateGameRecordsAndJournal(BattleTower *battleTower, FieldSystem *fieldSystem)
{
    SaveData *saveData = fieldSystem->saveData;

    if (battleTower->challengeMode != BATTLE_TOWER_MODE_5) {
        GameRecords *records = SaveData_GetGameRecords(saveData);
        int recordIndex = battleTower->challengeMode * 2 + 0x35;
        u32 streak;

        if ((u16)WifiBattleTowerRecord_UpdateBitFlag(battleTower->wifiRecord, 8 + battleTower->challengeMode, 0)) {
            streak = GameRecords_AddToRecordValue(records, recordIndex + 1, 7);
        } else {
            streak = GameRecords_SetRecordValue(records, recordIndex + 1, 7);
        }

        WifiBattleTowerRecord_UpdateBitFlag(battleTower->wifiRecord, 8 + battleTower->challengeMode, 1);
        GameRecords_GetRecordValue(records, recordIndex);
        GameRecords_SetAndLimitRecordValue(records, recordIndex, streak);
        GameRecords_AddToRecordValue(records, 0x1D, 7);
        WifiBattleTowerRecord_UpdateRoomNum(battleTower->wifiRecord, battleTower->challengeMode, 3);
        GameRecords_AddToRecordValue(records, 0xF, 1);
        GameRecords_IncrementTrainerScore(records, 0xE);
        CheckIfRibbonsEarned(battleTower);
        sub_0204A5EC(battleTower, saveData, TRUE, streak);

        if (battleTower->challengeMode == BATTLE_TOWER_MODE_LINK_MULTI || battleTower->challengeMode == BATTLE_TOWER_MODE_WIFI) {
            void *journalEntryOnlineEvent = JournalEntry_CreateEventBattleRoom(battleTower->heapID);
            JournalEntry_SaveData(fieldSystem->journalEntry, journalEntryOnlineEvent, JOURNAL_ONLINE_EVENT);
        }
    }
}
