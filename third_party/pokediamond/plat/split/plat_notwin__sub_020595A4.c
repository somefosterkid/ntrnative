/* sub_020595A4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/map_object.h"
#include "map_object.h"
#include "map_object_move.h"
#include "map_tile_behavior.h"
#include "overlay005/object_event_gfx_data.h"
#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

void sub_020595A4(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails)
{
    const MapObjectManager *mapObjMan = MapObject_MapObjectManager(mapObj);

    if (sub_02062CE4(mapObjMan) == FALSE) {
        return;
    }

    if (renderDetails->hasShadow == 0) {
        return;
    }

    if (TileBehavior_IsTallGrass(currTileBehavior) == TRUE
        || TileBehavior_IsVeryTallGrass(currTileBehavior) == TRUE
        || MapObject_IsOnWater(mapObj, currTileBehavior) == TRUE
        || TileBehavior_IsPuddle(currTileBehavior) == TRUE
        || TileBehavior_IsShallowWater(currTileBehavior) == TRUE
        || MapObject_IsOnSnow(mapObj, currTileBehavior) == TRUE
        || TileBehavior_IsMud(currTileBehavior) == TRUE
        || TileBehavior_IsMudWithGrass(currTileBehavior) == TRUE) {
        MapObject_SetStatusFlagOn(mapObj, MAP_OBJ_STATUS_HIDE_SHADOW);
    } else {
        MapObject_SetStatusFlagOff(mapObj, MAP_OBJ_STATUS_HIDE_SHADOW);
    }
}
