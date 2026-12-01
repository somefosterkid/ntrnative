#include "global.h"

#include "overlay_96_unk_struct_ov96_0220e3f0.h"

#include "pokeathlon/pokeathlon.h"

#include "error_handling.h"
#include "overlay_96_sprite_res_man.h"

void ov96_021E8228(PokeathlonCourseData *param_1, u32 param_2, u32 param_3, s32 param_4, u32 param_5);

void ov96_0220D744(UnkStruct_ov96_0220E3F0_Unit *param_1, PokeathlonCourseData *param_2);

u32 ov96_0220D8C4(UnkStruct_ov96_0220E3F0_Unit *param_1, s32 param_2, s32 param_3);

void ov96_0220D910(UnkStruct_ov96_0220E3F0_Unit *param_1);

void ov96_0220D9A4(UnkStruct_ov96_0220E3F0_Unit *param_1, PokeathlonCourseData *arg1);

void ov96_0220D9A4(UnkStruct_ov96_0220E3F0_Unit *param_1, PokeathlonCourseData *arg1) {
    s32 iVar1;
    u32 uVar2;

    switch (param_1->state) {
    case 4:
        param_1->state = 2;
        return;
    case 3:
        param_1->unk_44 = param_1->unk_44 + -1;
        if (param_1->unk_44 == 0) {
            ov96_0220D910(param_1);
            param_1->state = 4;
            return;
        }
        break;
    case 2:
        ov96_0220D744(param_1, arg1);
        iVar1 = ov96_0220D8C4(param_1, param_1->unk_1C.x, param_1->unk_1C.y);
        if (iVar1 != 0) {
            ov96_021E8228(param_1->course, param_1->unk_45, param_1->unk_46, 1, 1);
            ov96_021E8228(param_1->course, param_1->unk_45, param_1->unk_46, 5, 1);
            if ((u32)(param_1->unk_40.raw << 2) >> 31) {
                ov96_021E8228(param_1->course, param_1->unk_45, param_1->unk_46, 8, 1);
            }
            param_1->unk_40.raw = param_1->unk_40.raw & 0xdfffffff;
            param_1->unk_44 = 0x5a;
            param_1->state = 3;
            return;
        }
        break;
    case 1:
        uVar2 = (u8)((u8)param_1->unk_40.raw - 1);
        param_1->unk_40.raw = param_1->unk_40.raw & 0xffffff00 | uVar2;
        if ((u8)param_1->unk_40.raw == 0) {
            param_1->state = 2;
        }
        ov96_0220D744(param_1, arg1);
        return;
    default:
        GF_AssertFail();
        break;
    }
    return;
}

#if defined(SDK_PORT) || defined(NONMATCHING)
extern s16 ov96_0221CFBC[][6];
u32 ov96_021EB0CC(void *elem, fx32 x, fx32 y, s32 arg3, s32 arg4);
s8 ov96_0220DAA0(UnkStruct_ov96_0220E3F0_Unit *units, s16 arg1, s32 arg2);

void ov96_0220D910(UnkStruct_ov96_0220E3F0_Unit *param_1) {
    s32 spot = (u8)((param_1->unk_40.raw << 12) >> 28);
    s32 row = spot / 3;
    s32 col = spot % 3;
    s32 x;
    s32 y;

    ov96_021EB0A4(param_1->unk_4, ov96_0221CFBC[row][col * 2], ov96_0221CFBC[row][col * 2 + 1], &x, &y);
    param_1->unk_1C.x = x << 12;
    param_1->unk_1C.y = y << 12;
    param_1->unk_10.x = x << 12;
    param_1->unk_10.y = y << 12;
    param_1->unk_34.x = 0;
    param_1->unk_34.y = 0;
    param_1->unk_34.z = 0;
    param_1->unk_40.bits.unk_20 = 2;
    param_1->unk_40.bits.unk_26 = 0;
}

s8 ov96_0220DAA0(UnkStruct_ov96_0220E3F0_Unit *units, s16 arg1, s32 arg2) {
    s32 best = 12;
    s32 dist[3] = { 0x100000, 0x100000, 0x100000 };
    s32 min = 1 << 20;
    VecFx32 diff;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (ov96_021EB0CC(units[i].unk_4, units[i].unk_1C.x, units[i].unk_1C.y, arg1, arg2)) {
            diff.x = 0;
            diff.y = 0;
            diff.z = 0;
            diff.x = MATH_ABS((arg1 << 12) - units[i].unk_1C.x);
            diff.y = MATH_ABS((arg2 << 12) - units[i].unk_1C.y);
            dist[i] = VEC_Mag(&diff);
        }
    }
    for (i = 0; i < 3; i++) {
        if (dist[i] < min) {
            min = dist[i];
            best = i;
        }
    }
    return best;
}
#endif
