/* sub_02058F60: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object.h"
#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

u32 MapObject_GetFlagsBitsMask(const MapObjectManager *mapObjMan, u32 flag);
u32 MapObject_GetMovement(const MapObject *mapObj);
int MapObject_CheckSingleMovement(const MapObject *mapObj);

s32 sub_02058F60(MapObject *arg0) {
    if (MapObject_CheckSingleMovement(arg0) == 1) {
        return 1;
    }
    if (MapObject_GetFlagsBitsMask((MapObjectManager *) arg0, 0x1800U) == 0) {
        return 1;
    }
    if (MapObject_GetMovement(arg0) == 0x32) {
        return 1;
    }
    return 0;
}
