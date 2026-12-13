#include "overlay006/wild_encounters.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/forms.h"
#include "constants/heap.h"
#include "constants/overworld_weather.h"
#include "constants/species.h"
#include "generated/abilities.h"
#include "generated/gender_ratios.h"
#include "generated/genders.h"
#include "generated/items.h"
#include "generated/species_data_params.h"

#include "struct_defs/special_encounter.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/honey_tree.h"
#include "overlay006/dual_slot_encounters.h"
#include "overlay006/feebas_fishing.h"
#include "overlay006/great_marsh_daily_encounters.h"
#include "overlay006/special_dates.h"
#include "overlay006/swarm.h"
#include "overlay006/wild_encounters.h"

#include "encounter.h"
#include "field_battle_data_transfer.h"
#include "field_overworld_state.h"
#include "field_system.h"
#include "field_task.h"
#include "heap.h"
#include "inlines.h"
#include "map_header.h"
#include "map_header_data.h"
#include "map_tile_behavior.h"
#include "math_util.h"
#include "narc.h"
#include "party.h"
#include "player_avatar.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokeradar.h"
#include "roaming_pokemon.h"
#include "rtc.h"
#include "save_player.h"
#include "special_encounter.h"
#include "system_flags.h"
#include "system_vars.h"
#include "terrain_collision_manager.h"
#include "trainer_data.h"
#include "trainer_info.h"
#include "unk_02054884.h"
#include "unk_020559DC.h"
#include "vars_flags.h"

typedef struct RadarEncounterData {
    int shakeType;
    BOOL preserveChain;
    BOOL isShiny;
    BOOL isRadarEncounter;
} RadarEncounterData;

typedef struct EncounterSlot {
    int species;
    u16 maxLevel;
    u16 minLevel;
} EncounterSlot;

typedef struct WildEncounters_FieldParams {
    u32 trainerID;
    BOOL repelActive;
    BOOL ignoreAbilityBlock; // skips the check for Intimidate/Keen Eye blocking low level encounters
    u8 firstBattlerLevel;
    u8 isFirstMonEgg;
    u8 firstMonAbility;
    u8 encounterRatesForms[2]; // from encounterData. Only used for Shellos/Gastrodon
    u8 unownTableID;
} WildEncounters_FieldParams;

typedef struct UnownFormsGroup {
    int numberForms;
    const u8 *forms;
} UnownFormsGroup;

BOOL ShouldGetRandomEncounter(FieldSystem *fieldSystem, const u32 encounterRate, const u8 tileBehavior);
u8 GetTileEncounterRateAndType(FieldSystem *fieldSystem, u8 tileBehavior, u8 *encounterType);
BOOL GracePeriodStepsUsed(FieldSystem *fieldSystem, u32 param1);
BOOL CheckEncounterRateSuccess(FieldSystem *fieldSystem, u32 encounterRate);
BOOL TryGetSlotForTypeMatchAbility(Pokemon *unused, const WildEncounters_FieldParams *encParams, const EncounterSlot *encTable, const u8 maxEncounters, const u8 type, const u8 ability, u8 *encSlot);
BOOL FirstMonAbilityPreventsEncounter(const WildEncounters_FieldParams *encParams, Pokemon *firstMon, const u8 wildLevel);
int GetGrassEncounterRate(FieldSystem *fieldSystem);
int GetSurfEncounterRate(FieldSystem *fieldSystem);
int GetFishingEncounterRate(FieldSystem *fieldSystem, const int rodType);
BOOL TryGenerateGrassEncounter_WithRadar(FieldSystem *fieldSystem, Pokemon *firstMon, FieldBattleDTO *battleParams, WildEncounters *encounterData, EncounterSlot *encounterTable, const WildEncounters_FieldParams *fieldParams, const RadarEncounterData *radarData);
BOOL TryGenerateGrassEncounter_DoubleBattle(FieldSystem *fieldSystem, Pokemon *firstMon, FieldBattleDTO *battleParams, EncounterSlot *encounterTable, const WildEncounters_FieldParams *fieldParams);
BOOL TryGenerateSurfEncounter(FieldSystem *fieldSystem, Pokemon *param1, FieldBattleDTO *param2, EncounterSlot *param3, const WildEncounters_FieldParams *param4);
BOOL TryGenerateFishingEncounter(FieldSystem *fieldSystem, Pokemon *param1, FieldBattleDTO *param2, EncounterSlot *param3, const WildEncounters_FieldParams *param4, const int param5);
BOOL TryGenerateWildMon(Pokemon *firstPartyMon, const int fishingRodType, const WildEncounters_FieldParams *fieldParams, const EncounterSlot *encounterTable, const u8 encounterType, const int param5, FieldBattleDTO *param6);
BOOL CreateWildMon_FromRadarNoChain(FieldSystem *fieldSystem, Pokemon *param1, const WildEncounters_FieldParams *param2, const EncounterSlot *param3, const int param4, FieldBattleDTO *param5, const int param6, const int param7);
BOOL CreateWildMon_FromRadarKeepChain(const int species, const int level, const int partyDest, const BOOL isShiny, const u32 trainerId, const WildEncounters_FieldParams *fieldParams, Pokemon *mon, FieldBattleDTO *battleParams);
u8 ModifyEncounterRateWithFieldParams(const BOOL isFishingEncounter, const u8 encounterRate, const WildEncounters_FieldParams *fieldParams, const u32 weatherEffect, Pokemon *unused);
void CreateWildSingleBattle(FieldSystem *fieldSystem, const BOOL param1, FieldBattleDTO **param2);
void WildEncounters_ReplaceGreatMarshDailyEncounters(FieldSystem *fieldSystem, const BOOL safariGameActive, const BOOL param2, EncounterSlot *encTable);
BOOL RepelPreventsEncounter(const u8 param0, const WildEncounters_FieldParams *param1);
void AddRoamerToEnemyParty(const u32 param0, Roamer *param1, FieldBattleDTO *param2);
BOOL TryEncounterRoamer(FieldSystem *fieldSystem, Roamer **param1);
BOOL AddWildMonToParty(const int partySlot, const WildEncounters_FieldParams *fieldParams, Pokemon *mon, FieldBattleDTO *battleParams);
u8 TryFindHigherLevelSlot(const EncounterSlot *encounterTable, const WildEncounters_FieldParams *fieldParams, const u8 encounterSlot);
void InitEncounterFieldParams(FieldSystem *fieldSystem, Pokemon *firstPartyMon, WildEncounters *encounterData, WildEncounters_FieldParams *param3);
void ModifyEncounterRateWithHeldItem(Pokemon *param0, u8 *param1);
void ModifyEncounterRateWithFlute(FieldSystem *fieldSystem, u8 *param1);

extern const u8 UnownMostForms[20];

extern const u8 UnownOnlyF[1];

extern const u8 UnownOnlyR[1];

extern const u8 UnownOnlyI[1];

extern const u8 UnownOnlyN[1];

extern const u8 UnownOnlyE[1];

extern const u8 UnownOnlyD[1];

extern const u8 UnownOnlyExcQue[2];

// The first group is used for the "dead-end" rooms in Solaceon ruins. The last group is used for the secret room reached via the Maniac Tunnel after seeing 26 Unown forms.
// The middle groups are used in sequence for the "correct path" main rooms in Solaceon ruins, in the order F-R-I-E-N-D.
extern const UnownFormsGroup WildEncounters_UnownTables[8];

// Default encounters are morning. They get replaced by this if it is not morning.
void WildEncounters_ReplaceTimedEncounters(const WildEncounters *encounterData, int *timedSlot1, int *timedSlot2);

void WildEncounters_ReplaceSwarmEncounters(FieldSystem *fieldSystem, const WildEncounters *encounterData, int *radarSlot1, int *radarSlot2);

void WildEncounters_ReplaceTrophyGardenEncounters(FieldSystem *fieldSystem, const BOOL nationalDexObtained, int *trophySlot1, int *trophySlot2);

BOOL WildEncounters_TryWildEncounter(FieldSystem *fieldSystem);

BOOL WildEncounters_TryFishingEncounter(FieldSystem *fieldSystem, enum EncounterFishingRodType fishingRodType, FieldBattleDTO **battleParams)
{
    EncounterSlot encounterTable[MAX_GRASS_ENCOUNTERS];

    u8 encounterRate = GetFishingEncounterRate(fieldSystem, fishingRodType);

    if (encounterRate == 0) {
        return FALSE;
    }

    Party *party = SaveData_GetParty(fieldSystem->saveData);
    Pokemon *firstPartyMon = Party_GetPokemonBySlotIndex(party, 0);
    WildEncounters_FieldParams encounterFieldParams;
    InitEncounterFieldParams(fieldSystem, firstPartyMon, NULL, &encounterFieldParams);
    encounterRate = ModifyEncounterRateWithFieldParams(TRUE, encounterRate, &encounterFieldParams, FieldOverworldState_GetWeather(SaveData_GetFieldOverworldState(fieldSystem->saveData)), firstPartyMon);

    if (LCRNG_RandMod(100) >= encounterRate) {
        return FALSE;
    }

    BOOL safariGameActive = SystemFlag_CheckSafariGameActive(SaveData_GetVarsFlags(fieldSystem->saveData));

    CreateWildSingleBattle(fieldSystem, safariGameActive, battleParams);

    FieldBattleDTO_Init(*battleParams, fieldSystem);
    FieldBattleDTO_SetWaterTerrain(*battleParams);

    if (MapHeader_HasFeebasTiles(fieldSystem->location->mapHeaderID) && PlayerAvatar_IsFacingFeebasTile(fieldSystem)) {
        int species;
        u8 maxLevel, minLevel;

        LoadFeebasLevelRange(&maxLevel, &minLevel); // 10-20
        LoadFeebasFromNARC(&species);

        for (u8 i = 0; i < MAX_WATER_ENCOUNTERS; i++) { // guaranteed to find Feebas if the above checks pass.
            encounterTable[i].species = species;
            encounterTable[i].maxLevel = maxLevel;
            encounterTable[i].minLevel = minLevel;
        }
    } else {
        WaterEncounter *fishingEncounters;
        WildEncounters *encounterData = MapHeaderData_GetWildEncounters(fieldSystem);

        switch (fishingRodType) {
        case FISHING_TYPE_OLD_ROD:
            fishingEncounters = encounterData->oldRodEncounters.encounters;
            break;
        case FISHING_TYPE_GOOD_ROD:
            fishingEncounters = encounterData->goodRodEncounters.encounters;
            break;
        case FISHING_TYPE_SUPER_ROD:
            fishingEncounters = encounterData->superRodEncounters.encounters;
            break;
        }

        for (u8 i = 0; i < MAX_WATER_ENCOUNTERS; i++) {
            encounterTable[i].species = fishingEncounters[i].species;
            encounterTable[i].maxLevel = fishingEncounters[i].maxLevel;
            encounterTable[i].minLevel = fishingEncounters[i].minLevel;
        }
    }

    if (!TryGenerateFishingEncounter(fieldSystem, firstPartyMon, *battleParams, encounterTable, &encounterFieldParams, fishingRodType)) {
        return FALSE;
    }

    return TRUE;
}

// Same as WildEncounters_TryWildEncounter except it always generates an encounter if they exist
BOOL WildEncounters_TrySweetScentEncounter(FieldSystem *fieldSystem, FieldTask *param1);

// seemingly the same as TryGrassEncounter, but doesn't check Surf tables because it's always a grass tile
BOOL WildEncounters_TryMudEncounter(FieldSystem *fieldSystem, FieldBattleDTO **battleParams);

// If using radar, adds radar encounters to table and tries to preserve the chain
BOOL TryGenerateGrassEncounter_WithRadar(FieldSystem *fieldSystem, Pokemon *firstPartyMon, FieldBattleDTO *battleParams, WildEncounters *encounterData, EncounterSlot *encounterTable, const WildEncounters_FieldParams *encounterFieldParams, const RadarEncounterData *radarData);

BOOL TryGenerateGrassEncounter_DoubleBattle(FieldSystem *fieldSystem, Pokemon *firstPartyMon, FieldBattleDTO *battleParams, EncounterSlot *encounterTable, const WildEncounters_FieldParams *fieldParams);

BOOL TryGenerateSurfEncounter(FieldSystem *fieldSystem, Pokemon *param1, FieldBattleDTO *param2, EncounterSlot *param3, const WildEncounters_FieldParams *param4);

BOOL TryGenerateFishingEncounter(FieldSystem *fieldSystem, Pokemon *param1, FieldBattleDTO *param2, EncounterSlot *param3, const WildEncounters_FieldParams *param4, const int fishingRodType);

BOOL ShouldGetRandomEncounter(FieldSystem *fieldSystem, const u32 encounterRate, const u8 tileBehavior);

// Returns encounter rate. Assigns encounter type to third parameter.
u8 GetTileEncounterRateAndType(FieldSystem *fieldSystem, u8 tileBehavior, u8 *encounterType);

// Suppresses the first few encounter attempts after each map transition or wild battle.
BOOL GracePeriodStepsUsed(FieldSystem *fieldSystem, u32 encounterRate);

BOOL CheckEncounterRateSuccess(FieldSystem *fieldSystem, u32 encounterRate);

u8 GetGroundEncounterSlot(void);

u8 GetWaterEncounterSlot(void);

u8 GetRodEncounterSlot(const int fishingRodType);

void ModifyEncounterRateWithHeldItem(Pokemon *mon, u8 *encounterRate);

void ModifyEncounterRateWithFlute(FieldSystem *fieldSystem, u8 *encounterRate);

// checks Synchronize, returns a random nature otherwise.
u8 GetNatureForWildMon(Pokemon *firstMon, const WildEncounters_FieldParams *encounterFieldParams);

// Only used for Surf and Fishing. Grass mons have their level distributions spread across multiple slots instead of min/maxLevel.
u8 GetWildMonLevel(const EncounterSlot *slot, const WildEncounters_FieldParams *encounterFieldParams);

// Creates a mon with a personality that will make it shiny, and complies with Cute Charm/Synchronize.
// It only has to check one or the other, not both, because only one ability can be in effect at a time.
void CreateWildMonShinyWithGenderOrNature(const u16 species, const u8 level, const int partySlot, const u32 param3, const WildEncounters_FieldParams *encounterFieldParams, Pokemon *firstPartyMon, FieldBattleDTO *battleParams);

void CreateWildMon(u16 species, u8 level, const int partyDest, const WildEncounters_FieldParams *encounterFieldParams, Pokemon *firstPartyMon, FieldBattleDTO *battleParams);

BOOL TryGenerateWildMon(Pokemon *firstPartyMon, const int fishingRodType, const WildEncounters_FieldParams *encounterFieldParams, const EncounterSlot *encounterTable, const u8 encounterType, const int partyDest, FieldBattleDTO *battleParams);

// Forced to be the species of the chain.
BOOL CreateWildMon_FromRadarKeepChain(const int species, const int level, const int partyDest, const BOOL isShiny, const u32 trainerId, const WildEncounters_FieldParams *encounterFieldParams, Pokemon *mon, FieldBattleDTO *battleParams);

// Generates new encounter slot, so may or may not break the chain.
BOOL CreateWildMon_FromRadarNoChain(FieldSystem *fieldSystem, Pokemon *mon, const WildEncounters_FieldParams *encounterFieldParams, const EncounterSlot *encounterTable, const int partyDest, FieldBattleDTO *battleParams, const int species, const int level);

void CreateWildMon_HoneyTree(FieldSystem *fieldSystem, FieldBattleDTO *battleParams);

void CreateWildMon_Scripted(FieldSystem *fieldSystem, u16 species, u8 level, FieldBattleDTO *battleParams);

BOOL WildEncounters_TileHasEncounterRate(FieldSystem *fieldSystem, u8 tileBehavior);

int GetGrassEncounterRate(FieldSystem *fieldSystem);

int GetSurfEncounterRate(FieldSystem *fieldSystem);

int GetFishingEncounterRate(FieldSystem *fieldSystem, const int fishingRodType);

// assigns to encounterSlot the index of a slot in encounterTable that contains a mon of type.
BOOL ForceMatchingTypeEncounterSlot(const EncounterSlot *encounterTable, const u8 maxEncounters, const u8 type, u8 *encounterSlot);

// 50% chance to force encounterSlot to correspond to a mon of type if one exists and the lead mon has ability
BOOL TryGetSlotForTypeMatchAbility(Pokemon *unused, const WildEncounters_FieldParams *encounterFieldParams, const EncounterSlot *encounterTable, const u8 maxEncounters, const u8 type, const u8 ability, u8 *encounterSlot);

u8 ModifyEncounterRateWithFieldParams(const BOOL isFishingEncounter, const u8 encounterRate, const WildEncounters_FieldParams *encounterFieldParams, const u32 weatherEffect, Pokemon *unused);

BOOL FirstMonAbilityPreventsEncounter(const WildEncounters_FieldParams *encounterFieldParams, Pokemon *firstMon, const u8 wildLevel);

void CreateWildSingleBattle(FieldSystem *fieldSystem, const BOOL safariGameActive, FieldBattleDTO **battleParams);

void WildEncounters_ReplaceGreatMarshDailyEncounters(FieldSystem *fieldSystem, const BOOL safariGameActive, const BOOL nationalDexObtained, EncounterSlot *encTable);

BOOL RepelPreventsEncounter(const u8 wildLevel, const WildEncounters_FieldParams *encounterFieldParams);

void AddRoamerToEnemyParty(const u32 trainerID, Roamer *roamer, FieldBattleDTO *battle);

// 50% chance to encounter a roamer if there is one on the current map.
// If there are multiple on the same map, picks one randomly.
BOOL TryEncounterRoamer(FieldSystem *fieldSystem, Roamer **encounteredRoamer);

BOOL AddWildMonToParty(const int partySlot, const WildEncounters_FieldParams *encounterFieldParams, Pokemon *mon, FieldBattleDTO *battleParams);

u8 TryFindHigherLevelSlot(const EncounterSlot *encounterTable, const WildEncounters_FieldParams *encounterFieldParams, const u8 encounterSlot);

void InitEncounterFieldParams(FieldSystem *fieldSystem, Pokemon *firstPartyMon, WildEncounters *encounterData, WildEncounters_FieldParams *encounterFieldParams);
