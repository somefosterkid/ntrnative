#include "global.h"

#include "field_types_def.h"
#include "unk_0203BA5C.h"

void GetFlyWarpData(s32 arg0, Location *arg1);

void GetFlyWarpData(s32 arg0, Location *arg1) {
    s32 idx = SpawnIdToTableIndex(arg0);
    arg1->mapId = sSpawnMaps[idx].flyPointMapNo;
    arg1->warpId = -1;
    arg1->x = sSpawnMaps[idx].flyPointX;
    arg1->y = sSpawnMaps[idx].flyPointY;
    arg1->direction = 1;
}
