#include "global.h"

#include "overlay_96_unk_struct_ov96_022107f0.h"

#include "pokeathlon/pokeathlon.h"
#include "overlay_96_unk_struct_ov96_0220e3f0.h"

#include "math_util.h"

#if defined(SDK_PORT) || defined(NONMATCHING) // as defined in src/overlay_96_0220E70C.c (tools/pokehg_abi.py)
BOOL ov96_0220E70C(UnkStruct_ov96_0220E3F0 *data, u8 a, u32 b);
#else
BOOL ov96_0220E70C(UnkStruct_ov96_0220E3F0 *data, u8 a, u8 b);
#endif

#if defined(SDK_PORT) || defined(NONMATCHING) // as defined in src/overlay_96_0220E70C.c (tools/pokehg_abi.py)
void ov96_0220E770(UnkStruct_ov96_0220E3F0 *data, u32 a, u32 b, u16 *out1, u32 *out2);
#else
void ov96_0220E770(UnkStruct_ov96_0220E3F0 *data, u8 a, u8 b, u16 *out1, u32 *out2);
#endif

#if defined(SDK_PORT) || defined(NONMATCHING) // as defined in src/overlay_96_0220E818.c (tools/pokehg_abi.py)
void ov96_0220E834(UnkStruct_ov96_0220E3F0 *data, s32 a, s32 b);
#else
void ov96_0220E834(UnkStruct_ov96_0220E3F0 *data, u8 a, u8 b);
#endif

void ov96_0221090C(Ov96JumpCell *s);

void ov96_022109D8(Ov96JumpCell *s);

#if defined(SDK_PORT) || defined(NONMATCHING)
BOOL ov96_02210BD0(Ov96JumpCell *s, u16 a, u32 b);
#else
BOOL ov96_02210BD0(Ov96JumpCell *s, u32 a, u32 b);
#endif

extern const s32 ov96_0221D1B8[];

void ov96_02210AE0(Ov96JumpCell *s, int a, int b);

void ov96_02210AE0(Ov96JumpCell *s, int a, int b) {
    UnkStruct_ov96_0220E3F0 *data;
    s32 rand;
    s32 chance;
    u16 sp1c[2];
    u32 sp20;

    data = PokeathlonCourse_GetHeapAllocPtr4(s->course);
    if (ov96_0220E70C(data, s->unkC_3, s->unkC_5)) {
        s->unk_10--;
        if (s->unk_10 == 0) {
            ov96_0221090C(s);
            s->unk_10 = 90;
        }
        s->timer--;
        if (s->timer == 0) {
            ov96_022109D8(s);
            s->timer = 20;
        }
        if (s->flag && ov96_02210BD0(s, s->idx, 16)) {
            rand = MTRandom() % 100;
            ov96_0220E770(data, s->unkC_3, s->unkC_5, sp1c, &sp20);
            if (a + 20 < b) {
                chance = 0;
            } else {
                chance = ov96_0221D1B8[s->unkC_5];
            }
            if (rand < chance) {
                ov96_0220E834(data, s->unkC_3, s->unkC_5);
            }
        }
    }
}
