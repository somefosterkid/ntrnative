#include "roaming_pokemon.h"

#include <nitro.h>
#include <string.h>

#include "constants/fieldmap.h"
#include "constants/species.h"

#include "struct_defs/special_encounter.h"

#include "heap.h"
#include "inlines.h"
#include "pokemon.h"
#include "save_player.h"
#include "savedata.h"
#include "special_encounter.h"
#include "trainer_info.h"

typedef struct NearbyRoutes {
    u16 numPossibilities;
    u16 adjacentRouteIndexes[5];
} NearbyRoutes;

void MoveRoamerRandom(SpecialEncounter *speEnc, const u8 roamerSlot, const int playerPreviousMap);
void MoveRoamerNearby(SpecialEncounter *param0, const u8 roamerSlot, const int playerPreviousMap);
void SetNewMapLocation(SpecialEncounter *speEnc, const u8 roamerSlot, const u8 newMapIndex, const int newMapId);

// Includes adjacent routes as well as routes connected to adjacent towns.
// e.g. Route 202's entry includes both routes connected to Sandgem Town and all 3 routes connected to Jubilife City.
extern const NearbyRoutes sNearbyRoutes[RI_MAX];

// All outdoor areas with encounters on the mainland except Trophy Garden, Great Marsh, and the ones past Sunyshore City
extern const int RoamingPokemonRoutes[RI_MAX];

void RoamingPokemon_MoveToRandomMap(SpecialEncounter *speEnc, const u8 roamerSlot);

// Used when Teleporting/Flying
void RoamingPokemon_RandomizeAllLocations(SpecialEncounter *speEnc);

// Moves all Roamers. For each, it has a 1/16 chance to randomize its location. Otherwise, it will move to a nearby route.
void RoamingPokemon_MoveAllLocations(SpecialEncounter *specialEncounter)
{
    for (u8 i = 0; i < 0x3; i++) {
        if (sub_0202AA74(specialEncounter, i)) {
            if (LCRNG_RandMod(16) == 0) {
                RoamingPokemon_MoveToRandomMap(specialEncounter, i);
            } else {
                {
                    int previousMap = sub_0202AA38(specialEncounter);
                    MoveRoamerNearby(specialEncounter, i, previousMap);
                }
            }
        }
    }
}

int RoamingPokemon_GetRouteFromId(const u8 routeId)
{
    GF_ASSERT(routeId < RI_MAX);
    return RoamingPokemonRoutes[routeId];
}

BOOL RoamingPokemon_AnyRoamersActive(SpecialEncounter *speEnc);

// Runs when the player changes maps. Roamers cannot move to the map the player just left.
void RoamingPokemon_UpdatePlayerRecentRoutes(SpecialEncounter *speEnc, const int newMap);

void RoamingPokemon_ActivateSlot(SaveData *saveData, const u8 slot);

void MoveRoamerRandom(SpecialEncounter *specialEncounter, const u8 roamerSlot, const int playerPreviousMap);

void MoveRoamerNearby(SpecialEncounter *specialEncounter, const u8 roamerSlot, const int playerPreviousMap);

void SetNewMapLocation(SpecialEncounter *specialEncounter, const u8 roamerSlot, const u8 newMapIndex, const int newMapId);
