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
static void ov22_02258EE4(UnkStruct_ov22_02258EE4 *param0);
void ov22_02259040(UnkStruct_ov22_02258EE4 *param0);
void ov22_02258D7C(UnkStruct_ov22_02258A48 *param0);
void ov22_02258DAC(UnkStruct_ov22_02258A48 *param0);
static void ov22_02258EF8(UnkStruct_ov22_02258A48 *param0, int *param1, int *param2, int *param3, int *param4);
static void ov22_02258F38(UnkStruct_ov22_02258A48 *param0, int *param1, int *param2, int *param3, int *param4);
static void ov22_02259074(UnkStruct_ov22_02258A48 *param0, int param1, int param2);
void ov22_02258B78(UnkStruct_ov22_02258A48 *param0);
void ov22_02258B74(UnkStruct_ov22_02258A48 *param0);
void ov22_02258E5C(UnkStruct_ov22_02258A48 *param0);
static void ov22_02258F4C(UnkStruct_ov22_02258EE4 *param0, int param1, int param2, int param3, int param4, int param5);
static void ov22_02258FC0(SysTask *param0, void *param1);

void ov22_022589E0(UnkStruct_ov22_02258A48 *param0, UnkStruct_ov22_02257964 *param1, UnkStruct_ov22_02257F50 *param2, UnkStruct_ov22_0225A0E4 *param3, UnkStruct_ov22_0225A428 *param4, BOOL param5);

void ov22_02258A34(UnkStruct_ov22_02258A48 *param0);

void ov22_02258A48(UnkStruct_ov22_02258A48 *param0)
{
    UnkStruct_ov22_02258EE4 *v0 = param0->unk_00;
    UnkStruct_ov22_02259560 *v1;
    BOOL v2;
    int v3, v4;
    int v5;
    int v6;

    v2 = ov22_02257BE8(v0->unk_04);

    if (v2) {
        v1 = ov22_02257C20(v0->unk_04, &v3, &v4, v0->unk_00->unk_38);

        if (v1) {
            if (v1->unk_04 == 3) {
                if (v0->unk_2C == 0) {
                    v1 = NULL;
                }
            }
        }

        if (v1 != NULL) {
            if (v1->unk_04 == 0) {
                ov22_02257A80(v0->unk_04, v1);
                v6 = 0;
            } else {
                ov22_022579E8(v1);
                v6 = ov22_022591E0(v1->unk_00);
                ov22_02259648(v1, &v0->unk_24, &v0->unk_28);
            }

            ov22_02257B10(v0->unk_04);
            ov22_02258E88(v0, v1, 1, v3, v4, v6);
            ov22_02255390();
        }
    } else {
        v2 = ov22_022582E8(v0->unk_08);

        if (v2) {
            v1 = ov22_02258320(v0->unk_08, &v3, &v4, v0->unk_00->unk_38);

            if (v1 != NULL) {
                ov22_022581B8(v1);
                ov22_022581EC(v0->unk_08);
                ov22_02258E88(v0, v1, 0, v3, v4, 0);
                ov22_02255390();
            }
        }
    }

    if (v0->unk_10) {
        int v7 = 1515;

        switch (v0->unk_10->unk_04) {
        case 0:
            param0->unk_08 = ov22_02258BB8;
            param0->unk_0C = ov22_02258D4C;
            break;
        case 1:
            param0->unk_08 = ov22_02258B78;
            param0->unk_0C = ov22_02258B74;
            ov22_02258E5C(param0);
            v7 = 1662;
            break;
        case 3:
            param0->unk_08 = ov22_02258D7C;
            param0->unk_0C = ov22_02258DAC;
            break;
        default:
            break;
        }

        Sound_PlayEffect(v7);
        ov22_02259040(v0);
    }
}

void ov22_02258B74(UnkStruct_ov22_02258A48 *param0);

void ov22_02258B78(UnkStruct_ov22_02258A48 *param0);

void ov22_02258BB8(UnkStruct_ov22_02258A48 *param0);

void ov22_02258D4C(UnkStruct_ov22_02258A48 *param0);

void ov22_02258D7C(UnkStruct_ov22_02258A48 *param0);

void ov22_02258DAC(UnkStruct_ov22_02258A48 *param0);

void ov22_02258E5C(UnkStruct_ov22_02258A48 *param0);

void ov22_02258E88(UnkStruct_ov22_02258EE4 *param0, UnkStruct_ov22_02259560 *param1, int param2, int param3, int param4, int param5);

void ov22_02258EE4(UnkStruct_ov22_02258EE4 *param0);

void ov22_02258EF8(UnkStruct_ov22_02258A48 *param0, int *param1, int *param2, int *param3, int *param4);

void ov22_02258F38(UnkStruct_ov22_02258A48 *param0, int *param1, int *param2, int *param3, int *param4);

void ov22_02258F4C(UnkStruct_ov22_02258EE4 *param0, int param1, int param2, int param3, int param4, int param5);

void ov22_02258FC0(SysTask *param0, void *param1);

void ov22_02259040(UnkStruct_ov22_02258EE4 *param0);

void ov22_02259074(UnkStruct_ov22_02258A48 *param0, int param1, int param2);
