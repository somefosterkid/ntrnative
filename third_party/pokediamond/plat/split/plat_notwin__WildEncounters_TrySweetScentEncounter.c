/* WildEncounters_TrySweetScentEncounter: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/battle.h"
#include "constants/heap.h"
#include "constants/wild_encounters.h"
#include "encounter.h"
#include "field/field_system.h"
#include "field_battle_data_transfer.h"
#include "field_system.h"
#include "field_task.h"
#include "global/assert.h"
#include "map_header_data.h"
#include "overlay006/dual_slot_encounters.h"
#include "overlay006/wild_encounters.h"
#include "party.h"
#include "pokedex.h"
#include "pokeradar.h"
#include "savedata.h"
#include "struct_defs/pokemon.h"
#include "struct_defs/special_encounter.h"
#include "struct_defs/wild_encounters.h"
#include "system_flags.h"
#include "system_vars.h"
#include "trainer_data.h"
#include "vars_flags.h"

#include "../notwin/ov06_0223BE70.h"

SpecialEncounter *Save_Roamers_Get(SaveData *saveData);
BOOL sub_0202AB54(SpecialEncounter *speEnc);
u32 GetMetatileBehavior(const FieldSystem *fieldSystem, int tileX, int tileZ);
FieldBattleDTO *BattleSetup_New(int heapID, u32 battleType);
u8 GetTileEncounterRateAndType(FieldSystem *fieldSystem, u32 tileBehavior, u8 *encounterType);

BOOL WildEncounters_TrySweetScentEncounter(FieldSystem *fieldSystem, FieldTask *param1)
{
    FieldBattleDTO *battleParams;
    Pokemon *firstPartyMon;
    u8 encounterType;
    BOOL withPartner;
    BOOL safariGameActive;
    BOOL encounterSuccess;
    RadarEncounterData radarData;
    EncounterSlot encounterTable[MAX_GRASS_ENCOUNTERS];
    WildEncounters_FieldParams encounterFieldParams;

    int playerX = PlayerAvatar_GetXCoord(fieldSystem->playerAvatar);
    int playerZ = PlayerAvatar_GetZCoord(fieldSystem->playerAvatar);
    u32 tileBehavior = GetMetatileBehavior(fieldSystem, playerX, playerZ);

    if (GetTileEncounterRateAndType(fieldSystem, tileBehavior, &encounterType) == 0) {
        return FALSE;
    }

    Party *party = SaveData_GetParty(fieldSystem->saveData);
    WildEncounters *encounterData = MapHeaderData_GetWildEncounters(fieldSystem);
    firstPartyMon = Party_GetPokemonBySlotIndex(party, 0);

    InitEncounterFieldParams(fieldSystem, firstPartyMon, encounterData, &encounterFieldParams);

    encounterFieldParams.repelActive = FALSE;
    encounterFieldParams.ignoreAbilityBlock = TRUE;

    memset(&radarData, 0, sizeof(RadarEncounterData));

    if (SystemFlag_CheckHasPartner(SaveData_GetVarsFlags(fieldSystem->saveData))) {
        withPartner = TRUE;
    } else {
        withPartner = FALSE;
    }

    if (!withPartner) {
        Roamer *roamer;

        if (TryEncounterRoamer(fieldSystem, &roamer)) {
            battleParams = BattleSetup_New(HEAP_ID_FIELD2, BATTLE_TYPE_ROAMER);

            FieldBattleDTO_Init(battleParams, fieldSystem);
            AddRoamerToEnemyParty(encounterFieldParams.trainerID, roamer, battleParams);
            RadarChain_Clear(fieldSystem->chain);
            Encounter_StartVsWild(fieldSystem, param1, battleParams);
            return TRUE;
        }
    }

    if (!withPartner) {
        safariGameActive = SystemFlag_CheckSafariGameActive(SaveData_GetVarsFlags(fieldSystem->saveData));
        CreateWildSingleBattle(fieldSystem, safariGameActive, &battleParams);
    } else {
        battleParams = BattleSetup_New(HEAP_ID_FIELD2, BATTLE_TYPE_AI_PARTNER);
    }

    FieldBattleDTO_Init(battleParams, fieldSystem);

    if (encounterType == ENCOUNTER_TYPE_GRASS) {
        for (int i = 0; i < MAX_GRASS_ENCOUNTERS; i++) {
            encounterTable[i].species = encounterData->grassEncounters.encounters[i].species;
            encounterTable[i].maxLevel = encounterData->grassEncounters.encounters[i].level;
            encounterTable[i].minLevel = encounterData->grassEncounters.encounters[i].level;
        }

        BOOL nationalDexObtained = Pokedex_IsNationalDexObtained(SaveData_GetPokedex(FieldSystem_GetSaveData(fieldSystem)));

        WildEncounters_ReplaceTimedEncounters(encounterData, &encounterTable[2].species, &encounterTable[3].species);
        WildEncounters_ReplaceSwarmEncounters(fieldSystem, encounterData, &encounterTable[0].species, &encounterTable[1].species);
        WildEncounters_ReplaceTrophyGardenEncounters(fieldSystem, nationalDexObtained, &encounterTable[6].species, &encounterTable[7].species);
        WildEncounters_ReplaceDualSlotEncounters(encounterData, nationalDexObtained, &encounterTable[8].species, &encounterTable[9].species);

        if (!withPartner) {
            WildEncounters_ReplaceGreatMarshDailyEncounters(fieldSystem, safariGameActive, nationalDexObtained, encounterTable);

            encounterSuccess = TryGenerateGrassEncounter_WithRadar(fieldSystem, firstPartyMon, battleParams, encounterData, encounterTable, &encounterFieldParams, &radarData);
        } else {
            battleParams->trainerIDs[BATTLER_PLAYER_2] = SystemVars_GetPartnerTrainerID(SaveData_GetVarsFlags(fieldSystem->saveData));
            Trainer_Encounter(battleParams, fieldSystem->saveData, HEAP_ID_FIELD2);
            encounterSuccess = TryGenerateGrassEncounter_DoubleBattle(fieldSystem, firstPartyMon, battleParams, encounterTable, &encounterFieldParams);
        }
    } else if (encounterType == ENCOUNTER_TYPE_SURF) {
        for (int i = 0; i < MAX_WATER_ENCOUNTERS; i++) {
            encounterTable[i].species = encounterData->surfEncounters.encounters[i].species;
            encounterTable[i].maxLevel = encounterData->surfEncounters.encounters[i].maxLevel;
            encounterTable[i].minLevel = encounterData->surfEncounters.encounters[i].minLevel;
        }

        encounterSuccess = TryGenerateSurfEncounter(fieldSystem, firstPartyMon, battleParams, encounterTable, &encounterFieldParams);
    } else {
        GF_ASSERT(FALSE);
        return FALSE;
    }

    if (encounterSuccess) {
        Encounter_StartVsWild(fieldSystem, param1, battleParams);
    } else {
        GF_ASSERT(FALSE);
    }

    fieldSystem->unk74 = 0;
    return TRUE;
}
