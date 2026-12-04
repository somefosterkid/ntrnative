#include "global.h"

typedef struct LocalMapObject LocalMapObject;
int GetDeltaXByFacingDirection(int dir);
int GetDeltaYByFacingDirection(int dir);
void MapObject_SetPreviousX(LocalMapObject *mapObj, int x);
void MapObject_SetPreviousY(LocalMapObject *mapObj, int y);
void MapObject_SetPreviousZ(LocalMapObject *mapObj, int z);
int MapObject_GetXCoord(const LocalMapObject *mapObj);
void MapObject_AddCurrentX(LocalMapObject *mapObj, int dx);
int MapObject_GetYCoord(const LocalMapObject *mapObj);
void MapObject_AddCurrentY(LocalMapObject *mapObj, int dy);
int MapObject_GetZCoord(const LocalMapObject *mapObj);
void MapObject_AddCurrentZ(LocalMapObject *mapObj, int dz);

void sub_02060F24(LocalMapObject *mapObj, int dir);
void sub_02060F78(LocalMapObject *mapObj);

void sub_02060F24(LocalMapObject *mapObj, int dir) {
    MapObject_SetPreviousX(mapObj, MapObject_GetXCoord(mapObj));
    MapObject_SetPreviousY(mapObj, MapObject_GetYCoord(mapObj));
    MapObject_SetPreviousZ(mapObj, MapObject_GetZCoord(mapObj));

    MapObject_AddCurrentX(mapObj, GetDeltaXByFacingDirection(dir));
    MapObject_AddCurrentY(mapObj, 0);
    MapObject_AddCurrentZ(mapObj, GetDeltaYByFacingDirection(dir));
}

void sub_02060F78(LocalMapObject *mapObj) {
    MapObject_SetPreviousX(mapObj, MapObject_GetXCoord(mapObj));
    MapObject_SetPreviousY(mapObj, MapObject_GetYCoord(mapObj));
    MapObject_SetPreviousZ(mapObj, MapObject_GetZCoord(mapObj));
}
