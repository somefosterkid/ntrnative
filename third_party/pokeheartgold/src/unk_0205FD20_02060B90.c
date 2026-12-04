#include "global.h"

struct LocalMapObject;
typedef struct LocalMapObject LocalMapObject;
u32 sub_02060AF4(const LocalMapObject *mapObj, const VecFx32 *pos, int x, int y, int z, int dir);
void MapObject_CopyPositionVector(const LocalMapObject *mapObj, VecFx32 *pos);

u32 sub_02060B90(const LocalMapObject *mapObj, int x, int y, int z, int dir);

u32 sub_02060B90(const LocalMapObject *mapObj, int x, int y, int z, int dir) {
    VecFx32 pos;

    MapObject_CopyPositionVector(mapObj, &pos);
    return sub_02060AF4(mapObj, &pos, x, y, z, dir);
}
