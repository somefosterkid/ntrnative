/* ov05_021F0604: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

#include "../notwin/ov05_021F0514.h"

s32 ov05_021F2060(MapObject *, void *);
s32 ov05_021F20D8(s32, void *);
void MapObject_SetFlagsBits(MapObjectManager *mapObjMan, u32 flag);
void *sub_02058628(MapObject *mapObj);

void ov05_021F0604(MapObject *arg0) {
    s32 temp_r0_2;
    UnkStruct_ov05_021F0604 *temp_r0;

    temp_r0 = sub_02058628(arg0);
    temp_r0_2 = temp_r0->unk_08;
    if (temp_r0_2 != 0) {
        ov05_021F20D8(temp_r0_2, temp_r0->unk_0C);
    }
    ov05_021F2060(arg0, &temp_r0->unk_08);
    MapObject_SetFlagsBits((MapObjectManager *) arg0, 0x200000U);
}
