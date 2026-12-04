#include "global.h"

#include "error_handling.h"
#include "overlay_96_ov96_arena_work.h"

u8 ov96_021F2780(Ov96ArenaNodeStack *stack, s8 arg1);

u8 ov96_021F2780(Ov96ArenaNodeStack *stack, s8 arg1) {
    s32 v1;
    u8 v0;

    if (stack->count >= 0xC) {
        GF_AssertFail();
    }
    v1 = stack->count;
    if (v1 >= 0xC) {
        return 0xFFU;
    }
    stack->count = v1 + 1;
    v0 = (u8)v1;
    stack->items[v0] = arg1;
    return v0;
}

u8 ov96_021F27A8(Ov96ArenaNodeStack *stack);

u8 ov96_021F27A8(Ov96ArenaNodeStack *stack) {
    s32 v0;

    v0 = stack->count - 1;
    if (v0 < 0) {
        return 0xFFU;
    }
    stack->count = v0;
    return stack->items[v0];
}
