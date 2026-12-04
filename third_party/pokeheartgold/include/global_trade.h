#ifndef POKEHEARTGOLD_GLOBAL_TRADE_H
#define POKEHEARTGOLD_GLOBAL_TRADE_H

#include "global.h"
#include "pokemon_types_def.h"

typedef struct GlobalTrade {
    u8 storedPokemon[sizeof(Pokemon)];
    u16 pokemonListed;
    u16 neverSet_EE;
    u32 depositTradeDatestamp;
    u32 searchTradeDatestamp;
} GlobalTrade;

#endif
