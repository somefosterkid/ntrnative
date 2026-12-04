#include "global.h"

typedef void (*ov96_0221D9A0_Fn)(void *, u32, void *, u32);

extern ov96_0221D9A0_Fn ov96_0221D9A0[];

void ov96_0221A56C(void *param_1, u32 param_2);

void ov96_0221A56C(void *param_1, u32 param_2) {
    ov96_0221D9A0_Fn fn = ov96_0221D9A0[param_2];

    fn(param_1, param_2, fn, param_2 << 2);
}
