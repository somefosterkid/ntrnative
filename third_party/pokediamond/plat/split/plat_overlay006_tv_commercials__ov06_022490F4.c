#include "overlay006/tv_commercials.h"

#include <nitro.h>
#include <string.h>

#include "generated/first_arrival_to_zones.h"

#include "field/field_system.h"

#include "inlines.h"
#include "math_util.h"
#include "pokedex.h"
#include "save_player.h"
#include "system_flags.h"
#include "trainer_info.h"
#include "vars_flags.h"

#include "res/text/bank/tv_commercials.h"

typedef BOOL (*TVCommercialUnlockFunc)(FieldSystem *);

static BOOL TVCommercial_IsEligible_Always(FieldSystem *fieldSystem);
BOOL TVCommercial_IsEligible_Never(FieldSystem *fieldSystem);
BOOL TVCommercial_IsEligible_ArrivedAtJubilifeCity(FieldSystem *fieldSystem);
BOOL TVCommercial_IsEligible_ArrivedAtFloaromaTown(FieldSystem *fieldSystem);
BOOL TVCommercial_IsEligible_ArrivedAtOreburghCity(FieldSystem *fieldSystem);
BOOL TVCommercial_IsEligible_ArrivedAtEternaCity(FieldSystem *fieldSystem);
BOOL TVCommercial_IsEligible_ArrivedAtHearthomeCity(FieldSystem *fieldSystem);
BOOL TVCommercial_IsEligible_ArrivedAtFightArea(FieldSystem *fieldSystem);
BOOL TVCommercial_IsEligible_HasFiveBadges(FieldSystem *fieldSystem);
BOOL TVCommercial_IsEligible_LocalDexCompleted(FieldSystem *fieldSystem);
BOOL TVCommercial_IsEligible_PokedexObtained(FieldSystem *fieldSystem);
BOOL TVCommercial_IsEligible_GameCompleted(FieldSystem *fieldSystem);

enum TVCommercialUnlockCondition {
    TV_COMMERCIAL_UNLOCK_ALWAYS,
    TV_COMMERCIAL_UNLOCK_ARRIVED_TO_FLOAROMA,
    TV_COMMERCIAL_UNLOCK_ARRIVED_TO_JUBILIFE,
    TV_COMMERCIAL_UNLOCK_ARRIVED_TO_OREBURGH,
    TV_COMMERCIAL_UNLOCK_ARRIVED_TO_ETERNA,
    TV_COMMERCIAL_UNLOCK_ARRIVED_TO_HEARTHOME,
    TV_COMMERCIAL_UNLOCK_ARRIVED_TO_FIGHT_AREA,
    TV_COMMERCIAL_UNLOCK_FIVE_BADGES,
    TV_COMMERCIAL_UNLOCK_LOCAL_DEX_COMPLETED,
    TV_COMMERCIAL_UNLOCK_POKEDEX_OBTAINED,
    TV_COMMERCIAL_UNLOCK_GAME_COMPLETED,
    TV_COMMERCIAL_UNLOCK_NEVER,
};

// clang-format off
extern const TVCommercialUnlockFunc sCommercialUnlockFuncs[];

extern u8 sTVCommercialMessageUnlockConditions[];
// clang-format on

BOOL TVCommercial_IsEligible_Always(FieldSystem *fieldSystem);

BOOL TVCommercial_IsEligible_Never(FieldSystem *fieldSystem);

BOOL TVCommercial_IsEligible_ArrivedAtJubilifeCity(FieldSystem *fieldSystem)
{
    return SystemFlag_HandleFirstArrivalToZone(SaveData_GetVarsFlags(fieldSystem->saveData), HANDLE_FLAG_CHECK, FIRST_ARRIVAL_JUBILIFE_CITY);
}

BOOL TVCommercial_IsEligible_ArrivedAtFloaromaTown(FieldSystem *fieldSystem)
{
    return SystemFlag_HandleFirstArrivalToZone(SaveData_GetVarsFlags(fieldSystem->saveData), HANDLE_FLAG_CHECK, FIRST_ARRIVAL_FLOAROMA_TOWN);
}

BOOL TVCommercial_IsEligible_ArrivedAtOreburghCity(FieldSystem *fieldSystem)
{
    return SystemFlag_HandleFirstArrivalToZone(SaveData_GetVarsFlags(fieldSystem->saveData), HANDLE_FLAG_CHECK, FIRST_ARRIVAL_OREBURGH_CITY);
}

BOOL TVCommercial_IsEligible_ArrivedAtEternaCity(FieldSystem *fieldSystem)
{
    return SystemFlag_HandleFirstArrivalToZone(SaveData_GetVarsFlags(fieldSystem->saveData), HANDLE_FLAG_CHECK, FIRST_ARRIVAL_ETERNA_CITY);
}

BOOL TVCommercial_IsEligible_ArrivedAtHearthomeCity(FieldSystem *fieldSystem)
{
    return SystemFlag_HandleFirstArrivalToZone(SaveData_GetVarsFlags(fieldSystem->saveData), HANDLE_FLAG_CHECK, FIRST_ARRIVAL_HEARTHOME_CITY);
}

BOOL TVCommercial_IsEligible_ArrivedAtFightArea(FieldSystem *fieldSystem)
{
    return SystemFlag_HandleFirstArrivalToZone(SaveData_GetVarsFlags(fieldSystem->saveData), HANDLE_FLAG_CHECK, FIRST_ARRIVAL_FIGHT_AREA);
}

BOOL TVCommercial_IsEligible_HasFiveBadges(FieldSystem *fieldSystem)
{
    TrainerInfo *trainerInfo = SaveData_GetTrainerInfo(fieldSystem->saveData);

    return TrainerInfo_BadgeCount(trainerInfo) >= 5;
}

BOOL TVCommercial_IsEligible_LocalDexCompleted(FieldSystem *fieldSystem)
{
    return Pokedex_LocalDexCompleted(SaveData_GetPokedex(fieldSystem->saveData));
}

BOOL TVCommercial_IsEligible_PokedexObtained(FieldSystem *fieldSystem)
{
    return Pokedex_IsObtained(SaveData_GetPokedex(fieldSystem->saveData));
}

BOOL TVCommercial_IsEligible_GameCompleted(FieldSystem *fieldSystem)
{
    return SystemFlag_CheckGameCompleted(SaveData_GetVarsFlags(fieldSystem->saveData));
}

int TVCommercial_GetUnlockedMessages(FieldSystem *fieldSystem, u8 *messages);

int TVBroadcast_GetProgramCommercialMessage(FieldSystem *fieldSystem);
