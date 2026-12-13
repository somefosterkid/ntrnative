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
const NearbyRoutes sNearbyRoutes[RI_MAX] = {
    [RI_ROUTE_201] = {
        2,
        { RI_ROUTE_202, RI_ROUTE_219, 0xFFFF, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_202] = {
        5,
        { RI_ROUTE_201, RI_ROUTE_203, RI_ROUTE_204_SOUTH, RI_ROUTE_218, RI_ROUTE_219 },
    },
    [RI_ROUTE_203] = {
        4,
        { RI_ROUTE_202, RI_ROUTE_204_SOUTH, RI_ROUTE_207, RI_ROUTE_218, 0xFFFF },
    },
    [RI_ROUTE_204_SOUTH] = {
        4,
        { RI_ROUTE_202, RI_ROUTE_203, RI_ROUTE_204_NORTH, RI_ROUTE_218, 0xFFFF },
    },
    [RI_ROUTE_204_NORTH] = {
        2,
        { RI_ROUTE_204_SOUTH, RI_ROUTE_205_SOUTH, 0xFFFF, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_205_SOUTH] = {
        4,
        { RI_ROUTE_204_NORTH, RI_ROUTE_205_NORTH, RI_VALLEY_WINDWORKS_OUTSIDE, RI_FUEGO_IRONWORKS_OUTSIDE, 0xFFFF },
    },
    [RI_ROUTE_205_NORTH] = {
        3,
        { RI_ROUTE_205_SOUTH, RI_ROUTE_206, 9, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_206] = {
        3,
        { RI_ROUTE_205_NORTH, RI_ROUTE_207, RI_ROUTE_211_WEST, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_207] = {
        3,
        { RI_ROUTE_203, RI_ROUTE_206, RI_ROUTE_208, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_208] = {
        3,
        { RI_ROUTE_207, RI_ROUTE_209, RI_ROUTE_212_NORTH, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_209] = {
        3,
        { RI_ROUTE_208, RI_ROUTE_210_SOUTH, RI_ROUTE_212_NORTH, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_210_SOUTH] = {
        3,
        { RI_ROUTE_209, RI_ROUTE_210_NORTH, RI_ROUTE_215, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_210_NORTH] = {
        2,
        { RI_ROUTE_210_SOUTH, RI_ROUTE_211_EAST, 0xFFFF, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_211_WEST] = {
        4,
        { RI_ROUTE_205_NORTH, RI_ROUTE_206, RI_ROUTE_211_EAST, RI_ROUTE_216, 0xFFFF },
    },
    [RI_ROUTE_211_EAST] = {
        3,
        { RI_ROUTE_210_NORTH, RI_ROUTE_211_WEST, RI_ROUTE_216, 0xFFFF },
    },
    [RI_ROUTE_212_NORTH] = {
        3,
        { RI_ROUTE_208, RI_ROUTE_209, RI_ROUTE_212_SOUTH, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_212_SOUTH] = {
        2,
        { RI_ROUTE_212_NORTH, RI_ROUTE_213, 0xFFFF, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_213] = {
        3,
        { RI_ROUTE_212_SOUTH, RI_ROUTE_214, RI_ROUTE_222, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_214] = {
        3,
        { RI_ROUTE_213, RI_ROUTE_215, RI_ROUTE_222, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_215] = {
        2,
        { RI_ROUTE_210_SOUTH, RI_ROUTE_214, 0xFFFF, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_216] = {
        3,
        { RI_ROUTE_211_WEST, RI_ROUTE_211_EAST, RI_ROUTE_217, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_217] = {
        1,
        { RI_ROUTE_216, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_218] = {
        3,
        { RI_ROUTE_202, RI_ROUTE_203, RI_ROUTE_204_SOUTH, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_219] = {
        3,
        { RI_ROUTE_201, RI_ROUTE_202, RI_ROUTE_220, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_220] = {
        2,
        { RI_ROUTE_219, RI_ROUTE_221, 0xFFFF, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_221] = {
        1,
        { RI_ROUTE_220, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF },
    },
    [RI_ROUTE_222] = {
        2,
        { RI_ROUTE_213, RI_ROUTE_214, 0xFFFF, 0xFFFF, 0xFFFF },
    },
    [RI_VALLEY_WINDWORKS_OUTSIDE] = {
        1,
        { RI_ROUTE_205_SOUTH, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF },
    },
    [RI_FUEGO_IRONWORKS_OUTSIDE] = {
        1,
        { RI_ROUTE_205_SOUTH, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF },
    },
};

// All outdoor areas with encounters on the mainland except Trophy Garden, Great Marsh, and the ones past Sunyshore City
const int RoamingPokemonRoutes[RI_MAX] = {
    [RI_ROUTE_201] = MAP_HEADER_ROUTE_201,
    [RI_ROUTE_202] = MAP_HEADER_ROUTE_202,
    [RI_ROUTE_203] = MAP_HEADER_ROUTE_203,
    [RI_ROUTE_204_SOUTH] = MAP_HEADER_ROUTE_204_SOUTH,
    [RI_ROUTE_204_NORTH] = MAP_HEADER_ROUTE_204_NORTH,
    [RI_ROUTE_205_SOUTH] = MAP_HEADER_ROUTE_205_SOUTH,
    [RI_ROUTE_205_NORTH] = MAP_HEADER_ROUTE_205_NORTH,
    [RI_ROUTE_206] = MAP_HEADER_ROUTE_206,
    [RI_ROUTE_207] = MAP_HEADER_ROUTE_207,
    [RI_ROUTE_208] = MAP_HEADER_ROUTE_208,
    [RI_ROUTE_209] = MAP_HEADER_ROUTE_209,
    [RI_ROUTE_210_SOUTH] = MAP_HEADER_ROUTE_210_SOUTH,
    [RI_ROUTE_210_NORTH] = MAP_HEADER_ROUTE_210_NORTH,
    [RI_ROUTE_211_WEST] = MAP_HEADER_ROUTE_211_WEST,
    [RI_ROUTE_211_EAST] = MAP_HEADER_ROUTE_211_EAST,
    [RI_ROUTE_212_NORTH] = MAP_HEADER_ROUTE_212_NORTH,
    [RI_ROUTE_212_SOUTH] = MAP_HEADER_ROUTE_212_SOUTH,
    [RI_ROUTE_213] = MAP_HEADER_ROUTE_213,
    [RI_ROUTE_214] = MAP_HEADER_ROUTE_214,
    [RI_ROUTE_215] = MAP_HEADER_ROUTE_215,
    [RI_ROUTE_216] = MAP_HEADER_ROUTE_216,
    [RI_ROUTE_217] = MAP_HEADER_ROUTE_217,
    [RI_ROUTE_218] = MAP_HEADER_ROUTE_218,
    [RI_ROUTE_219] = MAP_HEADER_ROUTE_219,
    [RI_ROUTE_220] = MAP_HEADER_ROUTE_220,
    [RI_ROUTE_221] = MAP_HEADER_ROUTE_221,
    [RI_ROUTE_222] = MAP_HEADER_ROUTE_222,
    [RI_VALLEY_WINDWORKS_OUTSIDE] = MAP_HEADER_VALLEY_WINDWORKS_OUTSIDE,
    [RI_FUEGO_IRONWORKS_OUTSIDE] = MAP_HEADER_FUEGO_IRONWORKS_OUTSIDE,
};

void RoamingPokemon_MoveToRandomMap(SpecialEncounter *speEnc, const u8 roamerSlot);

// Used when Teleporting/Flying
void RoamingPokemon_RandomizeAllLocations(SpecialEncounter *speEnc);

// Moves all Roamers. For each, it has a 1/16 chance to randomize its location. Otherwise, it will move to a nearby route.
void RoamingPokemon_MoveAllLocations(SpecialEncounter *specialEncounter);

int RoamingPokemon_GetRouteFromId(const u8 routeId);

BOOL RoamingPokemon_AnyRoamersActive(SpecialEncounter *speEnc);

// Runs when the player changes maps. Roamers cannot move to the map the player just left.
void RoamingPokemon_UpdatePlayerRecentRoutes(SpecialEncounter *speEnc, const int newMap);

void RoamingPokemon_ActivateSlot(SaveData *saveData, const u8 slot);

void MoveRoamerRandom(SpecialEncounter *specialEncounter, const u8 roamerSlot, const int playerPreviousMap);

void MoveRoamerNearby(SpecialEncounter *specialEncounter, const u8 roamerSlot, const int playerPreviousMap);

void SetNewMapLocation(SpecialEncounter *specialEncounter, const u8 roamerSlot, const u8 newMapIndex, const int newMapId);
