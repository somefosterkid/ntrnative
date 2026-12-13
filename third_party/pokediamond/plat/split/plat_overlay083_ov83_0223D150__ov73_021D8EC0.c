#include "pch/global_pch.h"
#define ov83_0223B774 ov73_021D768C
#define ov83_0223D4B4 ov73_021D9084
#define ov83_0223D508 ov73_021D90D0
#define ov83_0223D570 ov73_021D910C
#define ov83_0223FF44 ov73_021DB994
#include "pch/global_pch.h"
#include "overlay083/ov83_0223D150.h"

#include <nitro.h>
#include <string.h>

#include "overlay083/ov83_0223B5A0.h"
#include "overlay083/ov83_0223D144.h"
#include "overlay083/ov83_0223D4CC.h"
#include "overlay083/ov83_0223F7F4.h"
#include "overlay083/struct_ov83_0223B784.h"
#include "overlay083/struct_ov83_0223D2E8.h"
#include "overlay083/struct_ov83_0223DB4C.h"
#include "overlay083/struct_ov83_0223DB4C_sub1.h"
#include "overlay083/struct_ov83_0223F88C.h"
#include "overlay083/struct_ov83_0223FCE8.h"
#include "overlay083/struct_ov83_022401AC.h"

#include "communication_information.h"
#include "communication_system.h"
#include "trainer_info.h"

void ov73_021D8DF4(UnkStruct_ov83_0223B784 *param0, TrainerInfo *param1);

void ov83_0223D1EC(UnkStruct_ov83_0223B784 *param0);

void ov83_0223D204(int param0, int param1, void *param2, void *param3);

void ov83_0223D210(int param0, int param1, void *param2, void *param3);

void ov73_021D8EC0(int param0, int param1, void *param2, void *param3)
{
    UnkStruct_ov83_0223B784 *v0 = param3;

    memcpy(&v0->unk_1494.unk_6C, param2, param1);
    v0->unk_1494.unk_90[0].unk_08 = v0->unk_1494.unk_6C.unk_10;
    ov83_0223B774(v0, 5);
}

void ov73_021D8EFC(int param0, int param1, void *param2, void *param3)
{
    UnkStruct_ov83_0223B784 *v0 = param3;
    int v1;
    int v2;

    if (ov83_0223D570(v0->unk_148C) == 0) {
        memcpy(&v0->unk_1494.unk_114[param0], param2, param1);
        v0->unk_1494.unk_124[param0] = 1;
        v0->unk_1494.unk_34.unk_00[param0] = v0->unk_1494.unk_114[param0];
        v2 = 0;

        for (v1 = 0; v1 < 4; v1++) {
            if (v0->unk_1494.unk_124[v1] == 1) {
                v2++;
            }
        }

        if (v2 >= v0->unk_1488) {
            ov83_0223FF44(&v0->unk_34C, &v0->unk_1494.unk_34.unk_10, v0->unk_1488);
            ov83_0223D508(24, &v0->unk_1494.unk_34, ov83_0223D4B4(), v0->unk_148C);
        }
    }
}

void ov83_0223D2E8(int param0, int param1, void *param2, void *param3);

void ov83_0223D354(int param0, int param1, void *param2, void *param3);

void ov83_0223D3A8(int param0, int param1, void *param2, void *param3);

void ov73_021D8FA8(int param0, int param1, void *param2, void *param3);

void ov73_021D8FC8(int param0, int param1, void *param2, void *param3);

void ov73_021D8FE0(int param0, int param1, void *param2, void *param3);

void ov73_021D9000(int param0, int param1, void *param2, void *param3);

int ov83_0223D4AC(void);

int ov83_0223D4B0(void);

int ov83_0223D4B4(void);

int ov83_0223D4B8(void);

int ov83_0223D4BC(void);

int ov83_0223D4C0(void);

int ov83_0223D4C4(void);

int ov83_0223D4C8(void);
