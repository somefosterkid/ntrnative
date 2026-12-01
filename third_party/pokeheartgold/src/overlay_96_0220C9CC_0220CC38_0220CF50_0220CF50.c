#include "global.h"

#include "overlay_96_ov96rival.h"

#include "pokeathlon/pokeathlon.h"

typedef struct Ov96_0220CF50_Dst {
    u32 a : 8;
    u32 b : 8;
    u32 c : 8;
    u32 d : 2;
    u32 e : 1;
    u32 f : 1;
    u32 g : 1;
} Ov96_0220CF50_Dst;

void ov96_0220CF50(Ov96Rival *src, s32 arg1, PokeathlonCourseData *arg2);

void ov96_0220CF50(Ov96Rival *src, s32 arg1, PokeathlonCourseData *arg2) {
    Ov96_0220CF50_Dst *dst;
    u32 idx;
    u32 *objp;

    dst = (Ov96_0220CF50_Dst *)ov96_021E8A20((u8 *)PokeathlonCourse_GetDataCopyArea(arg2) + 0x50 + 0x28 * (src->unk_18 >> 30));
    objp = &src->stat[src->idx];
    idx = src->idx;
    dst->a = src->unk_14_0;
    dst->b = (u32)(*objp << 6) >> 24;
    dst->c = src->key;
    dst->e = src->bit9;
    dst->f = arg1 & 2;
    dst->d = src->idx;
    dst->g = src->mode == 1;
}
