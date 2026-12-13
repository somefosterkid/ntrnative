#include <nitro.h>

typedef struct FootprintTypeEntry {
    u16 type;
    u16 hasPrint;
} FootprintTypeEntry;

extern const FootprintTypeEntry ov05_021FCA00[];

u16 FootprintType_SpeciesHasPrint(u16 species)
{
    return ov05_021FCA00[species].hasPrint;
}
