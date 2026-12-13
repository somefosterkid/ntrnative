#include "special_encounter.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/radar_chain_records.h"
#include "struct_defs/special_encounter.h"

#include "math_util.h"
#include "roaming_pokemon.h"
#include "savedata.h"

int SpecialEncounter_SaveSize(void);

void SpecialEncounter_Init(SpecialEncounter *specialEncounter);

void SpecialEncounter_SetMixedRecordDailies(SpecialEncounter *speEnc, const u32 mixedRecord);

u32 SpecialEncounter_GetDailyMon(SpecialEncounter *speEnc, const u8 dailyType);

RadarChainRecords *SpecialEncounter_GetRadarChainRecords(SpecialEncounter *speEnc);

SpecialEncounter *SaveData_GetSpecialEncounters(SaveData *saveData);

// This is exclusively used in combination with SpecialEncounter_GetHoneyTree, so they could've just been one function...
PlayerHoneyTreeStates *SpecialEncounter_GetPlayerHoneyTreeStates(SpecialEncounter *speEnc);

const int SpecialEncounter_GetLastSlatheredTreeId(PlayerHoneyTreeStates *treeDat);

void SpecialEncounter_SetLastSlatheredTreeId(const u8 treeId, PlayerHoneyTreeStates *treeDat);

// Inconsistency: Roamers have bounds checking on the IDs used, but Honey Trees don't
HoneyTree *SpecialEncounter_GetHoneyTree(const u8 treeId, PlayerHoneyTreeStates *treeDat);

// These are minute timers. They start at 24 hours'worth of minutes
void SpecialEncounter_DecrementHoneyTreeTimers(SaveData *saveData, const int decrement);

void SpecialEncounter_EnableSwarms(SaveData *saveData);

u8 SpecialEncounter_IsSwarmEnabled(SpecialEncounter *speEnc);

void SpecialEncounter_UpdateRecentRoutes(SpecialEncounter *speEnc, const int newMap);

int SpecialEncounter_GetPlayerPreviousMap(SpecialEncounter *speEnc);

u8 SpecialEncounter_GetRoamerRouteIndex(SpecialEncounter *speEnc, const u8 roamerId);

void SpecialEncounter_SetRoamerRouteIndex(SpecialEncounter *speEnc, const u8 roamerId, const u8 routeIndex);

u8 SpecialEncounter_IsRoamerActive(SpecialEncounter *speEnc, const u8 slot);

void SpecialEncounter_ZeroRoamerData(Roamer **roamer);

Roamer *SpecialEncounter_GetRoamer(SpecialEncounter *speEnc, const u8 slot);

u32 Roamer_GetData(const Roamer *roamer, const u8 dataType);

void Roamer_SetData(Roamer *roamer, const u8 dataType, const u32 data);

u8 *SpecialEncounter_GetRadarCharge(SpecialEncounter *speEnc);

u8 *SpecialEncounter_GetRepelSteps(SpecialEncounter *speEnc);

BOOL SpecialEncounter_RepelStepsEmpty(SpecialEncounter *speEnc);

void SpecialEncounter_SetFluteFactor(SpecialEncounter *speEnc, const u8 flute);

u8 SpecialEncounter_GetFluteFactor(SpecialEncounter *speEnc);

void SpecialEncounter_GetTrophyGardenMons(SaveData *saveData, u16 *slot1, u16 *slot2);

// Assigns slot1 mon to slot2 and newMon to slot1
void TrophyGarden_ShiftSlotsForNewMon(SaveData *saveData, const u16 newMon);


void SpecialEncounter_Init(SpecialEncounter *specialEncounter)
{
    memset(specialEncounter, 0, sizeof(SpecialEncounter));

    specialEncounter->marshDaily = MTRNG_Next();
    specialEncounter->swarmDaily = MTRNG_Next();
    specialEncounter->trophyGarden.unused = 0;
    specialEncounter->trophyGarden.slot1 = TROPHY_GARDEN_SLOT_NONE;
    specialEncounter->trophyGarden.slot2 = TROPHY_GARDEN_SLOT_NONE;

    int i;
    PlayerHoneyTreeStates *v1 = &(specialEncounter->treeStates);

    v1->lastSlatheredTree = NUM_HONEY_TREES;

    for (i = 0; i < NUM_HONEY_TREES; i++) {
        v1->honeyTrees[i].minutesRemaining = 0;
        v1->honeyTrees[i].encounterSlot = 0;
        v1->honeyTrees[i].encounterTableIndex = 0;
        v1->honeyTrees[i].encounterGroup = 0;
        v1->honeyTrees[i].numShakes = 0;
    }

    specialEncounter->swarmEnabled = 0;
    specialEncounter->repelSteps = 0;
    specialEncounter->radarCharge = 0;
    specialEncounter->fluteFactor = FLUTE_FACTOR_NONE;
}

void SpecialEncounter_EnableSwarms(SaveData *saveData);


Roamer *SpecialEncounter_GetRoamer(SpecialEncounter *speEnc, const u8 slot);


u8 *SpecialEncounter_GetRepelSteps(SpecialEncounter *speEnc);


void SpecialEncounter_SetFluteFactor(SpecialEncounter *speEnc, const u8 flute);

