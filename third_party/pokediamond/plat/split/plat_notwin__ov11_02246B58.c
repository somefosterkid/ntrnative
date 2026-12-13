/* ov11_02246B58: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "math_util.h"

extern u8 ov11_0225E378[];
extern u8 ov11_0225E379[];
extern u8 ov11_0225E37A[];

s32 ov11_02246B58(u32 arg0, u8 *arg1, u8 *arg2, u8 *arg3)
{
    s32 ret = 1;
    u32 i = arg0;
    if (i >= 0x70U) {
        i = LCRNG_Next() % 112U;
        ret = 0;
    }
    *arg1 = ov11_0225E378[i * 3];
    *arg2 = ov11_0225E379[i * 3];
    *arg3 = ov11_0225E37A[i * 3];
    return ret;
}
