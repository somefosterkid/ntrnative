/* sub_0205A76C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (ld7-hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object.h"
#include "struct_decls/map_object.h"

#include "../notwin/sub_0205A76C.h"

s32 sub_0205ACE0(MapObject *arg0);
void sub_0205ACF4(MapObject *arg0, u8 *arg1);

void sub_0205A76C(MapObject *arg0, s16 arg1, s16 arg2, s32 arg3)
{
    s32 sp0;
    UnkStruct_sub_0205A76C *temp_r0;

    sp0 = arg3;
    temp_r0 = (UnkStruct_sub_0205A76C *)MapObject_InitMovementData(arg0, 0x10);
    temp_r0->unk_04 = arg1;
    temp_r0->unk_06 = arg2;
    temp_r0->unk_08 = sp0;
    if (sub_0205ACE0(arg0) == 1)
    {
        sub_0205ACF4(arg0, temp_r0->unk_0C);
    }
}
