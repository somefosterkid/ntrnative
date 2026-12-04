#include "global.h"

#include "field_types_def.h"
#include "unk_0203BA5C.h"

void GetSpecialSpawnWarpData(u16 spawnId, Location *dest) {
    s32 idx = SpawnIdToTableIndex(spawnId);
    dest->mapId = sSpawnMaps[idx].specialWarpMapNo;
    dest->warpId = -1;
    dest->x = sSpawnMaps[idx].specialWarpX;
    dest->y = sSpawnMaps[idx].specialWarpY;
    dest->direction = 1;
}
