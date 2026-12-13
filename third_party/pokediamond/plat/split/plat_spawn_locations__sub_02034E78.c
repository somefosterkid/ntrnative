#include "spawn_locations.h"

#include <nitro.h>
#include <string.h>

#include "constants/fieldmap.h"
#include "generated/first_arrival_to_zones.h"

#include "field/field_system.h"

#include "inlines.h"
#include "location.h"
#include "system_flags.h"
#include "vars_flags.h"

typedef struct SpawnLocation {
    u16 blackOutMapHeaderID;
    u16 blackOutX;
    u16 blackOutZ;
    u16 flyMapHeaderID;
    u16 flyX;
    u16 flyZ;
    u8 isWarpPos;
    u8 unlockOnMapEntry;
    u16 firstArrival;
} SpawnLocation;

extern const SpawnLocation sSpawnLocations[20];

int MapSpawnIdToIndex(int spawnDestination)
{
    if ((spawnDestination <= 0) || (spawnDestination > NELEMS(sSpawnLocations))) {
        GF_ASSERT(FALSE);
        spawnDestination = 1;
    }

    spawnDestination--;
    return spawnDestination;
}

int FieldOverworldState_GetDefaultWarpID(void)
{
    return 1;
}

void Location_InitFly(int flyDestination, Location *location)
{
    flyDestination = MapSpawnIdToIndex(flyDestination);

    location->mapHeaderID = sSpawnLocations[flyDestination].flyMapHeaderID;
    location->warpId = WARP_ID_NONE;
    location->x = sSpawnLocations[flyDestination].flyX;
    location->z = sSpawnLocations[flyDestination].flyZ;
    location->faceDirection = FACE_DOWN;
}

void Location_InitBlackOut(int blackOutDestination, Location *location)
{
    blackOutDestination = MapSpawnIdToIndex(blackOutDestination);

    location->mapHeaderID = sSpawnLocations[blackOutDestination].blackOutMapHeaderID;
    location->warpId = WARP_ID_NONE;
    location->x = sSpawnLocations[blackOutDestination].blackOutX;
    location->z = sSpawnLocations[blackOutDestination].blackOutZ;
    location->faceDirection = FACE_UP;
}

int GetMapBlackOutWarpId(enum MapHeaderID mapHeaderID)
{
    for (int i = 0; i < NELEMS(sSpawnLocations); i++) {
        if (sSpawnLocations[i].blackOutMapHeaderID == mapHeaderID && sSpawnLocations[i].isWarpPos) {
            return i + 1;
        }
    }

    return 0;
}

int GetMapFlyWarpId(enum MapHeaderID mapHeaderID)
{
    for (int i = 0; i < NELEMS(sSpawnLocations); i++) {
        if (sSpawnLocations[i].flyMapHeaderID == mapHeaderID && sSpawnLocations[i].isWarpPos) {
            return i + 1;
        }
    }

    return 0;
}

int GetSpawnIdByMapAndCoords(enum MapHeaderID mapHeaderID, int param1, int param2)
{
    int i;
    int v1 = param1 / 32;
    int v2 = param2 / 32;
    int destinationId = 0;

    for (i = 0; i < NELEMS(sSpawnLocations); i++) {
        if (sSpawnLocations[i].flyMapHeaderID == mapHeaderID) {
            destinationId = i + 1;

            if ((v1 == sSpawnLocations[i].flyX / 32) && (v2 == sSpawnLocations[i].flyZ / 32)) {
                return destinationId;
            }
        }
    }

    return destinationId;
}

void TryUnlockFlyLocationByMap(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID)
{
    for (int v0 = 0; v0 < NELEMS(sSpawnLocations); v0++) {
        if ((sSpawnLocations[v0].flyMapHeaderID == mapHeaderID) && sSpawnLocations[v0].unlockOnMapEntry) {
            SystemFlag_HandleFirstArrivalToZone(SaveData_GetVarsFlags(fieldSystem->saveData), HANDLE_FLAG_SET, sSpawnLocations[v0].firstArrival);
            return;
        }
    }
}

BOOL CheckFlyLocationUnlocked(FieldSystem *fieldSystem, int flyLocation)
{
    int flyDestination = MapSpawnIdToIndex(flyLocation);
    return SystemFlag_HandleFirstArrivalToZone(SaveData_GetVarsFlags(fieldSystem->saveData), HANDLE_FLAG_CHECK, sSpawnLocations[flyDestination].firstArrival);
}
