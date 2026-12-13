#include "overlay022/ov22_022589E0.h"

#include <nitro.h>
#include <string.h>

#include "overlay022/ov22_02255094.h"
#include "overlay022/ov22_022578F4.h"
#include "overlay022/ov22_02257F50.h"
#include "overlay022/ov22_022588F0.h"
#include "overlay022/ov22_02259098.h"
#include "overlay022/ov22_02259560.h"
#include "overlay022/ov22_0225A428.h"
#include "overlay022/struct_ov22_02255040.h"
#include "overlay022/struct_ov22_02257964.h"
#include "overlay022/struct_ov22_02257F50.h"
#include "overlay022/struct_ov22_02258A48.h"
#include "overlay022/struct_ov22_02259560.h"
#include "overlay022/struct_ov22_0225A0E4.h"
#include "overlay022/struct_ov22_0225A428.h"

#include "heap.h"
#include "math_util.h"
#include "sound_playback.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"
#include "system.h"

typedef struct {
    UnkStruct_ov22_0225A0E4 *unk_00;
    UnkStruct_ov22_02257964 *unk_04;
    UnkStruct_ov22_02257F50 *unk_08;
    UnkStruct_ov22_0225A428 *unk_0C;
    UnkStruct_ov22_02259560 *unk_10;
    int unk_14;
    int unk_18;
    s16 unk_1C;
    s16 unk_1E;
    u8 unk_20;
    u8 unk_21;
    int unk_24;
    int unk_28;
    BOOL unk_2C;
    u32 unk_30;
} UnkStruct_ov22_02258EE4;

typedef struct {
    UnkStruct_ov22_02257F50 *unk_00;
    UnkStruct_ov22_02259560 *unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int *unk_24;
    u32 *unk_28;
} UnkStruct_ov22_02258FC0;

void ov22_02258A48(UnkStruct_ov22_02258A48 *param0);
void ov22_02258BB8(UnkStruct_ov22_02258A48 *param0);
void ov22_02258D4C(UnkStruct_ov22_02258A48 *param0);
void ov22_02258E88(UnkStruct_ov22_02258EE4 *param0, UnkStruct_ov22_02259560 *param1, int param2, int param3, int param4, int param5);
void ov22_02258EE4(UnkStruct_ov22_02258EE4 *param0);
void ov22_02259040(UnkStruct_ov22_02258EE4 *param0);
void ov22_02258D7C(UnkStruct_ov22_02258A48 *param0);
void ov22_02258DAC(UnkStruct_ov22_02258A48 *param0);
void ov22_02258EF8(UnkStruct_ov22_02258A48 *param0, int *param1, int *param2, int *param3, int *param4);
void ov22_02258F38(UnkStruct_ov22_02258A48 *param0, int *param1, int *param2, int *param3, int *param4);
void ov22_02259074(UnkStruct_ov22_02258A48 *param0, int param1, int param2);
void ov22_02258B78(UnkStruct_ov22_02258A48 *param0);
void ov22_02258B74(UnkStruct_ov22_02258A48 *param0);
void ov22_02258E5C(UnkStruct_ov22_02258A48 *param0);
void ov22_02258F4C(UnkStruct_ov22_02258EE4 *param0, int param1, int param2, int param3, int param4, int param5);
void ov22_02258FC0(SysTask *param0, void *param1);

void ov22_022589E0(UnkStruct_ov22_02258A48 *param0, UnkStruct_ov22_02257964 *param1, UnkStruct_ov22_02257F50 *param2, UnkStruct_ov22_0225A0E4 *param3, UnkStruct_ov22_0225A428 *param4, BOOL param5);

void ov22_02258A34(UnkStruct_ov22_02258A48 *param0);

void ov22_02258A48(UnkStruct_ov22_02258A48 *param0);

void ov22_02258B74(UnkStruct_ov22_02258A48 *param0);

void ov22_02258B78(UnkStruct_ov22_02258A48 *param0);

void ov22_02258BB8(UnkStruct_ov22_02258A48 *param0);

void ov22_02258D4C(UnkStruct_ov22_02258A48 *param0);

void ov22_02258D7C(UnkStruct_ov22_02258A48 *param0);

void ov22_02258DAC(UnkStruct_ov22_02258A48 *param0);

void ov22_02258E5C(UnkStruct_ov22_02258A48 *param0)
{
    UnkStruct_ov22_02258EE4 *v0 = param0->unk_00;
    UnkStruct_ov22_02255040 *v1;
    int v2;

    if (v0->unk_10) {
        GF_ASSERT(v0->unk_10->unk_04 == 1);

        v1 = v0->unk_10->unk_00;

        ov22_02257CD4(v0->unk_04);
        ov22_02257C88(v0->unk_04, v1->unk_00, HEAP_ID_14);
    }
}

void ov22_02258E88(UnkStruct_ov22_02258EE4 *param0, UnkStruct_ov22_02259560 *param1, int param2, int param3, int param4, int param5)
{
    int v0, v1;

    ov22_02259648(param1, &v0, &v1);

    param0->unk_10 = param1;
    param0->unk_1C = v0;
    param0->unk_1E = v1;
    param0->unk_20 = param2;
    param0->unk_14 = param3;
    param0->unk_18 = param4;

    if (param2 == 0) {
        param0->unk_21 = ov22_02258424(param0->unk_08, param0->unk_10->unk_04);
    } else {
        param0->unk_21 = 0;
    }

    param0->unk_30 = 1;

    ov22_02259560(param1, param5);
}

void ov22_02258EE4(UnkStruct_ov22_02258EE4 *param0)
{
    param0->unk_10 = NULL;
    param0->unk_1C = 0;
    param0->unk_1E = 0;
    param0->unk_20 = 0;
    param0->unk_21 = 0;
}

void ov22_02258EF8(UnkStruct_ov22_02258A48 *param0, int *param1, int *param2, int *param3, int *param4)
{
    UnkStruct_ov22_02258EE4 *v0 = param0->unk_00;
    int v1, v2;
    int v3, v4;

    ov22_02259698(v0->unk_10, &v1, &v2);
    ov22_02259648(v0->unk_10, &v3, &v4);

    *param1 = v4;
    *param2 = v4 + v2;
    *param3 = v3;
    *param4 = v3 + v1;
}

void ov22_02258F38(UnkStruct_ov22_02258A48 *param0, int *param1, int *param2, int *param3, int *param4)
{
    UnkStruct_ov22_02258EE4 *v0 = param0->unk_00;

    ov22_02259724(v0->unk_10, param1, param2, param3, param4);
}

void ov22_02258F4C(UnkStruct_ov22_02258EE4 *param0, int param1, int param2, int param3, int param4, int param5)
{
    SysTask *v0;
    UnkStruct_ov22_02258FC0 *v1;
    int v2, v3;

    v0 = SysTask_StartAndAllocateParam(ov22_02258FC0, sizeof(UnkStruct_ov22_02258FC0), 0, 13);
    v1 = SysTask_GetParam(v0);

    v1->unk_00 = param0->unk_08;
    v1->unk_04 = param0->unk_10;
    v1->unk_20 = param1;
    v1->unk_10 = param2;
    v1->unk_14 = param3;
    v1->unk_18 = param4;
    v1->unk_1C = param5;
    v1->unk_24 = &param0->unk_08->unk_00.unk_3C;
    v1->unk_28 = &param0->unk_30;

    ov22_02259648(param0->unk_10, &v2, &v3);

    v1->unk_08 = (v1->unk_10 - v2) / param1;
    v1->unk_0C = (v1->unk_14 - v3) / param1;

    param0->unk_30 = 0;
}

void ov22_02258FC0(SysTask *param0, void *param1);

void ov22_02259040(UnkStruct_ov22_02258EE4 *param0);

void ov22_02259074(UnkStruct_ov22_02258A48 *param0, int param1, int param2);
