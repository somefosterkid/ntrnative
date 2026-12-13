#include <nitro.h>
#include <string.h>

#include "constants/species.h"

// D/P: no form argument (Shaymin's Sky Forme check is Platinum-only)
BOOL IsFormSymmetrical(u32 species)
{
    switch (species) {
    case SPECIES_STARYU:
    case SPECIES_ELECTABUZZ:
    case SPECIES_CROCONAW:
    case SPECIES_UNOWN:
    case SPECIES_SNEASEL:
    case SPECIES_ROSELIA:
    case SPECIES_ZANGOOSE:
    case SPECIES_ABSOL:
    case SPECIES_BUDEW:
    case SPECIES_ROSERADE:
    case SPECIES_MAGMORTAR:
    case SPECIES_TORTERRA:
    case SPECIES_TOGEKISS:
    case SPECIES_KINGLER:
        return FALSE;
    }

    return TRUE;
}
