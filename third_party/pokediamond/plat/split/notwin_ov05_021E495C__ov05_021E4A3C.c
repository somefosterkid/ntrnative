#include <nitro.h>

fx32 ov05_021E4A3C(fx32 param0, int param1, int param2)
{
    return param1 + (FX_Mul(param2 << FX32_SHIFT, param0) >> FX32_SHIFT);
}
