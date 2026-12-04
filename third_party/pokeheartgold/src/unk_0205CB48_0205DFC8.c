#include "global.h"

#include "constants/player_avatar.h"

#include "field_types_def.h"

LocalMapObject *PlayerAvatar_GetMapObject(PlayerAvatar *playerAvatar);
BOOL MapObject_AreBitsSetForMovementScriptInit(const LocalMapObject *mapObj);

BOOL sub_0205DFC8(PlayerAvatar *playerAvatar);

BOOL sub_0205DFC8(PlayerAvatar *playerAvatar) {
    LocalMapObject *mapObj = PlayerAvatar_GetMapObject(playerAvatar);
    return MapObject_AreBitsSetForMovementScriptInit(mapObj);
}
