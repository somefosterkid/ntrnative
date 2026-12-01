#include "global.h"

#include "constants/heap.h"

#include "heap.h"
#include "overlay_96_lane_fx.h"

Ov96Digit *ov96_021FBE20(s32 param_1, enum HeapID param_2);

Ov96LaneFx *ov96_021FC028(enum HeapID param_1);

Ov96LaneFx *ov96_021FC028(enum HeapID param_1) {
    Ov96LaneFx *dest;
    s32 iVar2;

    dest = Heap_Alloc(param_1, sizeof(Ov96LaneFx));
    MI_CpuFill8(dest, 0, sizeof(Ov96LaneFx));
    iVar2 = 0;
    do {
        dest->sets[iVar2].digits = ov96_021FBE20(4, param_1);
        iVar2 = iVar2 + 1;
    } while (iVar2 < 3);
    return dest;
}
