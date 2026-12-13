/* ov06_02249A00: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "map_object.h"
#include "map_object_move.h"
#include "nitro/fx/fx.h"
#include "struct_decls/map_object.h"

#include "../notwin/ov06_02249A00.h"

extern const UnkStruct_ov06_02249A00_tbl ov06_02251948[2];

void ov06_02249A00(UnkStruct_ov06_02249A00_1 *arg0, MapObject *arg1, VecFx32 *arg2)
{
    UnkStruct_ov06_02249A00_tbl offsets = ov06_02251948[1];
    fx32 x, z;
    int onGround;

    MapObject_GetSpriteJumpOffset(arg1, arg2);
    z = -arg2->z;
    x = arg2->x;
    MapObject_GetPosPtr(arg1, arg2);
    onGround = MapObject_RecalculatePositionHeight(arg0->unk_14, arg2);
    arg2->x += x;
    arg2->z += z - 0x7000;

    if (onGround == 0) {
        arg2->y = 0;
        return;
    }
    arg2->y -= offsets.unk_00[arg0->unk_10];
}
