#ifndef LAYER_POKEMON_H
#define LAYER_POKEMON_H

#include <nitro/types.h>

typedef struct Pokemon {
    struct BoxPokemon box;
    struct PartyPokemon party;
} Pokemon;

#endif // LAYER_POKEMON_H
