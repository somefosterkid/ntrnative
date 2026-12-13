/* MapObject_SetTileBehaviors: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "map_object.h"
#include "map_tile_behavior.h"
#include "struct_decls/map_object.h"
#include "terrain_collision_manager.h"

int MapObject_SetTileBehaviors(MapObject *mapObj)
{
    int x = MapObject_GetPreviousXCoord(mapObj);
    int z = MapObject_GetPreviousZCoord(mapObj);
    FieldSystem *fieldSystem = MapObject_GetFieldSystem(mapObj);
    u8 prevTileBehavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, x, z);
    u8 currTileBehavior;

    MapObject_SetPrevTileBehavior(mapObj, prevTileBehavior);
    x = MapObject_GetXCoord(mapObj);
    z = MapObject_GetZCoord(mapObj);
    currTileBehavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, x, z);
    MapObject_SetCurrTileBehavior(mapObj, currTileBehavior);

    if (TileBehavior_IsNull(currTileBehavior) == TRUE) {
        MapObject_SetFlagsBits(mapObj, 0x800);
        return FALSE;
    }

    MapObject_ClearFlagsBits(mapObj, 0x800);
    return TRUE;
}
