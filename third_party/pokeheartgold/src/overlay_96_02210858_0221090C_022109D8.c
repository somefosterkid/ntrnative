#include "global.h"

#include "overlay_96_unk_struct_ov96_022107f0.h"

#include "pokeathlon/pokeathlon.h"
#include "overlay_96_unk_struct_ov96_0220e3f0.h"

#include "error_handling.h"

#if defined(SDK_PORT) || defined(NONMATCHING) // as defined in src/overlay_96_0220E60C_0220E770_0220E7BC.c (tools/pokehg_abi.py)
u8 ov96_0220E7BC(PokeathlonCourseData *, s32);
#else
u8 ov96_0220E7BC(PokeathlonCourseData *, u8);
#endif

s16 ov96_0220E6DC(int, int);

#if defined(SDK_PORT) || defined(NONMATCHING) // as defined in src/overlay_96_0220E70C.c (tools/pokehg_abi.py)
UnkStruct_ov96_0220E3F0_Record *ov96_0220E74C(UnkStruct_ov96_0220E3F0 *, u32);
#else
UnkStruct_ov96_0220E3F0_Record *ov96_0220E74C(UnkStruct_ov96_0220E3F0 *, u8);
#endif

#if defined(SDK_PORT) || defined(NONMATCHING) // as defined in src/overlay_96_0220E818.c (tools/pokehg_abi.py)
void ov96_0220E818(UnkStruct_ov96_0220E3F0 *, s16 *, s32, s32);
#else
s32 ov96_0220E818(UnkStruct_ov96_0220E3F0 *, s16 *, u8, u8);
#endif

#if defined(SDK_PORT) || defined(NONMATCHING)
s32 ov96_02210BD0(Ov96JumpCell *, u16, int);
#else
s32 ov96_02210BD0(Ov96JumpCell *, int, int);
#endif

void ov96_022109D8(Ov96JumpCell *work);

void ov96_022109D8(Ov96JumpCell *work) {
    UnkStruct_ov96_0220E3F0 *data;
    UnkStruct_ov96_0220E3F0_Record *entry;
    int i;

    data = PokeathlonCourse_GetHeapAllocPtr4(work->course);
    ov96_0220E7BC(work->course, work->unkC_3);
    switch (work->state) {
    case 0:
        if (work->flag != 0) {
            GF_AssertFail();
        }
        work->unk_4 = work->unk_8;
        for (i = 0; i < 2; i++) {
            if ((((u32)ov96_0220E74C(data, i)->unk_4 << 0x1A) >> 0x1F) != 0 && ov96_02210BD0(work, i, 0x38) != 0) {
                work->idx = i;
                work->flag = 1;
                work->state = 1;
            }
        }
        break;
    case 1:
        if (work->flag != 1) {
            GF_AssertFail();
        }
        if (work->flag) {
            entry = ov96_0220E74C(data, work->idx);
            if ((((u32)entry->unk_4 << 0x1A) >> 0x1F) != 0) {
                work->unk_4 = ov96_0220E6DC((s16)(work->unk_6 + 0x120), entry->unk_9);
            } else {
                work->flag = 0;
                work->state = 0;
            }
        }
        break;
    default:
        GF_AssertFail();
        break;
    }
    ov96_0220E818(data, &work->unk_4, work->unkC_3, work->unkC_5);
}
