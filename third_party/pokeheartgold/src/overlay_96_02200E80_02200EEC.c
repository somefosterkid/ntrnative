#include "global.h"

#include "error_handling.h"
#include "sys_task.h"
#include "pokeathlon/pokeathlon.h"

#include "overlay_96_ov96_rower_ai.h"

void Heap_Free(void *ptr);

void ov96_02200EEC(void *ptr);

void ov96_02200EEC(void *ptr) {
    Heap_Free(ptr);
}

void ov96_02200F84(PokeathlonCourseData *, Ov96RowerAi *, u32, s32);

u8 ov96_02200EF4(PokeathlonCourseData *arg0, Ov96RowerAi *arg1, s32 arg2);

u8 ov96_02200EF4(PokeathlonCourseData *arg0, Ov96RowerAi *arg1, s32 arg2) {
    s32 v1;
    u8 v0;
    u8 v2;

    v2 = 4;
    if (arg1->unk3E5 == 4) {
        return 0U;
    }
    arg1->unk3E2 = (u8)(arg1->unk3E2 + 1);
    if ((u32)arg1->unk3E2 >= (u32)arg1->unk3E3) {
        arg1->unk3DC = 1;
        arg1->unk3E2 = 0U;
    }
    if (arg1->unk3DC != 0) {
        v0 = arg1->unk3E4;
        v1 = v0 + arg1->unk3E1;
        if (v1 < (s32)v0) {
            GF_AssertFail();
        }
        ov96_02200F84(arg0, arg1, (u8)v1, arg2);
        v2 = (u8)v1;
        arg1->unk3E1 = (u8)(arg1->unk3E1 + 1);
        if ((u32)arg1->unk3E1 >= (u32)arg1->unk3E0) {
            arg1->unk3E1 = 0U;
            arg1->unk3DC = 0;
        }
    }
    return v2;
}
