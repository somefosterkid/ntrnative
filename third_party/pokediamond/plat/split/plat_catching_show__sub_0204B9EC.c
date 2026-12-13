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
#include "dpcall/GF_RTC_DateTimeToSec.h"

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
static int CatchingShow_NumMonsCaptured(CatchingShow *catchingShow);
void CatchingShow_ResetStepCount(CatchingShow *catchingShow);
static BOOL IsStepCountZero(CatchingShow *catchingShow);
static BOOL TryStartEncounter(FieldSystem *fieldSystem, CatchingShow *catchingShow, int playerX, int playerY);
static FieldBattleDTO *FieldSystem_SetupCatchingShowEncounter(FieldSystem *fieldSystem, CatchingShow *catchingShow);
static void UpdateBattleResultInternal(FieldSystem *fieldSystem, FieldBattleDTO *dto, CatchingShow *catchingShow);
static u32 CalcCatchingPoints(CatchingShow *catchingShow);
static u32 CalculateTypePoints(CatchingShow *catchingShow);
static u32 GetTimePoints(CatchingShow *catchingShow);

#if defined(SDK_PORT) || defined(NONMATCHING)
CatchingShow sCatchingShow __asm__("dp_plat_catching_show_sCatchingShow") __attribute__((weak));
#else
static CatchingShow sCatchingShow;
#endif

void CatchingShow_Start(FieldSystem *fieldSystem)
{
    MI_CpuClearFast(&sCatchingShow, sizeof sCatchingShow);
    InitSpeciesData(fieldSystem, &sCatchingShow);
    CatchingShow_ResetStepCount(&sCatchingShow);
    sCatchingShow.startTime = GF_RTC_DateTimeToSec();
}

void CatchingShow_End(FieldSystem *fieldSystem)
{
    CatchingShow *catchingShow = &sCatchingShow;
    GameRecords *records = SaveData_GetGameRecords(fieldSystem->saveData);
    s64 elapsedTime = TimeElapsed(catchingShow->startTime, GF_RTC_DateTimeToSec());

    if (elapsedTime < MAX_TIME_SECONDS) {
        catchingShow->timePoints = ((MAX_TIME_SECONDS - elapsedTime) * POINTS_LOST_PER_SECOND);
    } else {
        catchingShow->timePoints = 0;
    }

    GameRecords_IncrementTrainerScore(records, TRAINER_SCORE_EVENT_FINISHED_CATCHING_SHOW);
}

BOOL CatchingShow_CheckWildEncounter(FieldSystem *fieldSystem, int playerX, int playerY);

FieldBattleDTO *CatchingShow_GetBattleDataTransfer(FieldSystem *fieldSystem);

void FieldSystem_UpdateCatchingShowResult(FieldSystem *fieldSystem, FieldBattleDTO *dto);

int FieldSystem_GetParkBallCount(FieldSystem *fieldSystem);

int CatchingShow_CalcCatchingPoints(FieldSystem *fieldSystem);

int CatchingShow_GetTimePoints(FieldSystem *fieldSystem);

int CatchingShow_GetTypePoints(FieldSystem *fieldSystem);

void BufferSpeciesData(u32 species, SpeciesPalPark *speciesData);

void InitSpeciesData(FieldSystem *fieldSystem, CatchingShow *catchingShow);

int CatchingShow_NumMonsCaptured(CatchingShow *catchingShow);

void CatchingShow_ResetStepCount(CatchingShow *catchingShow);

BOOL IsStepCountZero(CatchingShow *catchingShow);

int GetEncounterArea(FieldSystem *fieldSystem, int playerX, int playerY);

BOOL TryStartEncounter(FieldSystem *fieldSystem, CatchingShow *catchingShow, int playerX, int playerY);

void UpdateBattleResultInternal(FieldSystem *fieldSystem, FieldBattleDTO *dto, CatchingShow *catchingShow);

FieldBattleDTO *FieldSystem_SetupCatchingShowEncounter(FieldSystem *fieldSystem, CatchingShow *catchingShow);

u32 CalcCatchingPoints(CatchingShow *catchingShow);

u32 CalculateTypePoints(CatchingShow *catchingShow);

u32 GetTimePoints(CatchingShow *catchingShow);
