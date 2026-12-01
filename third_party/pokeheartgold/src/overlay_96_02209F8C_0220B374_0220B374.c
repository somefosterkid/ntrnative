#include "global.h"

#include "constants/heap.h"

#include "pokeathlon/pokeathlon.h"
#include "overlay_96_unk_struct_ov96_0220_b9_a8.h"

#include "heap.h"
#include "sprite.h"
#include "sprite_system.h"

void ov96_0220C490(ManagedSprite **, SpriteSystem *, SpriteManager *);

void ov96_0220C54C(UnkStruct_ov96_0220B9A8 *, s32, s32, s32, BOOL);

#if defined(SDK_PORT) || defined(NONMATCHING)
ManagedSprite *ov96_0220D13C(SpriteSystem *, SpriteManager *, s16, u8, u16, u16);
#else
ManagedSprite *ov96_0220D13C(SpriteSystem *, SpriteManager *, s16, s16, s32, s32);
#endif

#if defined(SDK_PORT) || defined(NONMATCHING)
ManagedSprite *ov96_0220D1A0(SpriteSystem *, SpriteManager *, s16, u8, u16, u16);
#else
ManagedSprite *ov96_0220D1A0(SpriteSystem *, SpriteManager *, s16, s16, s32, s32);
#endif

void ov96_0220D200(u32 *, s32, PokeathlonCourseData *);

UnkStruct_ov96_0220B9A8 *ov96_0220B374(enum HeapID arg0, SpriteSystem *arg1, SpriteManager *arg2, PokeathlonCourseData *arg3);

UnkStruct_ov96_0220B9A8 *ov96_0220B374(enum HeapID arg0, SpriteSystem *arg1, SpriteManager *arg2, PokeathlonCourseData *arg3) {
    s16 sp10[4];
    u8 spC;
    PokeathlonCourseData *sp8;
    ManagedSprite *temp_r0_2;
    ManagedSprite *temp_r0_3;
    ManagedSprite *temp_r0_4;
    ManagedSprite *temp_r0_5;
    ManagedSprite *temp_r0_6;
    ManagedSprite *temp_r0_7;
    enum HeapID var_r7;
    SpriteSystem *var_r5;
    SpriteManager *var_r6;
    UnkStruct_ov96_0220B9A8 *var_r4;

    var_r7 = arg0;
    var_r5 = arg1;
    var_r6 = arg2;
    sp8 = arg3;
    spC = ov96_021E5F24(arg3);
    var_r4 = Heap_Alloc(var_r7, sizeof(UnkStruct_ov96_0220B9A8));
    MI_CpuFill8(var_r4, 0U, sizeof(UnkStruct_ov96_0220B9A8));
    var_r4->heapId = var_r7;
    var_r4->spriteSystem = var_r5;
    var_r4->spriteManager = var_r6;
    var_r4->course = sp8;
    var_r4->val = 0;
    ov96_0220D200(&var_r4->slots[0].raw, spC, sp8);
    ov96_0220C490(&var_r4->sprites[0], var_r4->spriteSystem, var_r4->spriteManager);
    ManagedSprite_GetPositionXYWithSubscreenOffset(var_r4->sprites[5], &sp10[3], &sp10[2], FX32_CONST(256));
    sp10[2] = (s16)(sp10[2] - 0x18);
    temp_r0_2 = ov96_0220D1A0(var_r5, var_r6, sp10[3], sp10[2], 0x11, 0);
    var_r4->sprites[7] = temp_r0_2;
    ManagedSprite_SetDrawFlag(temp_r0_2, 0);
    ManagedSprite_GetPositionXYWithSubscreenOffset(var_r4->sprites[6], &sp10[3], &sp10[2], FX32_CONST(256));
    sp10[2] = (s16)(sp10[2] - 0x18);
    temp_r0_3 = ov96_0220D1A0(var_r5, var_r6, sp10[3], sp10[2], 0x11, 0);
    var_r4->sprites[8] = temp_r0_3;
    ManagedSprite_SetDrawFlag(temp_r0_3, 0);
    ManagedSprite_GetPositionXY(var_r4->sprites[0], &sp10[1], &sp10[0]);
    temp_r0_4 = ov96_0220D13C(var_r5, var_r6, sp10[1], sp10[0], 0x11, 0x1A);
    var_r4->sprites[1] = temp_r0_4;
    ManagedSprite_SetDrawFlag(temp_r0_4, 0);
    temp_r0_5 = ov96_0220D13C(var_r5, var_r6, sp10[1], sp10[0], 0xF, 0x17);
    var_r4->sprites[3] = temp_r0_5;
    ManagedSprite_SetDrawFlag(temp_r0_5, 0);
    temp_r0_6 = ov96_0220D13C(var_r5, var_r6, sp10[1], sp10[0], 0x1B, 0x18);
    var_r4->sprites[4] = temp_r0_6;
    ManagedSprite_SetDrawFlag(temp_r0_6, 0);
    sp10[0] = (s16)(sp10[0] - 0x18);
    temp_r0_7 = ov96_0220D13C(var_r5, var_r6, sp10[1], sp10[0], 0x18, 0x19);
    var_r4->sprites[2] = temp_r0_7;
    ManagedSprite_SetDrawFlag(temp_r0_7, 0);
    ov96_0220C54C(var_r4, 0, spC, 0, 1);
    ov96_0220C54C(var_r4, 5, spC, 2, 0);
    ov96_0220C54C(var_r4, 6, spC, 1, 0);
    return var_r4;
}
