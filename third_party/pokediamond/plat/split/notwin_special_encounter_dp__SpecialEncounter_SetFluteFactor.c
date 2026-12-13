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


void SpecialEncounter_Init(SpecialEncounter *specialEncounter);

void SpecialEncounter_EnableSwarms(SaveData *saveData);


Roamer *SpecialEncounter_GetRoamer(SpecialEncounter *speEnc, const u8 slot);


u8 *SpecialEncounter_GetRepelSteps(SpecialEncounter *speEnc);


void SpecialEncounter_SetFluteFactor(SpecialEncounter *speEnc, const u8 flute)
{
    GF_ASSERT((flute == FLUTE_FACTOR_USED_BLACK) || (flute == FLUTE_FACTOR_USED_WHITE) || (flute == FLUTE_FACTOR_NONE));
    speEnc->fluteFactor = flute;
}

