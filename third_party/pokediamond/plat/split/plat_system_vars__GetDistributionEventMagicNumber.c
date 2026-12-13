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

extern const u16 UNK_020F7430[3];

int GetDistributionEventMagicNumber(enum DistributionEvent eventID)
{
    GF_ASSERT(0 <= eventID && eventID < NELEMS(UNK_020F7430));
    return UNK_020F7430[eventID];
}
