#include "global.h"
#include "pokeathlon/pokeathlon.h"
#include "overlay_96_ov96_rower_work.h"

void ov96_021FEFE8(PokeathlonCourseData *arg0, s32 (*arg1)[5], s32 arg2, u8 arg3, Ov96Rower *arg4);

void ov96_021FEFE8(PokeathlonCourseData *arg0, s32 (*arg1)[5], s32 arg2, u8 arg3, Ov96Rower *arg4) {
    PokeathlonMonKinds *idx = ov96_021E60D8(arg0, arg2, arg3);

    arg4->subs[arg3].unk08 = (f32)arg1[0][idx->statIdx[0]] / 10.0;
    arg4->subs[arg3].unk10 = arg1[1][idx->statIdx[3]];
    arg4->subs[arg3].unk0C = arg1[1][idx->statIdx[3]];
    arg4->subs[arg3].unk16 = arg1[5][idx->statIdx[1]];
    arg4->subs[arg3].unk14 = arg1[7][idx->statIdx[1]];
    arg4->subs[arg3].unk15 = arg1[6][idx->statIdx[1]];
    arg4->subs[arg3].unk00 = (f32)arg1[2][idx->statIdx[4]] / 10.0;
    arg4->subs[arg3].unk04 = (f32)arg1[3][idx->statIdx[1]] / 10.0;
    arg4->subs[arg3].unk17 = arg1[4][idx->statIdx[3]];
}
