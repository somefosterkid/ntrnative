#include "overlay006/swarm.h"

#include <nitro.h>
#include <string.h>

#include "constants/fieldmap.h"

#include "overlay006/wild_encounters.h"

#include "map_header_data.h"

extern const u32 sSwarmMapIdTable[NUM_SWARMS];

u32 Swarm_GetMapId(const u32 swarm)
{
    return sSwarmMapIdTable[swarm % 0x1c];
}

void Swarm_GetMapIdAndSpecies(const u32 swarm, u16 *mapIdDest, u16 *speciesDest)
{
    WildEncounters encounterData;
    u32 mapId = sSwarmMapIdTable[(swarm % 0x1c)];

    MapHeaderData_LoadWildEncounters(&encounterData, mapId);

    (*speciesDest) = encounterData.swarmEncounters[0];
    (*mapIdDest) = mapId;
}
