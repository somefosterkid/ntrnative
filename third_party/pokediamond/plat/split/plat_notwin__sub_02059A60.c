/* sub_02059A60: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "global/assert.h"
#include "map_object.h"
#include "nitro/fs/file.h"
#include "nitro/rtc/common/type.h"
#include "struct_decls/map_object.h"
#include "terrain_collision_manager.h"

extern BOOL (*const UNK_020F6630[4])(u8);
extern BOOL (*const UNK_020F6640[4])(u8);

BOOL sub_02059A60(MapObject *mapObj, int x, int z, int dir)
{
    FieldSystem *fieldSystem = MapObject_GetFieldSystem(mapObj);
    u8 a = MapObject_GetCurrTileBehavior(mapObj);
    u8 b = TerrainCollisionManager_GetTileBehavior(fieldSystem, x, z);

    GF_ASSERT(dir != -1);
    GF_ASSERT(dir < 4);

    if (UNK_020F6630[dir](a) == TRUE || UNK_020F6640[dir](b) == TRUE) {
        return TRUE;
    }
    return FALSE;
}
