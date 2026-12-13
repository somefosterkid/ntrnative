#ifndef LAYER_HALL_OF_FAME_POKEMON_H
#define LAYER_HALL_OF_FAME_POKEMON_H

#include <nitro/types.h>

typedef struct HallOfFamePokemon {
    u16 species;
    u8 level;
    u8 form;
    u32 personality;
    union { u32 OTID; u32 otid; };
    u16 nickname[11];
    union { u16 OTName[8]; u16 otname[8]; };
    u16 moves[4];
    union { u8 padding_3A[2]; u8 padding[2]; };
} HallOfFamePokemon;
typedef HallOfFamePokemon HOFMon;   // D/P name

#endif // LAYER_HALL_OF_FAME_POKEMON_H
