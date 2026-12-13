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

void ov83_0223FCE8(UnkStruct_ov83_0223FDB0_sub1 *param0, const UnkStruct_ov83_0223FE50 *param1, int param2, s32 param3, int param4, BOOL param5, BOOL param6)
{
    u32 v0;
    const UnkStruct_ov83_0223FCE8 *v1 = &param1->unk_90[0].unk_08;
    const UnkStruct_ov83_0223F88C *v2;
    int v3;
    int v4;

    param0->unk_0C = 0;

    if ((ov83_0223FB50(param3, param4) == 1) || (ov83_0223FB30(param3, param4) == 1) || (param5 == 0)) {
        param0->unk_04 = 0;
        param0->unk_08 = 0;
        return;
    }

    if (param2 <= 1) {
        param0->unk_04 = 0;
        param0->unk_08 = 0;
        return;
    }

    if (param6 == 1) {
        return;
    }

    for (v3 = 0; v3 < param2; v3++) {
        v4 = param1->unk_130[v3];
        v2 = &param1->unk_90[v4].unk_00;

        if (v2->unk_02 <= 600) {
            return;
        }
    }

    for (v3 = 1; v3 < param2; v3++) {
        v4 = param1->unk_130[v3];
        v0 = CalcDistance2D(v1->unk_00[0], v1->unk_04[0], v1->unk_00[v4], v1->unk_04[v4]);

        if (v0 > 32) {
            param0->unk_04 = 0;
            param0->unk_08 = 0;
            return;
        }
    }

    if (param0->unk_04 < 4) {
        param0->unk_04++;
    } else {
        if ((param0->unk_00 % 1) == 0) {
            param0->unk_0C = 1;
        }

        param0->unk_00++;
        param0->unk_08 = 1;
    }
}

void ov83_0223FDB0(UnkStruct_ov83_0223FDB0 *param0)
{
    memset(param0, 0, sizeof(UnkStruct_ov83_0223FDB0));
    ov83_0223FBA4(&param0->unk_0C);
    param0->unk_4C.unk_04 = 31;
    ov83_0223FBBC(&param0->unk_0C, 0, 0, 0);
}

BOOL ov83_0223FDD8(UnkStruct_ov83_0223FDB0 *param0, const UnkStruct_ov83_0223FE50 *param1, u32 param2);

void ov83_0223FE50(UnkStruct_ov83_0223FDB0 *param0, UnkStruct_ov83_0223FE50 *param1, int param2);

void ov83_0223FEC0(UnkStruct_ov83_0223FDB0 *param0, UnkStruct_ov83_0223FE50 *param1, int param2);

void ov83_0223FF44(UnkStruct_ov83_0223FDB0 *param0, UnkStruct_ov83_0223FCE8 *param1, int param2);

void ov83_0223FFA0(UnkStruct_ov83_0223FDB0 *param0);

extern const u8 Unk_ov83_02240598[4];

int ov83_0223FFA8(u32 param0, u32 param1);

void ov83_0223FFD4(UnkStruct_ov83_0223FDB0 *param0, Poffin *param1, const UnkStruct_ov83_0223FE50 *param2, u32 param3, u32 param4);

void ov83_022401AC(UnkStruct_ov83_0223FDB0 *param0, UnkStruct_ov83_0223FE50 *param1, int param2);
