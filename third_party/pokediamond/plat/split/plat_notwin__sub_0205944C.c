/* sub_0205944C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object_move.h"
#include "map_tile_behavior.h"
#include "overlay005/object_event_gfx_data.h"
#include "struct_decls/map_object.h"

void ov06_02249E6C(MapObject *mapObj);
void ov06_02249E78(MapObject *mapObj);
void ov06_02249E90(MapObject *mapObj);
void ov06_02249E84(MapObject *mapObj);

void sub_0205944C(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails)
{
    if (renderDetails->trackType == 0) {
        return;
    }

    if (MapObject_IsOnSand(mapObj, prevTileBehavior) == TRUE) {
        if (renderDetails->trackType == 1) {
            ov06_02249E6C(mapObj);
        } else if (renderDetails->trackType == 2) {
            ov06_02249E78(mapObj);
        }

        return;
    }

    if (TileBehavior_IsDeeperSnow(prevTileBehavior) == TRUE
        || TileBehavior_IsDeepestSnow(prevTileBehavior) == TRUE
        || TileBehavior_IsDeepSnow(prevTileBehavior)) {
        ov06_02249E90(mapObj);
        return;
    }

    if (MapObject_IsOnShallowSnow(mapObj, prevTileBehavior) == TRUE) {
        ov06_02249E84(mapObj);
        return;
    }
}
