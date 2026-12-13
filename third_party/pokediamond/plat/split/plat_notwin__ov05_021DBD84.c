/* ov05_021DBD84: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "camera.h"
#include "error_handling.h"
#include "nitro/fx/fx.h"

#include "../notwin/ov05_021DBD84.h"

extern UnkStruct_ov05_021DBD84_1 ov05_021F6608[16];

void ov05_021DBD84(VecFx32 *arg0, UnkStruct_ov05_021DBDEC *arg1, u32 arg2, s32 arg3)
{
    UnkStruct_ov05_021DBD84_1 *v0 = &ov05_021F6608[arg2];

    if (arg2 >= 16) {
        ErrorHandling_AssertFail();
    }

    arg1->unk_20 = Camera_Alloc(4);
    Camera_InitWithTarget(arg0, v0->unk_00, &v0->unk_04, v0->unk_0E, v0->unk_0C, 1, arg1->unk_20);
    Camera_SetAsActive(arg1->unk_20);
    Camera_SetClipping(v0->unk_10, v0->unk_14, arg1->unk_20);

    if (arg3 != 0) {
        Camera_InitHistory(7, 6, 2, 4, arg1->unk_20);
    }
}
