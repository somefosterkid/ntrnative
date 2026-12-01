#include "global.h"

#include "constants/player_avatar.h"

#include "field_types_def.h"

struct MapObject;
typedef struct MapObject MapObject;
MapObject *FollowMon_GetMapObject(FieldSystem *fieldSystem);
BOOL MapObject_CheckVisible(const MapObject *mapObj);
void sub_020659B8(MapObject *mapObj);

BOOL ov01_022057C4(FieldSystem *fieldSystem);
void ov01_022057D0(FieldSystem *fieldSystem);

BOOL ov01_022057C4(FieldSystem *fieldSystem) {
    MapObject *mapObj = FollowMon_GetMapObject(fieldSystem);
    return MapObject_CheckVisible(mapObj);
}

void ov01_022057D0(FieldSystem *fieldSystem) {
    MapObject *mapObj = FollowMon_GetMapObject(fieldSystem);
    sub_020659B8(mapObj);
}
