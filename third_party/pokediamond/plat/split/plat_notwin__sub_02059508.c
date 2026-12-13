/* sub_02059508: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

#include "../notwin/sub_02059508.h"

s32 ov06_02249508(MapObject *);
s32 sub_02054AF0(u8);
u32 MapObject_GetFlagsBitsMask(const MapObjectManager *mapObjMan, u32 flag);
const MapObjectManager *MapObject_GetManager(const MapObject *mapObj);
void MapObject_SetFlagsBits(MapObjectManager *mapObjMan, u32 flag);
BOOL sub_0205478C(u8 behavior);
BOOL sub_02054798(u8 behavior);
BOOL sub_0205483C(u8 behavior);
BOOL sub_02054974(u8 behavior);
BOOL sub_02054990(u8 behavior);
int sub_0205881C(const MapObjectManager *mapObjMan);
int sub_02059AC4(MapObject *mapObj, u32 tileBehavior);
int sub_02059B2C(MapObject *mapObj, u32 tileBehavior);

void sub_02059508(MapObject *arg0, u8 arg1, void *arg2, UnkStruct_sub_02059508 *arg3) {
    if ((sub_0205881C(MapObject_GetManager(arg0)) != 0) && (((u32) (arg3->unk_04 << 0x1A) >> 0x1E) != 0)) {
        if ((sub_0205478C(arg1) == 1) || (sub_02054798(arg1) == 1) || (sub_02059AC4(arg0, (u32) arg1) == 1) || (sub_02054AF0(arg1) == 1) || (sub_0205483C(arg1) == 1) || (sub_02059B2C(arg0, (u32) arg1) == 1) || (sub_02054974(arg1) == 1) || (sub_02054990(arg1) == 1)) {
            MapObject_SetFlagsBits((MapObjectManager *) arg0, 0x100000U);
            return;
        }
        if (MapObject_GetFlagsBitsMask((MapObjectManager *) arg0, 0x8000U) == 0) {
            ov06_02249508(arg0);
            MapObject_SetFlagsBits((MapObjectManager *) arg0, 0x8000U);
        }
    }
}
