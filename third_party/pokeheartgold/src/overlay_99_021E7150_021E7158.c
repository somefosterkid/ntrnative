#include "global.h"

#include "overlay_99.h"
#include "overlay_99_pokeathlon_medals.h"

u8 ov99_021E7158(PokeathlonMedals *medals);

u8 ov99_021E7158(PokeathlonMedals *medals) {
    PokeathlonMedalsFlags *bits = &medals->flags;
    u8 rem;

    if (bits->page == bits->maxPage) {
        rem = bits->speciesCount % 30U;
        if (rem != 0) {
            return rem;
        }
    }
    return 0x1E;
}
