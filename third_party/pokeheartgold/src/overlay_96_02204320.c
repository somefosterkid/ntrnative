#include "global.h"

#include "constants/heap.h"

#include "heap.h"
#include "math_util.h"
#include "overlay_96_unk_struct_ov96_022044a0.h"

void ov96_02204320(s32 arg0, VecFx32 *arg1);

void ov96_02204320(s32 arg0, VecFx32 *arg1) {
    MtxFx43 v0;
    int v1;

    v1 = ((s32)(u16)(0xB6 * (arg0 - ((s32)LCRandom() % (s32)(arg0 * 2)))) >> 4) * 2;
    MTX_RotY43_(&v0, (s32)FX_SinCosTable_[v1], (s32)FX_SinCosTable_[v1 + 1]);
    MTX_MultVec43(arg1, &v0, arg1);
}

UnkStruct_ov96_022044A0 *ov96_02204364(enum HeapID param_1, s8 param_2);

UnkStruct_ov96_022044A0 *ov96_02204364(enum HeapID param_1, s8 param_2) {
    UnkStruct_ov96_022044A0 *dest;

    dest = Heap_Alloc(param_1, sizeof(UnkStruct_ov96_022044A0));
    MI_CpuFill8(dest, 0, sizeof(UnkStruct_ov96_022044A0));
    dest->unk_C4 = param_2;
    dest->unk_C9 = 4 - param_2;
    dest->unk_C8 = dest->unk_C9;
    dest->unk_C7 = 0x28;
    dest->unk_C6 = dest->unk_C7;
    return dest;
}
