#ifndef LAYER_BOX_POKEMON_H
#define LAYER_BOX_POKEMON_H

#include <nitro/types.h>

typedef struct BoxPokemon {
    union { u32 personality; u32 pid; };
    union {
        struct { u16 party_lock:1; u16 box_lock:1; u16 checksum_fail:1; u16 Unused:13; };   // D/P
        struct { u16 partyDecrypted:1; u16 boxDecrypted:1; u16 checksumFailed:1; u16 unused:13; };   // Platinum
    };
    u16 checksum;
    union { PokemonDataBlock dataBlocks[4]; PokemonDataBlock substructs[4]; };
} BoxPokemon;

#endif // LAYER_BOX_POKEMON_H
