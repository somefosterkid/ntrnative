#include "global.h"

#include "field_types_def.h"
#include "unk_0203BA5C.h"

void GetDeathWarpData(u16 spawnId, Location *dest);

void GetDeathWarpData(u16 spawnId, Location *dest) {
    s32 idx = SpawnIdToTableIndex(spawnId);
    dest->mapId = sSpawnMaps[idx].deathSpawnMapNo;
    dest->warpId = -1;
    dest->x = sSpawnMaps[idx].deathSpawnX;
    dest->y = sSpawnMaps[idx].deathSpawnY;
    dest->direction = 0;
}
