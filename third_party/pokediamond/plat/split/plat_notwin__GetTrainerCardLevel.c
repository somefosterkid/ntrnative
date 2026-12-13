/* GetTrainerCardLevel: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "game_records.h"
#include "pokedex.h"
#include "savedata.h"
#include "system_flags.h"
#include "underground.h"
#include "vars_flags.h"

SaveData *FieldSystem_GetSaveData(FieldSystem *fieldSystem);
VarsFlags *Save_VarsFlags_Get(SaveData *saveData);
u32 GameStats_GetCapped(GameRecords *stats, s32 idx);

u8 GetTrainerCardLevel(FieldSystem *fieldSystem)
{
    u8 level;
    SaveData *saveData = FieldSystem_GetSaveData(fieldSystem);
    GameRecords *stats = SaveData_GetGameRecords(saveData);
    VarsFlags *varsFlags = Save_VarsFlags_Get(saveData);
    UndergroundRecord *undergroundRecord = SaveData_GetUndergroundRecord(saveData);
    level = 0;

    if (SystemFlag_CheckGameCompleted(varsFlags)) {
        level++;
    }

    if (Pokedex_NationalDexCompleted(SaveData_GetPokedex(saveData))) {
        level++;
    }

    if (GameStats_GetCapped(stats, 0x35) >= 100 || GameStats_GetCapped(stats, 0x37) >= 100 || GameStats_GetCapped(stats, 0x39) >= 100 || GameStats_GetCapped(stats, 0x3B) >= 100 || GameStats_GetCapped(stats, 0x3D) >= 100) {
        level++;
    }

    if (SystemFlag_CheckContestMaster(varsFlags, 0) || SystemFlag_CheckContestMaster(varsFlags, 1) || SystemFlag_CheckContestMaster(varsFlags, 3) || SystemFlag_CheckContestMaster(varsFlags, 4) || SystemFlag_CheckContestMaster(varsFlags, 2)) {
        level++;
    }

    if (UndergroundRecord_HasPlatBaseFlag(undergroundRecord) == TRUE) {
        level++;
    }

    return level;
}
