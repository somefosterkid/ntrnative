#include <nitro.h>

extern const u32 ov12_0224637C[];
void GF_AssertFail(void);
void ov12_0223E954(void *param0, int param1, u32 param2, fx32 param3, fx32 param4, fx32 param5);

void ov12_0223E9C4(void *param0, u32 param1, int param2)
{
    u32 v0;

    if (param1 >= 33) {
        GF_AssertFail();
    }

    v0 = ov12_0224637C[param1];

    if (param2 == 0) {
        ov12_0223E954(param0, 0, v0, -17700, -5248, FX32_ONE);
        ov12_0223E954(param0, 1, v0, -17700, -5248, FX32_ONE);
    } else {
        ov12_0223E954(param0, 2, v0, -17700, -5248, FX32_ONE);
        ov12_0223E954(param0, 3, v0, -17700, -5248, FX32_ONE);
    }
}
