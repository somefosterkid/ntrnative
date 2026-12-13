/* ov06_0223A9B8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov06_0223A9B8.h"
#include "constants/heap.h"
#include "easy3d_object.h"
#include "inlines.h"
#include "nitro/fx/fx_const.h"
#include "nnsys/fnd/allocator.h"

#include "easy3d_object.h"
#include "heap.h"
#include "nitro/fx/fx_const.h"
#include "../notwin/ov06_0223A9B8.h"
void *ov06_0223A644(u32 arg0);
void ov06_0223A39C(Easy3DModel *param0, u32 narcID, u32 memberIdx, enum HeapID heapID);
void ov06_0223A3AC(Easy3DAnim *param0, const Easy3DModel *param1, u32 narcID, u32 memberIdx, enum HeapID heapID, NNSFndAllocator *param5);
void ov06_0223A3F0(Easy3DObject *param0, Easy3DModel *param1);
void ov06_0223A3F8(Easy3DObject *param0, Easy3DAnim *param1);
void ov06_0223A410(Easy3DObject *obj, fx32 x, fx32 y, fx32 z);
void ov06_0223A350(UnkStruct_ov06_0223AAB0_tracker *arg0, fx32 arg1, fx32 arg2, int arg3);
void ov06_0223A418(Easy3DObject *arg0, fx32 arg1, fx32 arg2, fx32 arg3);

void ov06_0223A9B8(UnkStruct_ov06_0223AAB0 *arg0, NNSFndAllocator *allocator, enum HeapID heapID, fx32 x, fx32 y, fx32 z)
{
    int i;
    u32 v;

    arg0->unk_B0 = ov06_0223A644(4);
    ov06_0223A39C(&arg0->unk_78, 0x62, 12, heapID);

    for (i = 0; i < 2; i++) {
        ov06_0223A3AC(&arg0->unk_88[i], &arg0->unk_78, 0x62, 13 + i, heapID, allocator);
    }

    ov06_0223A3F0(&arg0->unk_00, &arg0->unk_78);

    for (i = 0; i < 2; i++) {
        ov06_0223A3F8(&arg0->unk_00, &arg0->unk_88[i]);
    }

    ov06_0223A410(&arg0->unk_00, x, y, z);
    ov06_0223A350(&arg0->unk_B4, 0, FX32_ONE, 128);
    arg0->unk_C4 = 0;
    ov06_0223A418(&arg0->unk_00, arg0->unk_B4.value, arg0->unk_B4.value, arg0->unk_B4.value);
    v = 2 * FX32_ONE;
    arg0->unk_D0 = v;
    arg0->unk_D6 = 0;
    arg0->unk_D8 = v >> 1;
}
