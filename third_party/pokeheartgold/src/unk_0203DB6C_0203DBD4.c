#include "global.h"

#include "field_types_def.h"

LocalMapObject *PlayerAvatar_GetMapObject(PlayerAvatar *playerAvatar);
int MapObject_GetPositionVectorYCoordUInt(const LocalMapObject *mapObj);

u8 sub_0203DBD4(PlayerAvatar *playerAvatar, LocalMapObject *param1);

u8 sub_0203DBD4(PlayerAvatar *playerAvatar, LocalMapObject *param1) {
    LocalMapObject *v0 = PlayerAvatar_GetMapObject(playerAvatar);

    if (MapObject_GetPositionVectorYCoordUInt(v0) == MapObject_GetPositionVectorYCoordUInt(param1)) {
        return 1;
    }

    return 0;
}
