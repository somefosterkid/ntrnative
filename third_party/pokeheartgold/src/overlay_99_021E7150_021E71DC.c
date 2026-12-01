#include "global.h"
#include "overlay_99.h"
#include "overlay_99_pokeathlon_medals.h"
struct PokeathlonMedals;

Pokedex *ov99_021E71DC(struct PokeathlonMedals *arg0);

Pokedex *ov99_021E71DC(PokeathlonMedals *arg0) {
    return arg0->args->pokedex;
}
