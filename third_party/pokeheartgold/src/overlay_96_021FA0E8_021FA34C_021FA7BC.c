#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "overlay_96_sprite_res_man.h"
#include "overlay_96_lane_fx.h"

void ov96_021E8228(PokeathlonCourseData *param_1, u32 param_2, u32 param_3, s32 param_4, u32 param_5);

void sub_0200606C(u32, s32, u32, Ov96LaneAnim *);

void sub_020061D0(s32, s32);

extern u8 ov96_0221DC2C[];

extern u8 ov96_0221DC28[];

void ov96_021FA7BC(PokeathlonCourseData *param_1, u32 param_2, u8 param_3, Ov96LaneAnim *param_4);

void ov96_021FA7BC(PokeathlonCourseData *param_1, u32 param_2, u8 param_3, Ov96LaneAnim *param_4) {
    u32 uVar1;

    if (param_4->mode == 0) {
        if (param_4->kind != 0) {
            sub_0200606C(0x60a, *(u8 *)(((u8 *)ov96_0221DC2C) + param_3), param_3, param_4);
            uVar1 = ov96_021E5F24(param_1);
            ov96_021E8228(param_1, uVar1 & 0xff, param_3, 2, 1);
        } else {
            sub_0200606C(0x8aa, *(u8 *)(((u8 *)ov96_0221DC2C) + param_3), param_3, param_4);
        }
        sub_020061D0(*(u8 *)(((u8 *)ov96_0221DC2C) + param_3), (s32) * (s8 *)(((u8 *)ov96_0221DC28) + param_3));
        param_4->mode = 1;
        param_4->frame = 0;
        param_4->phase = 1;
        ov96_021EAE9C(param_4->fx, &param_4->baseX, &param_4->baseY);
    }
    return;
}
