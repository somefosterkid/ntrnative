/* ov05_021F05C4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "struct_decls/map_object.h"

#include "../notwin/ov05_021F0514.h"

s32 ov05_021F1FC8(MapObject *, void *);
void *sub_02058604(MapObject *mapObj, int size);
void sub_020586A0(MapObject *mapObj);

void ov05_021F05C4(MapObject *arg0) {
    UnkStruct_ov05_021F05C4 *temp_r0;
    temp_r0 = sub_02058604(arg0, 0x18);
    temp_r0->unk_00 = -1;
    ov05_021F1FC8(arg0, &temp_r0->unk_08);
    if (temp_r0->unk_08 != 0) {
        sub_020586A0(arg0);
    }
}
