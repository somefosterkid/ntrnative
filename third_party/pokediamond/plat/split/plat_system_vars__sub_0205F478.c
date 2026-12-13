#include "system_vars.h"

#include "constants/fieldmap.h"
#include "constants/savedata/vars_flags.h"
#include "generated/species.h"

#include "field_overworld_state.h"
#include "location.h"
#include "math_util.h"
#include "record_mixed_rng.h"
#include "savedata.h"
#include "system_flags.h"
#include "vars_flags.h"

BOOL TrySetVarToValue(VarsFlags *varsFlags, u16 varID, u16 value);
u16 TryGetVarValue(VarsFlags *varsFlags, u16 varID);
int GetDistributionEventMagicNumber(enum DistributionEvent eventID);
int GetHiddenLocationMagicNumber(enum HiddenLocation hiddenLocation);
void SetJubilifeLotteryTrainerID(VarsFlags *varsFlags, u32 trainerID);
BOOL SetDailyRandomLevel(VarsFlags *varsFlags, u16 level);
static u8 CalcVillaVisitorIndex(VarsFlags *varsFlags);
static void InitVillaVisitor(VarsFlags *varsFlags, u16 visitor);
static void SetRoamingCresseliaState(VarsFlags *varsFlags, u16 state);
static void SetRoamingMespritState(VarsFlags *varsFlags, u16 state);
static void SetRoamingMoltresState(VarsFlags *varsFlags, u16 state);
static void SetRoamingZapdosState(VarsFlags *varsFlags, u16 state);
static void SetRoamingArticunoState(VarsFlags *varsFlags, u16 state);

BOOL TrySetVarToValue(VarsFlags *varsFlags, u16 varID, u16 value);

u16 TryGetVarValue(VarsFlags *varsFlags, u16 varID);

BOOL SystemVars_SetPartnerTrainerID(VarsFlags *varsFlags, u16 trainerID);

u16 SystemVars_GetPartnerTrainerID(VarsFlags *varsFlags);

BOOL SystemVars_SetPlayerStarter(VarsFlags *varsFlags, u16 species);

u16 SystemVars_GetPlayerStarter(VarsFlags *varsFlags);

u16 SystemVars_GetRivalStarter(VarsFlags *varsFlags);

u16 SystemVars_GetPlayerCounterpartStarter(VarsFlags *varsFlags);

u16 SystemVars_GetSizeContestRecord(VarsFlags *varsFlags);

BOOL SystemVars_SetSizeContestRecord(VarsFlags *varsFlags, u16 value);

void SystemVars_ResetVsSeeker(VarsFlags *varsFlags);

u16 SystemVars_GetVsSeekerBattery(VarsFlags *varsFlags);

BOOL SystemVars_SetVsSeekerBattery(VarsFlags *varsFlags, u16 battery);

u16 SystemVars_GetVsSeekerStepCount(VarsFlags *varsFlags);

BOOL SystemVars_SetVsSeekerStepCount(VarsFlags *varsFlags, u16 stepCount);

extern const u16 sDistributionEventMagicNumbers[];

int GetDistributionEventMagicNumber(enum DistributionEvent eventID);

void SystemVars_SetDistributionEventMagic(VarsFlags *varsFlags, enum DistributionEvent eventID)
{
    TrySetVarToValue(varsFlags, VAR_DISTRIBUTION_EVENT_DARKRAI + eventID, GetDistributionEventMagicNumber(eventID));
}

BOOL SystemVars_CheckDistributionEvent(VarsFlags *varsFlags, enum DistributionEvent eventID)
{
    return TryGetVarValue(varsFlags, VAR_DISTRIBUTION_EVENT_DARKRAI + eventID) == GetDistributionEventMagicNumber(eventID);
}

extern const u16 sHiddenLocationMagicNumbers[];

int GetHiddenLocationMagicNumber(enum HiddenLocation hiddenLocation)
{
    GF_ASSERT(0 <= hiddenLocation && hiddenLocation < HIDDEN_LOCATION_MAX);
    return sHiddenLocationMagicNumbers[hiddenLocation];
}

void SystemVars_SetHiddenLocationMagic(VarsFlags *varsFlags, enum HiddenLocation hiddenLocation)
{
    TrySetVarToValue(varsFlags, VAR_HIDDEN_LOCATION_FULL_MOON_ISLAND + hiddenLocation, GetHiddenLocationMagicNumber(hiddenLocation));
}

void SystemVars_ClearHiddenLocation(VarsFlags *varsFlags, enum HiddenLocation hiddenLocation)
{
    TrySetVarToValue(varsFlags, VAR_HIDDEN_LOCATION_FULL_MOON_ISLAND + hiddenLocation, 0);
}

BOOL SystemVars_CheckHiddenLocation(VarsFlags *varsFlags, enum HiddenLocation hiddenLocation)
{
    return TryGetVarValue(varsFlags, VAR_HIDDEN_LOCATION_FULL_MOON_ISLAND + hiddenLocation) == GetHiddenLocationMagicNumber(hiddenLocation);
}

BOOL SystemVars_ClearAmitySquareStepCount(VarsFlags *varsFlags)
{
    return TrySetVarToValue(varsFlags, VAR_AMITY_SQUARE_STEP_COUNT, 0);
}

u16 SystemVars_GetAmitySquareStepCount(VarsFlags *varsFlags)
{
    return TryGetVarValue(varsFlags, VAR_AMITY_SQUARE_STEP_COUNT);
}

BOOL SystemVars_IncrementAmitySquareStepCount(VarsFlags *varsFlags)
{
    u16 stepCount = TryGetVarValue(varsFlags, VAR_AMITY_SQUARE_STEP_COUNT);
    if (stepCount < 10000) {
        stepCount++;
    } else {
        stepCount = 10000;
    }

    return TrySetVarToValue(varsFlags, VAR_AMITY_SQUARE_STEP_COUNT, stepCount);
}

u16 SystemVars_GetNewsPressDeadline(VarsFlags *varsFlags)
{
    return TryGetVarValue(varsFlags, VAR_NEWS_PRESS_DEADLINE);
}

BOOL SystemVars_SetNewsPressDeadline(VarsFlags *varsFlags, u16 deadlineInDays)
{
    return TrySetVarToValue(varsFlags, VAR_NEWS_PRESS_DEADLINE, deadlineInDays);
}

void SetJubilifeLotteryTrainerID(VarsFlags *varsFlags, u32 trainerID)
{
    u16 hi = HI_HALF(trainerID);
    u16 lo = LO_HALF(trainerID);
    TrySetVarToValue(varsFlags, VAR_LOTTERY_TRAINER_ID_LOW_HALF, lo);
    TrySetVarToValue(varsFlags, VAR_LOTTERY_TRAINER_ID_LOW_HALF, hi);
}

u32 SystemVars_GetJubilifeLotteryTrainerID(VarsFlags *varsFlags)
{
    u16 lo = TryGetVarValue(varsFlags, VAR_LOTTERY_TRAINER_ID_LOW_HALF);
    u16 hi = TryGetVarValue(varsFlags, VAR_LOTTERY_TRAINER_ID_HIGH_HALF);
    return HI_AND_LO(hi, lo);
}

void SystemVars_RandomizeJubilifeLotteryTrainerID(VarsFlags *varsFlags)
{
    u16 loRand = LCRNG_Next();
    u16 hiRand = LCRNG_Next();
    SetJubilifeLotteryTrainerID(varsFlags, HI_AND_LO(hiRand, loRand));
}

#define LOTTERY_LCRNG_INCREMENT 12345

void SystemVars_SynchronizeJubilifeLotteryTrainerID(SaveData *saveData, u16 unused)
{
    VarsFlags *varsFlags = SaveData_GetVarsFlags(saveData);
    u32 recordMixedRand = RecordMixedRNG_GetRand(SaveData_GetRecordMixedRNG(saveData)) * LCRNG_MULTIPLIER + LOTTERY_LCRNG_INCREMENT;
    SetJubilifeLotteryTrainerID(varsFlags, recordMixedRand);
}

u16 SystemVars_GetDailyRandomLevel(VarsFlags *varsFlags)
{
    return TryGetVarValue(varsFlags, VAR_DAILY_RANDOM_LEVEL);
}

BOOL SetDailyRandomLevel(VarsFlags *varsFlags, u16 level)
{
    return TrySetVarToValue(varsFlags, VAR_DAILY_RANDOM_LEVEL, level);
}

void SystemVars_InitDailyRandomLevel(SaveData *saveData)
{
    VarsFlags *varsFlags = SaveData_GetVarsFlags(saveData);
    u32 level = (LCRNG_Next() % 98) + 2;
    SetDailyRandomLevel(varsFlags, level);
}

u16 SystemVars_GetSpiritombCounter(VarsFlags *varsFlags)
{
    return TryGetVarValue(varsFlags, VAR_SPIRITOMB_COUNTER);
}

BOOL SystemVars_SetSpiritombCounter(VarsFlags *varsFlags, u16 value)
{
    return TrySetVarToValue(varsFlags, VAR_SPIRITOMB_COUNTER, value);
}

u16 SystemVars_GetUndergroundTalkCounter(VarsFlags *varsFlags)
{
    return TryGetVarValue(varsFlags, VAR_UNDERGROUND_TALK_COUNTER);
}

BOOL SystemVars_SetUndergroundTalkCounter(VarsFlags *varsFlags, u16 value)
{
    return TrySetVarToValue(varsFlags, VAR_UNDERGROUND_TALK_COUNTER, value);
}

u16 SystemVars_GetConsecutiveBonusRoundWins(VarsFlags *varsFlags)
{
    return TryGetVarValue(varsFlags, VAR_CONSECUTIVE_BONUS_ROUND_WINS);
}

BOOL SystemVars_SetConsecutiveBonusRoundWins(VarsFlags *varsFlags, u16 wins)
{
    return TrySetVarToValue(varsFlags, VAR_CONSECUTIVE_BONUS_ROUND_WINS, wins);
}

BOOL SystemVars_IncrementDepartmentStoreBuyCount(VarsFlags *varsFlags)
{
    u16 counter = TryGetVarValue(varsFlags, VAR_DEPARTMENT_STORE_REGULAR_COUNTER);
    if (counter < 10000) {
        counter++;
    } else {
        counter = 10000;
    }

    return TrySetVarToValue(varsFlags, VAR_DEPARTMENT_STORE_REGULAR_COUNTER, counter);
}

u16 SystemVars_GetDepartmentStoreBuyCount(VarsFlags *varsFlags)
{
    return TryGetVarValue(varsFlags, VAR_DEPARTMENT_STORE_REGULAR_COUNTER);
}

u16 SystemVars_GetUndergroundItemsGivenAway(VarsFlags *varsFlags);

BOOL SystemVars_SetUndergroundItemsGivenAway(VarsFlags *varsFlags, u16 value);

u16 SystemVars_GetUndergroundFossilsUnearthed(VarsFlags *varsFlags);

BOOL SystemVars_SetUndergroundFossilsUnearthed(VarsFlags *varsFlags, u16 value);

u16 SystemVars_GetUndergroundTrapsSet(VarsFlags *varsFlags);

BOOL SystemVars_SetUndergroundTrapsSet(VarsFlags *varsFlags, u16 value);

u16 SystemVars_GetFriendshipStepCount(VarsFlags *varsFlags);

void SystemVars_SetFriendshipStepCount(VarsFlags *varsFlags, u16 value);

void SystemVars_SetEternaGymFlowerClockState(VarsFlags *varsFlags, u16 state);

u16 SystemVars_GetEternaGymFlowerClockState(VarsFlags *varsFlags);

void SystemVars_SetTotalTurnsForLastBattle(VarsFlags *varsFlags, u16 turns);

extern const u8 sVillaVisitorPercentChances[3];

extern const u8 sNumPossibleVillaVisitors[3];

u8 CalcVillaVisitorIndex(VarsFlags *varsFlags);

void SystemVars_UpdateVillaVisitor(SaveData *saveData);

void InitVillaVisitor(VarsFlags *varsFlags, u16 visitor);

u16 SystemVars_GetBattleFactoryPrintState(VarsFlags *varsFlags);

u16 SystemVars_GetBattleHallPrintState(VarsFlags *varsFlags);

u16 SystemVars_GetBattleCastlePrintState(VarsFlags *varsFlags);

u16 SystemVars_GetBattleArcadePrintState(VarsFlags *varsFlags);

u16 SystemVars_GetBattleTowerPrintState(VarsFlags *varsFlags);

u16 SystemVars_GetDistortionWorldProgress(VarsFlags *varsFlags);

void SystemVars_SetDistortionWorldProgress(VarsFlags *varsFlags, u16 state);

u16 SystemVars_GetArceusEventState(VarsFlags *varsFlags);

void SystemVars_SetArceusEventState(VarsFlags *varsFlags, u16 state);

u16 SystemVars_GetShayminEventState(VarsFlags *varsFlags);

void SystemVars_SetShayminEventState(VarsFlags *varsFlags, u16 state);

void SetRoamingCresseliaState(VarsFlags *varsFlags, u16 state);

void SetRoamingMespritState(VarsFlags *varsFlags, u16 state);

void SetRoamingMoltresState(VarsFlags *varsFlags, u16 state);

void SetRoamingZapdosState(VarsFlags *varsFlags, u16 state);

void SetRoamingArticunoState(VarsFlags *varsFlags, u16 state);

void SystemVars_SetRoamingSpeciesState(VarsFlags *varsFlags, u16 species, u16 state);

u16 SystemVars_GetDistortionWorldCyrusApperanceState(VarsFlags *varsFlags);

void SystemVars_SetDistortionWorldCyrusApperanceState(VarsFlags *varsFlags, u16 state);

u16 SystemVars_GetWiFiFrontierCleared(VarsFlags *varsFlags);
