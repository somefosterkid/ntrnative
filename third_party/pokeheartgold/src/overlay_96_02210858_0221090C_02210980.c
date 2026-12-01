#include "global.h"

#include "overlay_96_unk_struct_ov96_022107f0.h"

void ov96_0221090C(Ov96JumpCell *param0);

void ov96_02210980(Ov96JumpCell *param0, void *param1, int param2);

void ov96_02210980(Ov96JumpCell *param0, void *param1, int param2) {
    u8 v0 = param2 / 3;
    u8 v1 = param2 % 3;

    param0->course = param1;
    param0->unkC_3 = v0;
    param0->unkC_5 = v1;
    param0->timer = v0 * 2 + v1 * 8;
    param0->unk_10 = v0 * 2 + v1 * 8;
    ov96_0221090C(param0);
}
