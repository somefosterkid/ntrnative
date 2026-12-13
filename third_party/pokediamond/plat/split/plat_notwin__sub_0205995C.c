/* sub_0205995C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "easy3d_object.h"
#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

s32 MapObject_GetPreviousXCoord(MapObject *);
s32 MapObject_GetPreviousZCoord(MapObject *);
s32 MapObject_GetXCoord(MapObject *);
void MapObjectArray_NextObject(const MapObject **mapObj);
int MapObjectManager_GetObjectCount(const MapObjectManager *mapObjMan);
MapObject *MapObjectManager_GetObjects2(const MapObjectManager *mapObjMan);
u32 MapObject_GetFlagsBitsMask(const MapObjectManager *mapObjMan, u32 flag);
const MapObjectManager *MapObject_GetManager(const MapObject *mapObj);
int MapObject_GetYCoord(const MapObject *mapObj);
BOOL MapObject_GetZCoord(const Easy3DObject *obj);

s32 sub_0205995C(MapObject *arg0, s32 arg1, s32 arg2, s32 arg3) {
    MapObject *sp8;
    s32 sp4;
    MapObject *sp0;
    MapObjectManager *temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 var_r0;
    s32 var_r0_2;

    sp0 = arg0;
    temp_r0 = MapObject_GetManager(arg0);
    sp8 = MapObjectManager_GetObjects2(temp_r0);
    sp4 = MapObjectManager_GetObjectCount(temp_r0);
loop_1:
    if ((sp8 != sp0) && (MapObject_GetFlagsBitsMask((MapObjectManager *) sp8, 1U) != 0) && (MapObject_GetFlagsBitsMask((MapObjectManager *) sp8, 0x40000U) == 0)) {
        temp_r7 = MapObject_GetXCoord(sp8);
        temp_r0_2 = MapObject_GetZCoord((Easy3DObject *) sp8);
        if ((temp_r7 == arg1) && (temp_r0_2 == arg3)) {
            var_r0 = MapObject_GetYCoord(sp8) - arg2;
            if (var_r0 < 0) {
                var_r0 = 0 - var_r0;
            }
            if (var_r0 < 2) {
                return 1;
            }
            goto block_10;
        }
block_10:
        temp_r7_2 = MapObject_GetPreviousXCoord(sp8);
        temp_r0_3 = MapObject_GetPreviousZCoord(sp8);
        if ((temp_r7_2 == arg1) && (temp_r0_3 == arg3)) {
            var_r0_2 = MapObject_GetYCoord(sp8) - arg2;
            if (var_r0_2 < 0) {
                var_r0_2 = 0 - var_r0_2;
            }
            if (var_r0_2 < 2) {
                return 1;
            }
            goto block_16;
        }
        goto block_16;
    }
block_16:
    MapObjectArray_NextObject(&sp8);
    temp_r0_4 = sp4 - 1;
    sp4 = temp_r0_4;
    if (temp_r0_4 == 0) {
        return 0;
    }
    goto loop_1;
}
