#ifndef LAYER_HALL_OF_FAME_ENTRY_H
#define LAYER_HALL_OF_FAME_ENTRY_H

#include <nitro/types.h>
#include "hall_of_fame_pokemon.h"

typedef struct HallOfFameEntry {
    union { HallOfFamePokemon pokemon[6]; HallOfFamePokemon party[6]; };
    u16 year;
    u8 month;
    u8 day;
} HallOfFameEntry;
typedef HallOfFameEntry HOFParty;   // D/P name

#endif // LAYER_HALL_OF_FAME_ENTRY_H
