/* sub_02063684: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/fieldmap.h"
#include "field/field_system_decl.h"
#include "roaming_pokemon.h"
#include "spawn_locations.h"
#include "special_encounter.h"
#include "struct_defs/special_encounter.h"
#include "system_flags.h"
#include "vars_flags.h"

VarsFlags *Save_VarsFlags_Get(SaveData *saveData);

s32 CreateFlyLocationJournalEvent(void);

void sub_02063684(FieldSystem *fieldSystem) {
    SpecialEncounter *temp_r0;

    CreateFlyLocationJournalEvent();
    SystemFlag_HandleStrengthActive(Save_VarsFlags_Get(fieldSystem->saveData), HANDLE_FLAG_CLEAR);
    TryUnlockFlyLocationByMap(fieldSystem, (enum MapHeaderID) fieldSystem->location->mapHeaderID);
    SpecialEncounter_SetFluteFactor(SaveData_GetSpecialEncounters(fieldSystem->saveData), 0U);
    fieldSystem->unk74 = 0;
    if (SystemFlag_CheckSafariGameActive(Save_VarsFlags_Get(fieldSystem->saveData)) == 0) {
        temp_r0 = SaveData_GetSpecialEncounters(fieldSystem->saveData);
        RoamingPokemon_UpdatePlayerRecentRoutes(temp_r0, (s32) fieldSystem->location->mapHeaderID);
        RoamingPokemon_MoveAllLocations(temp_r0);
    }
}
