#include "global.h"

#include "pokeathlon/pokeathlon.h"
#include "sys_task.h"
#include "overlay_96_rd_runner.h"


void Heap_Free(void *ptr);

void ov96_02219FDC(Ov96RdRunnerPool *ptr);

void ov96_0221A400(Ov96RdRunner *);
void ov96_02219FE4(Ov96RdRunnerPool *arg0);
void ov96_0221A00C(Ov96RdRunner *dest, s32 arg1, PokeathlonCourseData *arg2);
u32 ov96_0221A034(VecFx32 *param_1, VecFx32 *param_2, s32 param_3);
s32 ov96_02215FA0(VecFx32 *);
s32 ov96_0221A05C(VecFx32 *arg0, VecFx32 *arg1, s32 arg2);

void ov96_02219FDC(Ov96RdRunnerPool *ptr) {
    Heap_Free(ptr);
}

void ov96_02219FE4(Ov96RdRunnerPool *arg0) {
    s32 v0;
    Ov96RdRunner *v1;

    v0 = 0;
    if ((s32)arg0->count > 0) {
        v1 = &arg0->runners[0];
        do {
            ov96_0221A400(v1);
            v0 += 1;
            v1++;
        } while (v0 < (s32)arg0->count);
    }
}

void ov96_0221A00C(Ov96RdRunner *dest, s32 arg1, PokeathlonCourseData *arg2) {
    MI_CpuFill8(dest, 0U, sizeof(Ov96RdRunner));
    dest->data = arg2;
    dest->idx = arg1;
    dest->unk8_2 = 0;
}

u32 ov96_0221A034(VecFx32 *param_1, VecFx32 *param_2, s32 param_3) {
    fx32 fVar1;
    VecFx32 VStack_18;

    VEC_Subtract(param_2, param_1, &VStack_18);
    fVar1 = VEC_Mag(&VStack_18);
    if (fVar1 <= param_3) {
        return 1;
    }
    return 0;
}

s32 ov96_0221A05C(VecFx32 *b, VecFx32 *a, s32 arg2) {
    VecFx32 v0;

    VEC_Subtract(a, b, &v0);
    VEC_Normalize(&v0, &v0);
    if (arg2 == ov96_02215FA0(&v0)) {
        return 1;
    }
    return 0;
}
