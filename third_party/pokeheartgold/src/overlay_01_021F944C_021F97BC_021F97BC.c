#include "global.h"
#include "metatile_behavior.h"

typedef struct LocalMapObject LocalMapObject;

struct MapObjectManager;


typedef struct MapObjectManager MapObjectManager;

int MapObjectManager_GetObjectCount(const MapObjectManager *mapObjMan);

const LocalMapObject *MapObjectManager_GetObjects2(const MapObjectManager *mapObjMan);

void MapObjectArray_NextObject(const LocalMapObject **mapObj);

u32 MapObject_GetSpriteID(const LocalMapObject *mapObj);

BOOL MapObject_CheckActive(const LocalMapObject *mapObj);


int BerryPatchGraphics_GetCurrentGraphicsResourceID(const LocalMapObject *mapObject);

int ov01_021F97BC(const MapObjectManager *param0, const LocalMapObject *param1, int param2);

int ov01_021F97BC(const MapObjectManager *param0, const LocalMapObject *param1, int param2) {
    int v0, v1;
    const LocalMapObject *v2;

    v0 = MapObjectManager_GetObjectCount(param0);
    v2 = MapObjectManager_GetObjects2(param0);

    do {
        if (v2 != param1) {
            if (MapObject_CheckActive(v2) == 1) {
                v1 = MapObject_GetSpriteID(v2);

                if ((v1 != 0xffff) && (v1 == param2)) {
                    return 1;
                }
            }
        }

        MapObjectArray_NextObject(&v2);
        v0--;
    } while (v0);

    return 0;
}
