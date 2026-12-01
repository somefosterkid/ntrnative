#include "global.h"

#include "overlay_96_unk_struct_ov96_022107f0.h"

#include "math_util.h"

extern u8 ov96_0221D1B0[][2];

extern s16 ov96_0221D1C4[][3][2];

void ov96_0221090C(Ov96JumpCell *arg0);

void ov96_0221090C(Ov96JumpCell *arg0) {
    u32 idx = arg0->unkC_5;
    arg0->unk_6 = ov96_0221D1B0[idx][0] + MTRandom() % ov96_0221D1B0[idx][1];
    arg0->unk_6 *= 8;
    arg0->unk_8 = ov96_0221D1C4[arg0->unkC_3][arg0->unkC_5][0];
    arg0->unk_8 += ((MTRandom() % 5) - 2) * 8;
    arg0->flag = 0;
    arg0->state = 0;
}
