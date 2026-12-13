/* ov06_02249B28: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "map_object_move.h"
#include "nitro/fx/fx.h"

#include "../notwin/ov06_02249B28.h"

void ov06_02249B28(UnkStruct_ov06_02249B28 *arg0, VecFx32 *arg1)
{
    s32 v0[2] = { 0xC000, 0x10000 };

    *arg1 = arg0->unk_50;

    {
        int ok = MapObject_RecalculatePositionHeight(arg0->unk_04, arg1);
        arg1->z -= 0x7000;
        if (ok == 0) {
            arg1->y = 0;
            return;
        }
    }
    arg1->y -= v0[arg0->unk_00];
}
