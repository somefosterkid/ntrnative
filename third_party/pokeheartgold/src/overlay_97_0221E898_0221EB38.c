#include "global.h"

#include "pokemon.h"

void ov97_0221EB38(BoxPokemon *arg0, PokeathlonStatRecord *arg1);

void ov97_0221EB38(BoxPokemon *arg0, PokeathlonStatRecord *arg1) {
    struct PokeathlonPerformanceStars sp0;

    CalcBoxmonPokeathlonStars(&sp0, arg0, NULL, HEAP_ID_POKEATHLON);
    arg1->v[0] = (s8)((u32)(sp0.stars << 0x1D) >> 0x1D);
    arg1->v[1] = (s8)((u32)(sp0.stars << 0x11) >> 0x1D);
    arg1->v[2] = (s8)((u32)(sp0.stars << 0x14) >> 0x1D);
    arg1->v[3] = (s8)((u32)(sp0.stars << 0x1A) >> 0x1D);
    arg1->v[4] = (s8)((u32)(sp0.stars << 0x17) >> 0x1D);
    arg1->colors = (u16)((arg1->colors & ~7) | (7 & sp0.color[0]));
    arg1->colors = (u16)((arg1->colors & ~0x38) | ((u32)(sp0.color[4] << 0x1D) >> 0x1A));
    arg1->colors = (u16)((arg1->colors & 0xFFFFFE3F) | ((u32)(sp0.color[3] << 0x1D) >> 0x17));
    arg1->colors = (u16)((arg1->colors & 0xFFFFF1FF) | ((u32)(sp0.color[1] << 0x1D) >> 0x14));
    arg1->colors = (u16)((arg1->colors & 0xFFFF8FFF) | ((u32)(sp0.color[2] << 0x1D) >> 0x11));
}
