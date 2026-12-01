#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "error_handling.h"
#include "filesystem.h"
#include "heap.h"
#include "overlay_96_sub_bg.h"

u32 ov96_021EE54C(PokeathlonCourseData *arg0);

u32 ov96_021EE54C(PokeathlonCourseData *data) {
    u8 *v0;
    PokeathlonTally *v1;

    v0 = PokeathlonCourse_GetDataCopyArea(data);
    v1 = ov96_021E8A20(v0 + 0xF0);
    if (data == NULL) {
        GF_AssertFail();
    }
    if (v0 == NULL) {
        GF_AssertFail();
    }
    if (v1 == NULL) {
        GF_AssertFail();
    }
    return (u32)(v1->u8s[0x21] << 0x1E) >> 0x1F;
}

u32 ov96_021EE580(PokeathlonCourseData *arg0);

u32 ov96_021EE580(PokeathlonCourseData *data) {
    u8 *v0;
    PokeathlonTally *v1;

    v0 = PokeathlonCourse_GetDataCopyArea(data);
    v1 = ov96_021E8A20(v0 + 0xF0);
    if (data == NULL) {
        GF_AssertFail();
    }
    if (v0 == NULL) {
        GF_AssertFail();
    }
    if (v1 == NULL) {
        GF_AssertFail();
    }
    return (u32)(v1->pairs[1].word0 * 4) >> 0x1F;
}

Ov96SubBg *ov96_021EE5B4(s32 arg0, enum HeapID heapID) {
    Ov96SubBg *dest;

    dest = Heap_Alloc(heapID, sizeof(Ov96SubBg));
    MI_CpuFill8(dest, 0U, sizeof(Ov96SubBg));
    dest->heapId = heapID;
    dest->unk_8 = arg0;
    dest->narc = NARC_New(NARC_a_2_1_9, heapID);
    return dest;
}
