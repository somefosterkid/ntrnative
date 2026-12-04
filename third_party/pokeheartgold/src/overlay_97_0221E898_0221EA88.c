#include "global.h"

#include "party.h"
#include "pokemon.h"

void ov97_0221EA88(Party *arg0, s32 arg1, PokeathlonStatRecord *arg2);

void ov97_0221EA88(Party *arg0, s32 arg1, PokeathlonStatRecord *arg2) {
    PartyExtraSub sp8;
    struct PokeathlonPerformanceStars sp0;

    Party_GetMonAprijuiceModifiers(arg0, &sp8, arg1);
    CalcMonPokeathlonStars(&sp0, Party_GetMonByIndex(arg0, arg1), (s8 *)&sp8, HEAP_ID_POKEATHLON);
    arg2->v[0] = (s8)((u32)(sp0.stars << 0x1D) >> 0x1D);
    arg2->v[1] = (s8)((u32)(sp0.stars << 0x11) >> 0x1D);
    arg2->v[2] = (s8)((u32)(sp0.stars << 0x14) >> 0x1D);
    arg2->v[3] = (s8)((u32)(sp0.stars << 0x1A) >> 0x1D);
    arg2->v[4] = (s8)((u32)(sp0.stars << 0x17) >> 0x1D);
    arg2->colors = (u16)((arg2->colors & ~7) | (7 & sp0.color[0]));
    arg2->colors = (u16)((arg2->colors & ~0x38) | ((u32)(sp0.color[4] << 0x1D) >> 0x1A));
    arg2->colors = (u16)((arg2->colors & 0xFFFFFE3F) | ((u32)(sp0.color[3] << 0x1D) >> 0x17));
    arg2->colors = (u16)((arg2->colors & 0xFFFFF1FF) | ((u32)(sp0.color[1] << 0x1D) >> 0x14));
    arg2->colors = (u16)((arg2->colors & 0xFFFF8FFF) | ((u32)(sp0.color[2] << 0x1D) >> 0x11));
}
