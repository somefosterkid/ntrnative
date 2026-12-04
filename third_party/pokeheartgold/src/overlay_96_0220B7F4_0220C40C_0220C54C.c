#include "global.h"

#include "constants/heap.h"

#include "pokeathlon/pokeathlon.h"

#include "overlay_96_sprite_res_man.h"
#include "sprite.h"
#include "overlay_96_unk_struct_ov96_0220_b9_a8.h"

s32 ov96_021E6168(PokeathlonCourseData *, s32, s32, Ov96SpriteResDesc *);

void ov96_021EEBE4(ManagedSprite *, Ov96SpriteResDesc *, u32, void *, enum HeapID);

void ov96_0220C54C(UnkStruct_ov96_0220B9A8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void ov96_0220C54C(UnkStruct_ov96_0220B9A8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Ov96SpriteResDesc sp4;
    enum HeapID temp_r4;
    ManagedSprite *temp_r5;

    temp_r4 = arg0->heapId;
    temp_r5 = arg0->sprites[arg1];
    ov96_021E6168(arg0->course, arg2, arg3, &sp4);
    ov96_021EEBE4(temp_r5, &sp4, arg4, 0, temp_r4);
}
