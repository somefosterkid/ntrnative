/* ov05_021F1CB8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "struct_decls/map_object_manager.h"

s32 ov05_021F1D68(MapObjectManager *);
s32 ov05_021F1F04(s32, MapObjectManager *, s32, s32, s32, s32, s32);
s32 ov05_021F3780(MapObjectManager *, s32);
s32 ov05_021F3810(s32, s32);
s32 sub_020583A0(MapObjectManager *);
s32 sub_020583A4(MapObjectManager *, s32);
extern s32 ov05_021F8B84;
void GF_AssertFail(void);
u32 MapObjectManager_GetFlagsBitsMask(const MapObjectManager *mapObjMan, u32 flag);
int MapObjectManager_GetObjectCount(const MapObjectManager *mapObjMan);
int MapObjectManager_GetPriority(const MapObjectManager *mapObjMan);
void MapObjectManager_SetFlagsBits(MapObjectManager *mapObjMan, u32 flag);

void ov05_021F1CB8(MapObjectManager *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp10;
    s32 spC;
    s32 temp_r0;

    if (MapObjectManager_GetFlagsBitsMask(arg0, 1U) != 0) {
        GF_AssertFail();
    }
    ov05_021F1D68(arg0);
    sp10 = MapObjectManager_GetObjectCount(arg0);
    spC = MapObjectManager_GetPriority(arg0) - 1;
    ov05_021F1F04(sub_020583A0(arg0), arg0, sp10, spC, arg1, arg2, arg3);
    temp_r0 = ov05_021F3780(arg0, 4);
    sub_020583A4(arg0, temp_r0);
    ov05_021F3810(temp_r0, ov05_021F8B84);
    MapObjectManager_SetFlagsBits(arg0, 1U);
}
