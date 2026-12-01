#include "global.h"

#include "overlay_96_unk_struct_ov96_022107f0.h"

void ov96_02210AE0(Ov96JumpCell *, int, int);

void ov96_022108EC(Ov96JumpRow *arg0, s32 arg1, s32 arg2);

void ov96_022108EC(Ov96JumpRow *arg0, s32 arg1, s32 arg2) {
    s32 v0;
    Ov96JumpCell *v1;

    v1 = &arg0->cells[0];
    v0 = 0;
    do {
        ov96_02210AE0(v1, arg1, arg2);
        v0 += 1;
        v1 += 1;
    } while (v0 < 3);
}
