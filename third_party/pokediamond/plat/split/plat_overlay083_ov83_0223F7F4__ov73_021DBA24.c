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

s32 ov83_0223F7F4(int param0, int param1, int param2, int param3, int param4, int param5);

void ov83_0223F820(UnkStruct_ov83_0223F820 *param0);

void ov83_0223F83C(UnkStruct_ov83_0223F820 *param0);

void ov83_0223F88C(UnkStruct_ov83_0223F88C *param0, UnkStruct_ov83_0223F820 *param1);

extern const u8 Unk_ov83_02240590[3];

extern const u16 Unk_ov83_0224059C[3];

u32 ov83_0223F8AC(UnkStruct_ov83_0223F8AC *param0, int param1, int param2);

u16 ov83_0223F900(UnkStruct_ov83_0223F8AC *param0, const UnkStruct_ov83_0223FE50 *param1, u32 param2, u32 param3);

u16 ov83_0223FA84(const UnkStruct_ov83_0223F8AC *param0);

u32 ov83_0223FA8C(const UnkStruct_ov83_0223F8AC *param0);

void ov83_0223FA90(UnkStruct_ov83_0223F8AC *param0, int param1);

s32 ov83_0223FAA8(const UnkStruct_ov83_0223F8AC *param0);

void ov83_0223FAAC(UnkStruct_ov83_0223FAAC *param0, s32 param1, int param2);

BOOL ov83_0223FB30(s32 param0, int param1);

BOOL ov83_0223FB50(s32 param0, int param1);

fx32 ov83_0223FB68(u16 param0, int param1);

void ov83_0223FBA4(UnkStruct_ov83_0223FBA4 *param0);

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

void ov83_0223FFD4(UnkStruct_ov83_0223FDB0 *param0, Poffin *param1, const UnkStruct_ov83_0223FE50 *param2, u32 param3, u32 param4)
{
    BerryData *v0;
    int v1, v2;
    const UnkStruct_ov83_0223DB4C_sub1 *v3 = param2->unk_34.unk_00;
    s32 v4[5] = { 0, 0, 0, 0, 0 };
    s32 v5 = 0;
    s32 v6[5];
    s32 v7;
    int v8;
    int v9;
    BOOL v10;
    int v11;
    int v12;
    int v13;
    int v14;
    int v15;
    u8 v16[5];
    int v17, v18;

    v9 = 0;

    for (v1 = 0; v1 < param3; v1++) {
        v17 = param2->unk_130[v1];
        v0 = BerryData_LoadDataByItemID(v3[v17].unk_00, param4);

        v8 = 0;

        for (v2 = 0; v2 < param3; v2++) {
            v18 = param2->unk_130[v2];

            if (v3[v17].unk_00 == v3[v18].unk_00) {
                v8++;
            }
        }

        if (v8 > v9) {
            v9 = v8;
        }

        for (v2 = 0; v2 < 5; v2++) {
            v4[v2] += BerryData_GetAttribute(v0, 5 + v2);
        }

        v5 += BerryData_GetAttribute(v0, 10);

        Heap_Free(v0);
    }

    if ((v9 >= 2) && (param3 > 1)) {
        v10 = 1;
    } else {
        v10 = 0;
    }

    v7 = (v5 / param3) - param3;
    v13 = 0;

    for (v1 = 0; v1 < 5; v1++) {
        v11 = (v1 + 1) % 5;
        v6[v1] = v4[v1] - v4[v11];

        if (v6[v1] < 0) {
            v13++;
        }
    }

    for (v1 = 0; v1 < 5; v1++) {
        v6[v1] -= v13;
    }

    if (v13 >= 4) {
        v10 = 1;
    }

    v14 = (((20 * 30) * 3) * 1000) / param0->unk_00;

    if ((v14 % 10) >= 5) {
        v14 += 10;
    }

    v14 /= 10;

    for (v1 = 0; v1 < 5; v1++) {
        v15 = v6[v1] * v14;

        if ((v15 % 100) >= 50) {
            v15 += 100;
        }

        v15 = v15 / 100;
        v6[v1] = v15 - (param0->unk_30.unk_00 + param0->unk_30.unk_04);

        if (v6[v1] < 0) {
            v6[v1] = 0;
        }
    }

    if (param3 > 1) {
        v12 = ov83_0223FFA8(param0->unk_58.unk_00, param3);

        if (v12 > 10) {
            v12 = 10;
        }

        v7 -= v12;
    }

    if (v7 < 15) {
        v7 = 15;
    }

    for (v1 = 0; v1 < 5; v1++) {
        v16[v1] = v6[v1];
    }

    param0->unk_04 = Poffin_MakePoffin(param1, v16, v7, v10);
    param0->unk_08 = Poffin_CalcLevel(param1);
}

void ov83_022401AC(UnkStruct_ov83_0223FDB0 *param0, UnkStruct_ov83_0223FE50 *param1, int param2)
{
    UnkStruct_ov83_022401AC *v0 = &param1->unk_20;
    int v1;

    v0->unk_00 = param0->unk_30.unk_04;
    v0->unk_04 = param0->unk_30.unk_00;
    v0->unk_08 = ov83_0223FFA8(param0->unk_58.unk_00, param2);
    v0->unk_0C = param0->unk_04;
    v0->unk_0D = param0->unk_08;

    v1 = param0->unk_00;
    v0->unk_0E = v1 / (60 * 30);
    v1 -= v0->unk_0E * (60 * 30);
    v0->unk_0F = v1 / 30;
    v1 -= v0->unk_0F * 30;
    v0->unk_10 = (100 * v1) / 30;
}
