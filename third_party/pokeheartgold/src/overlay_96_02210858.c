#include "global.h"

#include "pokeathlon/pokeathlon.h"
#include "overlay_96_unk_struct_ov96_0220e3f0.h"

#include "overlay_96_unk_struct_ov96_022107f0.h"

// ov96_0220E850 returns an event score's low byte (0..255, ldrb-wide on the DS): the PC must not sign-extend it
#if defined(SDK_PORT) || defined(NONMATCHING)
#if defined(SDK_PORT) || defined(NONMATCHING) // as defined in src/overlay_96_0220E818.c (tools/pokehg_abi.py)
u8 ov96_0220E850(UnkStruct_ov96_0220E3F0 *, s32);
#else
u8 ov96_0220E850(UnkStruct_ov96_0220E3F0 *, u8);
#endif
#else
s8 ov96_0220E850(UnkStruct_ov96_0220E3F0 *, u8);
#endif

s32 ov96_022108EC(Ov96JumpRow *, u32, s32);

void ov96_02210858(void *arg0);

void ov96_02210980(Ov96JumpCell *, void *, int);
void ov96_022108BC(Ov96JumpRow *arg0, s32 arg1, void *arg2);

void ov96_02210858(void *arg0) {
    Ov96JumpState *v0;
    s32 v5;
    u32 v2;
    u32 v4;
    UnkStruct_ov96_0220E3F0 *v1;
    Ov96JumpRow *v3;
    v0 = arg0;
    v1 = PokeathlonCourse_GetHeapAllocPtr4(v0->course);
    v5 = 0;
    v2 = 0;
    do {
        v4 = ov96_0220E850(v1, v2);
        v2 += 1;
        v5 += v4;
    } while (((s32)v2) < 4);
    v4 = 0;
    if (((s32)(v0->count)) > 0) {
        v3 = &v0->rows[0];
        do {
            ov96_022108EC(v3, ((u32)((v5 + (((u32)(v5 >> 1)) >> 0x1E)) << 0xE)) >> 0x10, (u16)ov96_0220E850(v1, v4));
            v4 += 1;
            v3 += 1;
        } while (((s32)v4) < ((s32)(v0->count)));
    }
}

void ov96_022108BC(Ov96JumpRow *dest, s32 arg1, void *arg2) {
    s32 v2;
    u32 v0;
    Ov96JumpCell *v1;

    v1 = &dest->cells[0];
    MI_CpuFill8(dest, 0U, sizeof(Ov96JumpRow));
    v2 = 0;
    v0 = arg1 * 3;
    do {
        ov96_02210980(v1, arg2, (u8)v0);
        v0 += 1;
        v2 += 1;
        v1 += 1;
    } while (v2 < 3);
}
