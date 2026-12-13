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

BOOL TrySetVarToValue(VarsFlags *varsFlags, u16 varID, u16 value)
{
    u16 *varAddress = VarsFlags_GetVarAddress(varsFlags, varID);
    if (varID < VARS_START || varID > SCRIPT_LOCAL_VARS_START) {
        GF_ASSERT(FALSE);
        return FALSE;
    }

    if (varAddress == NULL) {
        return FALSE;
    }

    *varAddress = value;
    return TRUE;
}

u16 TryGetVarValue(VarsFlags *varsFlags, u16 varID)
{
    u16 *varAddress = VarsFlags_GetVarAddress(varsFlags, varID);
    if (varAddress == NULL) {
        return 0;
    }

    return *varAddress;
}

BOOL SystemVars_SetPartnerTrainerID(VarsFlags *varsFlags, u16 trainerID)
{
    return TrySetVarToValue(varsFlags, VAR_PARTNER_TRAINER_ID, trainerID);
}

u16 SystemVars_GetPartnerTrainerID(VarsFlags *varsFlags)
{
    return TryGetVarValue(varsFlags, VAR_PARTNER_TRAINER_ID);
}

BOOL SystemVars_SetPlayerStarter(VarsFlags *varsFlags, u16 species)
{
    return TrySetVarToValue(varsFlags, VAR_PLAYER_STARTER, species);
}

u16 SystemVars_GetPlayerStarter(VarsFlags *varsFlags)
{
    return TryGetVarValue(varsFlags, VAR_PLAYER_STARTER);
}

u16 SystemVars_GetRivalStarter(VarsFlags *varsFlags)
{
    u16 rivalStarter;
    u16 playerStarter = TryGetVarValue(varsFlags, VAR_PLAYER_STARTER);

    if (playerStarter == SPECIES_TURTWIG) {
        rivalStarter = SPECIES_CHIMCHAR;
    } else if (playerStarter == SPECIES_CHIMCHAR) {
        rivalStarter = SPECIES_PIPLUP;
    } else {
        rivalStarter = SPECIES_TURTWIG;
    }

    return rivalStarter;
}

u16 SystemVars_GetPlayerCounterpartStarter(VarsFlags *varsFlags)
{
    u16 counterpartStarter;
    u16 playerStarter = TryGetVarValue(varsFlags, VAR_PLAYER_STARTER);

    if (playerStarter == SPECIES_TURTWIG) {
        counterpartStarter = SPECIES_PIPLUP;
    } else if (playerStarter == SPECIES_CHIMCHAR) {
        counterpartStarter = SPECIES_TURTWIG;
    } else {
        counterpartStarter = SPECIES_CHIMCHAR;
    }

    return counterpartStarter;
}

u16 SystemVars_GetSizeContestRecord(VarsFlags *varsFlags)
{
    return TryGetVarValue(varsFlags, VAR_SIZE_CONTEST_RECORD);
}

BOOL SystemVars_SetSizeContestRecord(VarsFlags *varsFlags, u16 value)
{
    return TrySetVarToValue(varsFlags, VAR_SIZE_CONTEST_RECORD, value);
}

void SystemVars_ResetVsSeeker(VarsFlags *varsFlags)
{
    SystemFlag_ClearVsSeekerUsed(varsFlags);
    SystemVars_SetVsSeekerStepCount(varsFlags, 0);
}

u16 SystemVars_GetVsSeekerBattery(VarsFlags *varsFlags)
{
    return TryGetVarValue(varsFlags, VAR_VS_SEEKER_BATTERY_LEVEL);
}

BOOL SystemVars_SetVsSeekerBattery(VarsFlags *varsFlags, u16 battery)
{
    return TrySetVarToValue(varsFlags, VAR_VS_SEEKER_BATTERY_LEVEL, battery);
}

u16 SystemVars_GetVsSeekerStepCount(VarsFlags *varsFlags)
{
    return TryGetVarValue(varsFlags, VAR_VS_SEEKER_STEP_COUNT);
}

BOOL SystemVars_SetVsSeekerStepCount(VarsFlags *varsFlags, u16 stepCount)
{
    return TrySetVarToValue(varsFlags, VAR_VS_SEEKER_STEP_COUNT, stepCount);
}

extern const u16 sDistributionEventMagicNumbers[];

int GetDistributionEventMagicNumber(enum DistributionEvent eventID);

void SystemVars_SetDistributionEventMagic(VarsFlags *varsFlags, enum DistributionEvent eventID);

BOOL SystemVars_CheckDistributionEvent(VarsFlags *varsFlags, enum DistributionEvent eventID);

extern const u16 sHiddenLocationMagicNumbers[];

int GetHiddenLocationMagicNumber(enum HiddenLocation hiddenLocation);

void SystemVars_SetHiddenLocationMagic(VarsFlags *varsFlags, enum HiddenLocation hiddenLocation);

void SystemVars_ClearHiddenLocation(VarsFlags *varsFlags, enum HiddenLocation hiddenLocation);

BOOL SystemVars_CheckHiddenLocation(VarsFlags *varsFlags, enum HiddenLocation hiddenLocation);

BOOL SystemVars_ClearAmitySquareStepCount(VarsFlags *varsFlags);

u16 SystemVars_GetAmitySquareStepCount(VarsFlags *varsFlags);

BOOL SystemVars_IncrementAmitySquareStepCount(VarsFlags *varsFlags);

u16 SystemVars_GetNewsPressDeadline(VarsFlags *varsFlags);

BOOL SystemVars_SetNewsPressDeadline(VarsFlags *varsFlags, u16 deadlineInDays);

void SetJubilifeLotteryTrainerID(VarsFlags *varsFlags, u32 trainerID);

u32 SystemVars_GetJubilifeLotteryTrainerID(VarsFlags *varsFlags);

void SystemVars_RandomizeJubilifeLotteryTrainerID(VarsFlags *varsFlags);

#define LOTTERY_LCRNG_INCREMENT 12345

void SystemVars_SynchronizeJubilifeLotteryTrainerID(SaveData *saveData, u16 unused);

u16 SystemVars_GetDailyRandomLevel(VarsFlags *varsFlags);

BOOL SetDailyRandomLevel(VarsFlags *varsFlags, u16 level);

void SystemVars_InitDailyRandomLevel(SaveData *saveData);

u16 SystemVars_GetSpiritombCounter(VarsFlags *varsFlags);

BOOL SystemVars_SetSpiritombCounter(VarsFlags *varsFlags, u16 value);

u16 SystemVars_GetUndergroundTalkCounter(VarsFlags *varsFlags);

BOOL SystemVars_SetUndergroundTalkCounter(VarsFlags *varsFlags, u16 value);

u16 SystemVars_GetConsecutiveBonusRoundWins(VarsFlags *varsFlags);

BOOL SystemVars_SetConsecutiveBonusRoundWins(VarsFlags *varsFlags, u16 wins);

BOOL SystemVars_IncrementDepartmentStoreBuyCount(VarsFlags *varsFlags);

u16 SystemVars_GetDepartmentStoreBuyCount(VarsFlags *varsFlags);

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
