#include "global.h"

#include "sprite.h"
#include "sprite_system.h"
#include "unk_02005D10.h"
#include "overlay_96_unk_struct_ov96_0220_b9_a8.h"

s32 ov96_0220C768(ManagedSprite *, s32, s32);

void ov96_0220BD38(UnkStruct_ov96_0220B9A8 *arg0);

void ov96_0220BD38(UnkStruct_ov96_0220B9A8 *arg0) {
    s32 sp8;
    s32 sp4;
    Ov96HudSlot *sp0;
    ManagedSprite *var_r4;
    UnkStruct_ov96_0220B9A8 *var_r6;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r5;
    u32 temp_r0;
    u32 temp_r1;

    var_r6 = arg0;
    if (var_r6->mode != 3) {
        var_r5 = 0;
        sp0 = var_r6->slots;
        do {
            temp_r0 = var_r6->sel;
            if (var_r5 == temp_r0) {
                sp8 = 0x1A;
                sp4 = 0x18;
                var_r4 = var_r6->sprites[2];
                var_r6->flag2 = 0;
            } else {
                var_r0 = temp_r0 + 1;
                if (var_r0 >= 3) {
                    var_r0 = 0;
                }
                if (var_r0 == var_r5) {
                    var_r0_2 = 1;
                } else {
                    var_r0_2 = 0;
                }
                var_r4 = var_r6->sprites[7 + var_r0_2];
                sp4 = 0x11;
            }
            temp_r1 = sp0->f.val;
            if (temp_r1 == 0) {
                ManagedSprite_SetAnimNoRestart(var_r4, sp8);
                if (ManagedSprite_GetDrawFlag(var_r4) == 0) {
                    ManagedSprite_SetDrawFlag(var_r4, 1);
                }
                if (IsSEPlaying(0x890U) == 0) {
                    PlaySE(0x890U);
                }
            } else if (ov96_0220C768(var_r4, temp_r1 << 0xC, sp0->f.b << 0xC) != 0) {
                ManagedSprite_SetAnimNoRestart(var_r4, sp4);
                ManagedSprite_SetDrawFlag(var_r4, 1);
                if (var_r5 == var_r6->sel) {
                    var_r6->flag2 = 1;
                }
            } else {
                ManagedSprite_SetDrawFlag(var_r4, 0);
                ManagedSprite_SetAnimSpeed(var_r4, FX32_ONE);
            }
            var_r5 += 1;
            sp0 += 1;
        } while (var_r5 < 3);
    }
}
