#include "overlay083/ov83_0223F7F4.h"

#include <nitro.h>
#include <string.h>

#include "overlay083/struct_ov83_0223DB4C_sub1.h"
#include "overlay083/struct_ov83_0223F820.h"
#include "overlay083/struct_ov83_0223F88C.h"
#include "overlay083/struct_ov83_0223F8AC.h"
#include "overlay083/struct_ov83_0223FAAC.h"
#include "overlay083/struct_ov83_0223FBA4.h"
#include "overlay083/struct_ov83_0223FC58.h"
#include "overlay083/struct_ov83_0223FCE8.h"
#include "overlay083/struct_ov83_0223FDB0.h"
#include "overlay083/struct_ov83_0223FDB0_sub1.h"
#include "overlay083/struct_ov83_0223FE50.h"
#include "overlay083/struct_ov83_022401AC.h"

#include "berry_data.h"
#include "heap.h"
#include "int_distance.h"
#include "math_util.h"
#include "poffin.h"
#include "system.h"

s32 ov83_0223F7F4(int param0, int param1, int param2, int param3, int param4, int param5)
{
    int v0;
    int v1;
    s32 v2;
    s32 v3;

    param0 -= param4;
    param1 -= param5;
    param2 -= param4;
    param3 -= param5;

    v3 = ApproximateArcLength(param2, param3, param0, param1, 0);
    v3 = ((v3) * 160);

    return v3;
}

void ov83_0223F820(UnkStruct_ov83_0223F820 *param0)
{
    memset(param0, 0, sizeof(UnkStruct_ov83_0223F820));

    param0->unk_00 = 128;
    param0->unk_04 = 96;
    param0->unk_08 = 128;
    param0->unk_0C = 96;
}

void ov83_0223F83C(UnkStruct_ov83_0223F820 *param0)
{
    s32 v0;

    if (gSystem.touchHeld) {
        param0->unk_00 = gSystem.touchX;
        param0->unk_04 = gSystem.touchY;

        if (param0->unk_14 == 0) {
            param0->unk_08 = param0->unk_00;
            param0->unk_0C = param0->unk_04;
        }
    }

    param0->unk_10 = ov83_0223F7F4(param0->unk_00, param0->unk_04, param0->unk_08, param0->unk_0C, 128, 96);
    param0->unk_08 = param0->unk_00;
    param0->unk_0C = param0->unk_04;
    param0->unk_14 = gSystem.touchHeld;
}

void ov83_0223F88C(UnkStruct_ov83_0223F88C *param0, UnkStruct_ov83_0223F820 *param1)
{
    param0->unk_00 = param1->unk_00;
    param0->unk_01 = param1->unk_04;

    if (param1->unk_10 < 0) {
        param0->unk_02 = (-param1->unk_10);
        param0->unk_04 = 1;
    } else {
        param0->unk_02 = param1->unk_10;
        param0->unk_04 = 0;
    }
}

extern const u8 Unk_ov83_02240590[3];

extern const u16 Unk_ov83_0224059C[3];

u32 ov83_0223F8AC(UnkStruct_ov83_0223F8AC *param0, int param1, int param2)
{
    fx32 v0;
    u32 v1;
    u32 v2;
    u32 v3 = CalcDistance2D(
        param1, param2, 128, 96);

    if (param0->unk_0C >= 0) {
        v1 = param0->unk_0C;
    } else {
        v1 = -param0->unk_0C;
    }

    v0 = ov83_0223FB68(v1, param0->unk_00);
    v2 = FX_Mul(v0, 64 * FX32_ONE) >> FX32_SHIFT;
    v2 += 8;

    if (v3 < 16) {
        return 1;
    } else if (v3 > v2) {
        return 2;
    }

    return 0;
}

u16 ov83_0223F900(UnkStruct_ov83_0223F8AC *param0, const UnkStruct_ov83_0223FE50 *param1, u32 param2, u32 param3)
{
    int v0;
    s32 v1;
    s32 v2;
    int v3;
    fx32 v4;
    s32 v5;
    u16 v6;
    u32 v7;

    param0->unk_10 = 1;
    v1 = 0;

    for (v0 = 0; v0 < param2; v0++) {
        v3 = param1->unk_130[v0];
        v7 = ov83_0223F8AC(param0, param1->unk_90[v3].unk_00.unk_00, param1->unk_90[v3].unk_00.unk_01);

        switch (v7) {
        case 0:
            v6 = param1->unk_90[v3].unk_00.unk_02;
            break;
        case 1:
            v6 = param1->unk_90[v3].unk_00.unk_02 / 2;
            param0->unk_10 = 0;
            break;
        case 2:
            v6 = 0;
            param0->unk_10 = 0;
            break;
        }

        if (param1->unk_90[v3].unk_00.unk_04 == 0) {
            v1 += v6;
        } else {
            v1 -= v6;
        }
    }

    v2 = param2;
    v1 = v1 / v2;
    v4 = FX_Div(Unk_ov83_02240590[param0->unk_00] * FX32_ONE, 204 * FX32_ONE);
    v1 = FX_Mul(v1 * FX32_ONE, v4) >> FX32_SHIFT;

    param0->unk_0C += v1;

    if (param0->unk_0C > 0) {
        param0->unk_0C -= Unk_ov83_0224059C[param0->unk_00];

        if (param0->unk_0C < 0) {
            param0->unk_0C = 0;
        }
    } else if (param0->unk_0C < 0) {
        param0->unk_0C += Unk_ov83_0224059C[param0->unk_00];

        if (param0->unk_0C > 0) {
            param0->unk_0C = 0;
        }
    }

    if (param0->unk_0C > 3640) {
        param0->unk_0C = 3640;
    } else if (param0->unk_0C < -3640) {
        param0->unk_0C = -3640;
    }

    v5 = param0->unk_08;
    param0->unk_08 += CalcRadialAngle(68, ((param0->unk_0C) / 160));

    if (((param3 == 0) && (param0->unk_0C >= 0)) || ((param3 == 1) && (param0->unk_0C < 0))) {
        if (param3 == 0) {
            if ((v5 & 0xffff) > (param0->unk_08 & 0xffff)) {
                param0->unk_04++;
            }
        } else {
            if ((v5 & 0xffff) < (param0->unk_08 & 0xffff)) {
                param0->unk_04++;
            }
        }
    }

    return param0->unk_08 & 0xffff;
}

u16 ov83_0223FA84(const UnkStruct_ov83_0223F8AC *param0)
{
    return param0->unk_08 & 0xffff;
}

u32 ov83_0223FA8C(const UnkStruct_ov83_0223F8AC *param0)
{
    return param0->unk_04;
}

void ov83_0223FA90(UnkStruct_ov83_0223F8AC *param0, int param1)
{
    GF_ASSERT(param1 < 3);
    param0->unk_00 = param1;
    param0->unk_04 = 0;
}

s32 ov83_0223FAA8(const UnkStruct_ov83_0223F8AC *param0)
{
    return param0->unk_0C;
}

void ov83_0223FAAC(UnkStruct_ov83_0223FAAC *param0, s32 param1, int param2)
{
    param0->unk_18 = 0;
    param0->unk_10 = 0;

    if (ov83_0223FB30(param1, param2)) {
        param0->unk_0C++;

        if (param0->unk_0C >= 30) {
            if (param0->unk_04 < 9999) {
                param0->unk_04++;
            }

            param0->unk_18 = 1;
            param0->unk_0C = 0;
        }

        param0->unk_14 = 0;
    } else if (ov83_0223FB50(param1, param2)) {
        param0->unk_08++;

        if (param0->unk_08 >= (30 * 3)) {
            param0->unk_08 = 0;

            if (param0->unk_14 == 0) {
                param0->unk_10 = 2;
                param0->unk_14 = 1;
            } else {
                param0->unk_10 = 1;

                if (param0->unk_00 < 9999) {
                    param0->unk_00++;
                }
            }
        }
    } else {
        param0->unk_14 = 0;
    }
}

BOOL ov83_0223FB30(s32 param0, int param1)
{
    int v0 = MATH_IAbs(param0);

    if (param1 == 2) {
        return 0;
    }

    if (v0 >= 3640) {
        return 1;
    }

    return 0;
}

BOOL ov83_0223FB50(s32 param0, int param1)
{
    int v0 = MATH_IAbs(param0);

    if (v0 <= 910) {
        return 1;
    }

    return 0;
}

fx32 ov83_0223FB68(u16 param0, int param1)
{
    fx32 v0;
    fx32 v1;
    s32 v2 = param0 - 910;

    if (v2 < 0) {
        v2 = 0;
    }

    v0 = FX_Mul((FX32_CONST(0.25f)), v2 * FX32_ONE);
    v1 = FX_Div(v0, (3640 - 910) * FX32_ONE);

    return v1 + FX32_ONE;
}

void ov83_0223FBA4(UnkStruct_ov83_0223FBA4 *param0)
{
    memset(param0, 0, sizeof(UnkStruct_ov83_0223FBA4));
    param0->unk_08 = 2;
    param0->unk_04 = -1;
}

void ov83_0223FBBC(UnkStruct_ov83_0223FBA4 *param0, int param1, s32 param2, BOOL param3);

BOOL ov83_0223FC3C(const UnkStruct_ov83_0223FBA4 *param0, s32 param1);

BOOL ov83_0223FC58(UnkStruct_ov83_0223FC58 *param0, UnkStruct_ov83_0223F8AC *param1);

void ov83_0223FCE8(UnkStruct_ov83_0223FDB0_sub1 *param0, const UnkStruct_ov83_0223FE50 *param1, int param2, s32 param3, int param4, BOOL param5, BOOL param6);

void ov83_0223FDB0(UnkStruct_ov83_0223FDB0 *param0);

BOOL ov83_0223FDD8(UnkStruct_ov83_0223FDB0 *param0, const UnkStruct_ov83_0223FE50 *param1, u32 param2);

void ov83_0223FE50(UnkStruct_ov83_0223FDB0 *param0, UnkStruct_ov83_0223FE50 *param1, int param2);

void ov83_0223FEC0(UnkStruct_ov83_0223FDB0 *param0, UnkStruct_ov83_0223FE50 *param1, int param2);

void ov83_0223FF44(UnkStruct_ov83_0223FDB0 *param0, UnkStruct_ov83_0223FCE8 *param1, int param2);

void ov83_0223FFA0(UnkStruct_ov83_0223FDB0 *param0);

extern const u8 Unk_ov83_02240598[4];

int ov83_0223FFA8(u32 param0, u32 param1);

void ov83_0223FFD4(UnkStruct_ov83_0223FDB0 *param0, Poffin *param1, const UnkStruct_ov83_0223FE50 *param2, u32 param3, u32 param4);

void ov83_022401AC(UnkStruct_ov83_0223FDB0 *param0, UnkStruct_ov83_0223FE50 *param1, int param2);
