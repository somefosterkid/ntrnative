#ifndef POKEDIAMOND_SOME_DRAW_POKEMON_STRUCT_H
#define POKEDIAMOND_SOME_DRAW_POKEMON_STRUCT_H

#include "nitro/types.h"

struct SomeDrawPokemonStruct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u32 unkC;
};

void BuildPokemonSpriteTemplate(struct SomeDrawPokemonStruct *spC, int species, u8 gender, u8 sp10, u8 shiny, u8 form, u32 personality);

#endif // POKEDIAMOND_SOME_DRAW_POKEMON_STRUCT_H
