#include "names/plat_overlay022_ov22_022589E0__ov17_021DB038.h"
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

void ov22_02258E5C(UnkStruct_ov22_02258A48 *param0);

void ov22_02258E88(UnkStruct_ov22_02258EE4 *param0, UnkStruct_ov22_02259560 *param1, int param2, int param3, int param4, int param5);

void ov22_02258EE4(UnkStruct_ov22_02258EE4 *param0);

void ov22_02258EF8(UnkStruct_ov22_02258A48 *param0, int *param1, int *param2, int *param3, int *param4);

void ov22_02258F38(UnkStruct_ov22_02258A48 *param0, int *param1, int *param2, int *param3, int *param4);

void ov22_02258F4C(UnkStruct_ov22_02258EE4 *param0, int param1, int param2, int param3, int param4, int param5);

void ov22_02258FC0(SysTask *param0, void *param1);

void ov22_02259040(UnkStruct_ov22_02258EE4 *param0);

void ov22_02259074(UnkStruct_ov22_02258A48 *param0, int param1, int param2);

#include "../notwin/ov17_021DBC20.h"

/* D/P ov17_021DB404: Platinum ov22_02258DAC (global in D/P); the D/P ov17_021DBC20 returns one offset pair (Platinum ov22_022596B0 two) */
void ov17_021DB404(UnkStruct_ov22_02258A48 *param0)
{
    UnkStruct_ov22_02258EE4 *v0 = param0->unk_00;
    int v1, v2;
    int v3, v4;
    int v5, v6;
    int v7, v8;

    if (v0->unk_10 != NULL) {
        if ((gSystem.touchX != 0xffff) && (gSystem.touchX != 0xffff)) {
            ov17_021DBC20(v0->unk_10, &v7, &v8);
            ov22_02259698(v0->unk_10, &v1, &v2);

            v3 = gSystem.touchX - v0->unk_14;
            v4 = gSystem.touchY - v0->unk_18;

            v5 = v3 + v7;
            v6 = v4 + v8;
            v1 -= v7;
            v2 -= v8;

            if (v5 <= (136 + 2)) {
                v3 = (136 + 2) - v7;
            } else {
                if (v3 + v1 >= ((136 + 2) + (112 - (2 * 2)))) {
                    v3 = ((136 + 2) + (112 - (2 * 2))) - v1;
                }
            }

            if (v6 <= (16 + 2)) {
                v4 = (16 + 2) - v8;
            } else {
                if (v4 + v2 >= ((16 + 2) + (129 - (2 * 2)))) {
                    v4 = ((16 + 2) + (129 - (2 * 2))) - v2;
                }
            }

            ov22_02259074(param0, v3, v4);
            ov22_02257D04(v0->unk_04, &v7, &v8);

            v3 += v7;
            v4 += v8;

            ov22_02259074(param0, v3, v4);
        }
    }
}
