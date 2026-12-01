#include "global.h"

#include "sys_task.h"
#include "overlay_96_lane_fx.h"

void Heap_Free(void *ptr);

void ov96_021FBE3C(void *ptr);

void ov96_021FBE3C(void *ptr) {
    Heap_Free(ptr);
}

Ov96Digit *ov96_021FBE44(Ov96Digit *param_1, s32 param_2);

Ov96Digit *ov96_021FBE44(Ov96Digit *param_1, s32 param_2) {
    return &param_1[param_2];
}
