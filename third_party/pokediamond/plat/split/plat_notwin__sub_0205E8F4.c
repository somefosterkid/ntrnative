/* sub_0205E8F4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

#include "../notwin/sub_0205E8F4.h"

u32 MapObject_GetPreviousXCoord(MapObject *);
u32 MapObject_GetPreviousZCoord(MapObject *);
u32 MapObject_GetXCoord(MapObject *);
u32 MapObject_GetZCoord(MapObject *);
BOOL MapObject_CheckSingleMovement(MapObject *mapObj);
u32 MapObject_GetFlagsBitsMask(MapObject *mapObj, u32 flag);

s32 sub_0205E8F4(MapObject *arg0, UnkStruct_sub_0205E8F4 *arg1) {
    MapObject *temp_r5;
    u32 temp_r0;
    u32 temp_r4;
    u32 temp_r6;
    u32 temp_r7;

    temp_r5 = arg1->unk_08;
    temp_r4 = MapObject_GetXCoord(arg0);
    temp_r6 = MapObject_GetZCoord(arg0);
    temp_r7 = MapObject_GetPreviousXCoord(temp_r5);
    temp_r0 = MapObject_GetPreviousZCoord(temp_r5);
    if (((temp_r4 != temp_r7) || (temp_r6 != temp_r0)) && ((MapObject_CheckSingleMovement(temp_r5) == 1) || (MapObject_GetFlagsBitsMask(temp_r5, 0x1840U) == 0))) {
        return 1;
    }
    return 0;
}
