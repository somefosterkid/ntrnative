#ifndef LAYER_POKEMON_DATA_BLOCK_C_H
#define LAYER_POKEMON_DATA_BLOCK_C_H

#include <nitro/types.h>
#include "charcode.h"

typedef struct PokemonDataBlockC {
    charcode_t nickname[11];
    union { u8 unused; u8 Unused; };
    u8 originGame;
    union { u64 ribbonsDS2; u64 sinnohRibbons2; };
} PokemonDataBlockC;

#endif // LAYER_POKEMON_DATA_BLOCK_C_H
