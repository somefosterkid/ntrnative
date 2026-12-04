#include "global.h"

#include "pokeathlon/pokeathlon.h"

s32 ov96_021EDF5C(s32);

s32 ov96_021EDF7C(s32);

extern s32 ov96_021EDF84(u32 *, PokeathlonUnkSubStruct_974 *);

extern s32 ov96_021EDFFC(u8 *, u32 *);

#if defined(SDK_PORT) || defined(NONMATCHING)
u8 ov96_021EE040(u8 *, u8 *);
#else
s8 ov96_021EE040(u8 *, u8 *);
#endif

void ov96_021EE144(PokeathlonTallyPair *arg0, PokeathlonCourseData *arg1, s32 arg2);

void ov96_021EE144(PokeathlonTallyPair *arg0, PokeathlonCourseData *arg1, s32 arg2) {
    u8 sp0[32];
    u32 sp20[29] = { 0 };
    PokeathlonUnkSubStruct_974 *temp_r0;
    u32 i;
    u8 *p;
    u8 temp_r4;

    p = sp0 + 1;
    i = 29;
    do {
        *p++ = 0;
        i--;
    } while (i != 0);
    temp_r0 = PokeathlonCourse_GetField974_AtIndex(arg1, arg2);
    ov96_021EDF84(sp20, temp_r0);
    ov96_021EDFFC(sp0 + 1, sp20);
    temp_r4 = ov96_021EE040(sp0 + 1, sp0);
    arg0->word0 = (s32)(sp0[0] + ov96_021EDF7C(temp_r4));
    arg0->word1 = (s32)((0xFF000000 & arg0->word1) | (0xFFFFFF & sp20[temp_r4]));
    arg0->word1 = (s32)((ov96_021EDF5C(temp_r0->unk70) << 0x18) | (0xFFFFFF & arg0->word1));
}
