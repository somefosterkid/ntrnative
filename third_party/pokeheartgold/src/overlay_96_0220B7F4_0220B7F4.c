#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "filesystem.h"
#include "heap.h"
#include "sprite_system.h"
#include "overlay_96_sprite_res_man.h"
#include "overlay_96_unk_struct_ov96_0220_be28.h"

void ov96_0220BE28(UnkStruct_ov96_0220BE28 *p, SpriteSystem *spriteSys, SpriteManager *spriteMan, Ov96SpriteSet *spriteSet, u8 idx, PokeathlonCourseData *course, u32 *scales);

void ov96_0220C844(Ov96SpriteSet *arg0, s32 arg1);

UnkStruct_ov96_0220B7F4 *ov96_0220B7F4(enum HeapID arg0, SpriteSystem *arg1, SpriteManager *arg2, PokeathlonCourseData *arg3, Ov96SpriteSet *arg4);

UnkStruct_ov96_0220B7F4 *ov96_0220B7F4(enum HeapID arg0, SpriteSystem *arg1, SpriteManager *arg2, PokeathlonCourseData *arg3, Ov96SpriteSet *arg4) {
    s32 var_r6;
    u32 table[15];
    UnkStruct_ov96_0220B7F4 *sp1C;
    UnkStruct_ov96_0220B7F4 *temp_r0;
    UnkStruct_ov96_0220BE28 *sp18;
    s32 sp14;
    u32 sp20[3];
    SpriteManager *sp10;
    SpriteSystem *spC;
    s32 var_r4;
    u32 *var_r5;
    u8 temp_r0_2;

    spC = arg1;
    sp10 = arg2;
    sp14 = (s32)((u8)ov96_021E5F24(arg3));
    ReadWholeNarcMemberByIdPair(table, NARC_a_1_7_0, 5);
    temp_r0 = Heap_Alloc(arg0, sizeof(UnkStruct_ov96_0220B7F4));
    sp1C = temp_r0;
    MI_CpuFill8(temp_r0, 0U, sizeof(UnkStruct_ov96_0220B7F4));
    temp_r0->heapId = arg0;
    temp_r0->spriteSystem = spC;
    temp_r0->spriteManager = sp10;
    temp_r0->course = arg3;
    sp1C->spriteSet = arg4;
    ov96_0220C844(arg4, sp14);
    var_r6 = 0;
    sp18 = temp_r0->panels;
    do {
        if (var_r6 != sp14) {
            var_r4 = 0;
            var_r5 = &sp20[0];
            do {
                temp_r0_2 = ov96_021E60D8(arg3, var_r6, var_r4)->statIdx[3];
                *var_r5++ = table[temp_r0_2 + 5];
                var_r4 += 1;
            } while (var_r4 < 3);
            ov96_0220BE28(sp18, spC, sp10, sp1C->spriteSet, var_r6, arg3, &sp20[0]);
            sp18++;
        }
        var_r6 += 1;
    } while (var_r6 < 4);
    return sp1C;
}
