/* ov06_022439F8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle_tower_save.h"
#include "field/field_system.h"
#include "game_records.h"
#include "generated/battle_tower_modes.h"
#include "inlines.h"
#include "savedata.h"
#include "struct_defs/battle_tower.h"

u16 CheckIfRibbonsEarned(BattleTower *battleTower);
void ov06_02243938(BattleTower *battleTower, FieldSystem *fieldSystem, u16 streak);
void ov06_02243984(BattleTower *battleTower, SaveData *saveData, BOOL param2, u16 streak);

void ov06_022439F8(BattleTower *battleTower, FieldSystem *fieldSystem)
{
    SaveData *saveData = fieldSystem->saveData;
    GameRecords *records = SaveData_GetGameRecords(saveData);

    if (battleTower->challengeMode != BATTLE_TOWER_MODE_5) {
        int recordIndex = battleTower->challengeMode * 2 + 0x35;
        u16 oldStreak = GameRecords_GetRecordValue(records, recordIndex);
        u16 streak = GameRecords_SetAndLimitRecordValue(records, recordIndex, battleTower->startingStreak + battleTower->currentBattle);
        u32 newRecord;

        if (streak > 1 && (oldStreak < streak || (oldStreak == streak && streak % 7 == 0))) {
            ov06_02243938(battleTower, fieldSystem, streak);
        }

        if ((u16)WifiBattleTowerRecord_UpdateBitFlag(battleTower->wifiRecord, 8 + battleTower->challengeMode, 0)) {
            newRecord = GameRecords_AddToRecordValue(records, recordIndex + 1, battleTower->currentBattle);
        } else {
            newRecord = GameRecords_SetRecordValue(records, recordIndex + 1, battleTower->currentBattle);
        }

        WifiBattleTowerRecord_UpdateBitFlag(battleTower->wifiRecord, 8 + battleTower->challengeMode, 2);
        GameRecords_AddToRecordValue(records, 0x1D, battleTower->currentBattle);
        WifiBattleTowerRecord_UpdateRoomNum(battleTower->wifiRecord, battleTower->challengeMode, 2);
        GameRecords_AddToRecordValue(SaveData_GetGameRecords(saveData), 0xF, 1);
        CheckIfRibbonsEarned(battleTower);

        newRecord++;
        if (newRecord > 9999) {
            newRecord = 9999;
        }

        ov06_02243984(battleTower, saveData, FALSE, newRecord);
    }
}
