#ifndef LAYER_POKEMON_DATA_BLOCK_A_H
#define LAYER_POKEMON_DATA_BLOCK_A_H

#include <nitro/types.h>

typedef struct PokemonDataBlockA {
    u16 species;
    u16 heldItem;
    u32 otID;
    u32 exp;
    u8 friendship;
    u8 ability;
    u8 markings;
    u8 originLanguage;
    u8 hpEV;
    u8 atkEV;
    u8 defEV;
    union { u8 speedEV; u8 spdEV; };
    union { u8 spAtkEV; u8 spatkEV; };
    union { u8 spDefEV; u8 spdefEV; };
    union { u8 cool; u8 coolStat; };
    union { u8 beauty; u8 beautyStat; };
    union { u8 cute; u8 cuteStat; };
    union { u8 smart; u8 smartStat; };
    union { u8 tough; u8 toughStat; };
    u8 sheen;
    union { u32 ribbonsDS1; u32 sinnohRibbons; };
} PokemonDataBlockA;

#endif // LAYER_POKEMON_DATA_BLOCK_A_H
