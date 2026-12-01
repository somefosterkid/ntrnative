#ifndef POKEHEARTGOLD_OVERLAY_74_GBA_CART_INFO_H
#define POKEHEARTGOLD_OVERLAY_74_GBA_CART_INFO_H

#include "global.h"

typedef struct GBAPokemonCartInfo {
    u32 agbGameCodeReversed;
    u8 gameSet;
    u8 gameType;
    u16 language;
} GBAPokemonCartInfo;

// sizeof(GBAPokemonCartInfo) == 8

#endif // POKEHEARTGOLD_OVERLAY_74_GBA_CART_INFO_H
