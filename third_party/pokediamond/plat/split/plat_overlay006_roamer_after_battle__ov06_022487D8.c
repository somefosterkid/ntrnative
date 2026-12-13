#include "overlay006/roamer_after_battle.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/roamer_states.h"

#include "struct_defs/special_encounter.h"

#include "field/field_system.h"

#include "field_battle_data_transfer.h"
#include "inlines.h"
#include "party.h"
#include "pokemon.h"
#include "roaming_pokemon.h"
#include "special_encounter.h"
#include "system_vars.h"
#include "vars_flags.h"

void MoveRoamersOffMap(SpecialEncounter *param0, const int currentMap);
Roamer *GetBattledRoamer(SpecialEncounter *speEnc, const int species);

void RoamerAfterBattle_UpdateRoamers(FieldSystem *fieldSystem, FieldBattleDTO *battleParams);

// For all roamers, moves to a random location if they are on the current map
void MoveRoamersOffMap(SpecialEncounter *speEnc, const int currentMap)
{
    int roamerMap;
    u8 i;

    for (i = 0; i < 0x3; i++) {
        if (sub_0202AA74(speEnc, i)) {
            roamerMap = RoamingPokemon_GetRouteFromId(SpecialEncounter_GetRoamerRouteIndex(speEnc, i));

            if (currentMap == roamerMap) {
                RoamerLocationUpdateRand(speEnc, i);
            }
        }
    }
}

Roamer *GetBattledRoamer(SpecialEncounter *speEnc, const int species)
{
    u8 i;
    Roamer *roamer;

    for (i = 0; i < 0x3; i++) {
        if (sub_0202AA74(speEnc, i)) {
            roamer = SpecialEncounter_GetRoamer(speEnc, i);

            if (species == Roamer_GetData(roamer, ROAMER_DATA_SPECIES)) {
                return roamer;
            }
        }
    }

    return NULL;
}
