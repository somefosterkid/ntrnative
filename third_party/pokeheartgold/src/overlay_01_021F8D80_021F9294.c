#include "global.h"

#include "constants/player_avatar.h"
#include "filesystem.h"
#include "map_object.h"


void FldObjSys_CloseMModelNarc(MapObjectManager *mapObjMan);
void ov01_021F92A0(LocalMapObject *param0);

void FldObjSys_CloseMModelNarc(MapObjectManager *mapObjMan) {
    NARC_Delete(MapObjectManager_GetMapModelNarc(mapObjMan));
}

void ov01_021F92A0(LocalMapObject *param0) {
    MapObjectManager *v0 = MapObject_GetManager(param0);

    if (MapObjectManager_GetFlagsBitsMask(v0, MAPOBJECTFLAG_START_MOVEMENT)) {
        return;
    }

    if (!MapObject_GetFlagsBitsMask(param0, MAPOBJECTFLAG_UNK14)) {
        return;
    }

    if ((MapObject_CheckMovementPaused(param0) == 0) || MapObject_CheckFlag4(param0)) {
        sub_0205F484(param0);
    }
}
