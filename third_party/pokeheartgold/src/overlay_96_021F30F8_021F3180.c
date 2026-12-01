#include "global.h"

#include "overlay_96_arena_cpu.h"
#include "overlay_96_ov96_arena_work.h"

s32 ov96_021F32FC(s32, s32, s32, s32, u16);

extern Ov96ArenaSpawn *ov96_0221DBC8[]; // 4 spawns per field layout, 0xF = none
extern Ov96ArenaItemDef *ov96_0221DBB8[];

s32 ov96_021F3180(u8 arg0, u16 arg1, u16 arg2, u8 *arg3) {
    s32 spC;
    Ov96ArenaItemDef *sp8;
    u8 *sp4;
    Ov96ArenaSpawn *spawns;
    Ov96ArenaSpawn *spawn;
    u8 var_r5;

    sp4 = arg3;
    if (arg0 == 0xF) {
        return 0;
    }
    var_r5 = 0;
    spC = 0;
loop_3:
    spawns = ov96_0221DBC8[arg0];
    spawn = &spawns[var_r5];
    if (spawn->kind != 0) {
        sp8 = ov96_0221DBB8[spawn->kind - 1];
        if (ov96_021F32FC(arg1, arg2, spawn->x, spawn->y, sp8->radius) != 0) {
            spC = (s32)((u8)sp8->score);
            *sp4 = var_r5;
        } else {
            var_r5 += 1;
            if (((u32)var_r5) < 4U) {
                goto loop_3;
            }
        }
    }
    return spC;
}
