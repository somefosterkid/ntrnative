#include "main_menu/gba_pokemon.h"

#include <nitro.h>
#include <string.h>

#include "constants/gba/pokemon.h"
#include "constants/gba/species.h"
#include "constants/species.h"

// D/P keeps a dense GBA (Hoenn index) -> national dex table instead of Platinum's sGBAToDSSpecies pair list.
extern const u16 ov83_UpConvertSpeciesLUT[GBA_SPECIES_CHIMECHO - GBA_SPECIES_TREECKO + 1];

int ov83_TranslateAgbSpecies(int species)
{
    if (species >= GBA_SPECIES_TREECKO && species <= GBA_SPECIES_CHIMECHO) {
        return ov83_UpConvertSpeciesLUT[species - GBA_SPECIES_TREECKO];
    }

    return species;
}
