#include "catching_show.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/species.h"
#include "generated/pal_park_land_area.h"
#include "generated/trainer_score_events.h"

#include "field/field_system.h"
#include "savedata/save_table.h"

#include "field_battle_data_transfer.h"
#include "game_records.h"
#include "heap.h"
#include "inlines.h"
#include "map_tile_behavior.h"
#include "narc.h"
#include "pal_park_transfers.h"
#include "pokemon.h"
#include "rtc.h"
#include "terrain_collision_manager.h"

#define PAL_PARK_AREA_NONE     0
#define POINTS_LOST_PER_SECOND 2
#define WEIGHT_NO_ENCOUNTER    20
#define DISTINCT_TYPE_BONUS    50
#define DIFFERENT_TYPE_BONUS   200
#define MAX_TIME_SECONDS       1000

typedef struct CatchingShowPokemon {
    u16 species;
    u8 area;
    u8 rarity;
    u16 catchingPoints;
    u8 type1;
    u8 type2;
} CatchingShowPokemon;

typedef struct CatchingShow {
    CatchingShowPokemon pokemon[CATCHING_SHOW_MONS];
    u8 caughtMonsOrder[CATCHING_SHOW_MONS];
    int steps;
    int currentEncounterIndex;
    s64 startTime;
    int timePoints;
} CatchingShow;

void InitSpeciesData(FieldSystem *fieldSystem, CatchingShow *catchingShow);
int CatchingShow_NumMonsCaptured(CatchingShow *catchingShow);
void CatchingShow_ResetStepCount(CatchingShow *catchingShow);
BOOL IsStepCountZero(CatchingShow *catchingShow);
BOOL TryStartEncounter(FieldSystem *fieldSystem, CatchingShow *catchingShow, int playerX, int playerY);
FieldBattleDTO *FieldSystem_SetupCatchingShowEncounter(FieldSystem *fieldSystem, CatchingShow *catchingShow);
void UpdateBattleResultInternal(FieldSystem *fieldSystem, FieldBattleDTO *dto, CatchingShow *catchingShow);
u32 CalcCatchingPoints(CatchingShow *catchingShow);
u32 CalculateTypePoints(CatchingShow *catchingShow);
u32 GetTimePoints(CatchingShow *catchingShow);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern CatchingShow sCatchingShow __asm__("dp_plat_catching_show_sCatchingShow");
#else
extern CatchingShow sCatchingShow;
#endif

void CatchingShow_Start(FieldSystem *fieldSystem);

void CatchingShow_End(FieldSystem *fieldSystem);

BOOL CatchingShow_CheckWildEncounter(FieldSystem *fieldSystem, int playerX, int playerY)
{
    if (IsStepCountZero(&sCatchingShow) == TRUE) {
        return TryStartEncounter(fieldSystem, &sCatchingShow, playerX, playerY);
    }
    return FALSE;
}

FieldBattleDTO *CatchingShow_GetBattleDataTransfer(FieldSystem *fieldSystem)
{
    return FieldSystem_SetupCatchingShowEncounter(fieldSystem, &sCatchingShow);
}

void FieldSystem_UpdateCatchingShowResult(FieldSystem *fieldSystem, FieldBattleDTO *dto)
{
    UpdateBattleResultInternal(fieldSystem, dto, &sCatchingShow);
}

int FieldSystem_GetParkBallCount(FieldSystem *fieldSystem)
{
    return CATCHING_SHOW_MONS - CatchingShow_NumMonsCaptured(&sCatchingShow);
}

int CatchingShow_CalcCatchingPoints(FieldSystem *fieldSystem)
{
    return CalcCatchingPoints(&sCatchingShow);
}

int CatchingShow_GetTimePoints(FieldSystem *fieldSystem)
{
    return GetTimePoints(&sCatchingShow);
}

int CatchingShow_GetTypePoints(FieldSystem *fieldSystem)
{
    return CalculateTypePoints(&sCatchingShow);
}

void BufferSpeciesData(u32 species, SpeciesPalPark *speciesData)
{
    GF_ASSERT(species != SPECIES_NONE && species <= NATIONAL_DEX_COUNT);

    int speciesOffset = (species - 1) * sizeof(SpeciesPalPark);

    NARC_ReadFromMemberByIndexPair(speciesData, NARC_INDEX_ARC__PPARK, 0, speciesOffset, sizeof(SpeciesPalPark));
}

void InitSpeciesData(FieldSystem *fieldSystem, CatchingShow *catchingShow)
{
    SpeciesPalPark speciesData;
    u16 species;
    MigratedPokemon *transferData = SaveData_GetPalParkTransfer(fieldSystem->saveData);
    Pokemon *mon = Pokemon_New(HEAP_ID_FIELD1);

    for (int i = 0; i < CATCHING_SHOW_MONS; i++) {
        catchingShow->caughtMonsOrder[i] = 0;
        MigratedPokemon_ConvertToPokemon(transferData, i, mon);

        species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);

        catchingShow->pokemon[i].species = species;
        BufferSpeciesData(species, &speciesData);

        if (speciesData.landArea != 0) {
            catchingShow->pokemon[i].area = speciesData.landArea;
        } else {
            catchingShow->pokemon[i].area = PAL_PARK_AREA_LAND_END - 1 + speciesData.waterArea;
        }

        catchingShow->pokemon[i].rarity = speciesData.rarity;
        catchingShow->pokemon[i].catchingPoints = speciesData.catchingPoints;
        catchingShow->pokemon[i].type1 = Pokemon_GetValue(mon, 0xb0, NULL);
        catchingShow->pokemon[i].type2 = Pokemon_GetValue(mon, 0xb1, NULL);
    }

    Heap_Free(mon);
}

int CatchingShow_NumMonsCaptured(CatchingShow *catchingShow)
{
    int i;
    int numMonsCaptured = 0;

    for (i = 0; i < CATCHING_SHOW_MONS; i++) {
        if (catchingShow->caughtMonsOrder[i] != 0) {
            numMonsCaptured++;
        }
    }

    return numMonsCaptured;
}

void CatchingShow_ResetStepCount(CatchingShow *catchingShow)
{
    catchingShow->steps = LCRNG_RandMod(10) + 5;
}

BOOL IsStepCountZero(CatchingShow *catchingShow)
{
    if (--catchingShow->steps == 0) {
        CatchingShow_ResetStepCount(catchingShow);
        return TRUE;
    }

    return FALSE;
}

int GetEncounterArea(FieldSystem *fieldSystem, int playerX, int playerY)
{
    u16 tileBehavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, playerX, playerY);
    int quadrant = (playerX < 32) ? 0 : 1;
    quadrant += (playerY < 32) ? 0 : 2;

    if (TileBehavior_IsTallGrass(tileBehavior)) {
        return PAL_PARK_AREA_LAND_NORTH_WEST + quadrant;
    } else if (TileBehavior_IsSurfable(tileBehavior)) {
        return PAL_PARK_AREA_LAND_END + quadrant;
    }

    return PAL_PARK_AREA_NONE;
}

BOOL TryStartEncounter(FieldSystem *fieldSystem, CatchingShow *catchingShow, int playerX, int playerY)
{
    int i;
    int encounterChance, totalRarity = 0;
    int area = GetEncounterArea(fieldSystem, playerX, playerY);

    if (area == PAL_PARK_AREA_NONE) {
        return FALSE;
    }

    // Each uncaught Pokemon has an encounter
    // chance weight based on its species.
    // Compute the total weight for the current
    // area. If it's zero, bail.
    for (i = 0; i < CATCHING_SHOW_MONS; i++) {
        if (catchingShow->caughtMonsOrder[i] == 0 && catchingShow->pokemon[i].area == area) {
            totalRarity += catchingShow->pokemon[i].rarity;
        }
    }

    if (totalRarity == 0) {
        return FALSE;
    }

    // Prepend an extra bucket of weight 20
    // for a no-encounter roll.
    encounterChance = LCRNG_RandMod(totalRarity + WEIGHT_NO_ENCOUNTER);

    if (encounterChance < WEIGHT_NO_ENCOUNTER) {
        return FALSE;
    }

    encounterChance -= WEIGHT_NO_ENCOUNTER;

    // Using the random number generated,
    // select the bucket to serve as the
    // encounter.
    for (i = 0; i < CATCHING_SHOW_MONS; i++) {
        if (catchingShow->caughtMonsOrder[i] == 0 && catchingShow->pokemon[i].area == area) {
            if (encounterChance < catchingShow->pokemon[i].rarity) {
                catchingShow->currentEncounterIndex = i;
                return TRUE;
            } else {
                encounterChance -= catchingShow->pokemon[i].rarity;
            }
        }
    }

    // In theory, this is unreachable.
    GF_ASSERT(FALSE);
    return FALSE;
}

void UpdateBattleResultInternal(FieldSystem *fieldSystem, FieldBattleDTO *dto, CatchingShow *catchingShow)
{
    switch (dto->resultMask) {
    case BATTLE_RESULT_CAPTURED_MON:
        catchingShow->caughtMonsOrder[catchingShow->currentEncounterIndex] = CatchingShow_NumMonsCaptured(catchingShow) + 1;
        break;
    case BATTLE_RESULT_PLAYER_FLED:
        break;
    default:
        GF_ASSERT(FALSE);
    }
}

FieldBattleDTO *FieldSystem_SetupCatchingShowEncounter(FieldSystem *fieldSystem, CatchingShow *catchingShow)
{
    Pokemon *mon = Pokemon_New(HEAP_ID_FIELD3);
    MigratedPokemon *transferData = SaveData_GetPalParkTransfer(fieldSystem->saveData);
    FieldBattleDTO *dto = FieldBattleDTO_NewPalPark(HEAP_ID_FIELD2, FieldSystem_GetParkBallCount(fieldSystem));

    FieldBattleDTO_Init(dto, fieldSystem);
    MigratedPokemon_ConvertToPokemon(transferData, catchingShow->currentEncounterIndex, mon);
    FieldBattleDTO_AddPokemonToBattler(dto, mon, BATTLER_ENEMY_1);
    Heap_Free(mon);

    return dto;
}

u32 CalcCatchingPoints(CatchingShow *catchingShow)
{
    int i, totalCatchingPoints = 0;

    for (i = 0; i < CATCHING_SHOW_MONS; i++) {
        totalCatchingPoints += catchingShow->pokemon[i].catchingPoints;
    }

    return totalCatchingPoints;
}

u32 CalculateTypePoints(CatchingShow *catchingShow)
{
    int i, j;
    int prevMonType1, prevMonType2, currMonType1, currMonType2;
    u32 distinctTypeTracker = 0, totalTypePoints = 0;

    // This score is calculated in two phases
    // Phase 1: +200 points each time you don't
    // catch two Pokemon sharing a type in a row.
    // Maximum 1000 points.
    for (i = 1; i < CATCHING_SHOW_MONS + 1; i++) {
        for (j = 0; j < CATCHING_SHOW_MONS; j++) {
            if (catchingShow->caughtMonsOrder[j] == i) {
                currMonType1 = catchingShow->pokemon[j].type1;
                currMonType2 = catchingShow->pokemon[j].type2;

                if (i != 1
                    && prevMonType1 != currMonType1
                    && prevMonType1 != currMonType2
                    && prevMonType2 != currMonType1
                    && prevMonType2 != currMonType2) {
                    totalTypePoints += DIFFERENT_TYPE_BONUS;
                }

                prevMonType1 = currMonType1;
                prevMonType2 = currMonType2;
                distinctTypeTracker |= (1 << prevMonType1);
                distinctTypeTracker |= (1 << prevMonType2);

                break;
            }
        }
    }

    // Phase 2: +50 points for each unique
    // type caught. Maximum 600 points.
    while (distinctTypeTracker != 0) {
        if (distinctTypeTracker & 1) {
            totalTypePoints += DISTINCT_TYPE_BONUS;
        }
        distinctTypeTracker >>= 1;
    }

    return totalTypePoints;
}

u32 GetTimePoints(CatchingShow *catchingShow)
{
    return catchingShow->timePoints;
}
