#include "main_menu/gba_pokemon.h"

#include <nitro.h>
#include <string.h>

#include "constants/gba/pokemon.h"
#include "constants/gba/species.h"
#include "constants/species.h"
#include "generated/abilities.h"

#include "main_menu/gba_convert_string.h"
#include "main_menu/gba_save.h"

#include "item.h"
#include "pokemon.h"
#include "system.h"

typedef struct {
    u16 gbaSpecies;
    u16 ndsSpecies;
} GBAToDSSpeciesStruct;

extern GBAToDSSpeciesStruct sGBAToDSSpecies[144];

extern u16 sSpeciesWithNewAbilities[94];

#define SUBSTRUCT_CASE(n, v1, v2, v3, v4)                                       \
    case n: {                                                                   \
        union GBAPokemonSubstruct *substructs0 = gbaBoxMon->secure.substructs;  \
        union GBAPokemonSubstruct *substructs1 = gbaBoxMon->secure.substructs;  \
        union GBAPokemonSubstruct *substructs2 = gbaBoxMon->secure.substructs;  \
        union GBAPokemonSubstruct *substructs3 = gbaBoxMon->secure.substructs;  \
        union GBAPokemonSubstruct *substructs4 = gbaBoxMon->secure.substructs;  \
        union GBAPokemonSubstruct *substructs5 = gbaBoxMon->secure.substructs;  \
        union GBAPokemonSubstruct *substructs6 = gbaBoxMon->secure.substructs;  \
        union GBAPokemonSubstruct *substructs7 = gbaBoxMon->secure.substructs;  \
        union GBAPokemonSubstruct *substructs8 = gbaBoxMon->secure.substructs;  \
        union GBAPokemonSubstruct *substructs9 = gbaBoxMon->secure.substructs;  \
        union GBAPokemonSubstruct *substructs10 = gbaBoxMon->secure.substructs; \
        union GBAPokemonSubstruct *substructs11 = gbaBoxMon->secure.substructs; \
        union GBAPokemonSubstruct *substructs12 = gbaBoxMon->secure.substructs; \
        union GBAPokemonSubstruct *substructs13 = gbaBoxMon->secure.substructs; \
        union GBAPokemonSubstruct *substructs14 = gbaBoxMon->secure.substructs; \
        union GBAPokemonSubstruct *substructs15 = gbaBoxMon->secure.substructs; \
        union GBAPokemonSubstruct *substructs16 = gbaBoxMon->secure.substructs; \
        union GBAPokemonSubstruct *substructs17 = gbaBoxMon->secure.substructs; \
        union GBAPokemonSubstruct *substructs18 = gbaBoxMon->secure.substructs; \
        union GBAPokemonSubstruct *substructs19 = gbaBoxMon->secure.substructs; \
        union GBAPokemonSubstruct *substructs20 = gbaBoxMon->secure.substructs; \
        union GBAPokemonSubstruct *substructs21 = gbaBoxMon->secure.substructs; \
        union GBAPokemonSubstruct *substructs22 = gbaBoxMon->secure.substructs; \
        union GBAPokemonSubstruct *substructs23 = gbaBoxMon->secure.substructs; \
                                                                                \
        switch (substructType) {                                                \
        case 0:                                                                 \
            substruct = &substructs##n[v1];                                     \
            break;                                                              \
        case 1:                                                                 \
            substruct = &substructs##n[v2];                                     \
            break;                                                              \
        case 2:                                                                 \
            substruct = &substructs##n[v3];                                     \
            break;                                                              \
        case 3:                                                                 \
            substruct = &substructs##n[v4];                                     \
            break;                                                              \
        }                                                                       \
        break;                                                                  \
    }

union GBAPokemonSubstruct *GetGBASubstruct(GBABoxPokemon *gbaBoxMon, u32 personality, u8 substructType);

void GBADecryptBoxMon(GBABoxPokemon *gbaBoxMon);

void GBAEncryptBoxMon(GBABoxPokemon *gbaBoxMon);

u16 CalculateGBABoxMonChecksum(GBABoxPokemon *gbaBoxMon);

u32 GBABoxPokemon_GetData(GBABoxPokemon *gbaBoxMon, int field, u8 *param2);

#define SET8(lhs)  (lhs) = *dataArg
#define SET16(lhs) (lhs) = dataArg[0] + (dataArg[1] << 8)
#define SET32(lhs) (lhs) = dataArg[0] + (dataArg[1] << 8) + (dataArg[2] << 16) + (dataArg[3] << 24)

void GBABoxPokemon_SetData(GBABoxPokemon *gbaBoxMon, int field, const u8 *dataArg);

int GBAPokemon_ConvertSpeciesToDS(int species);

u32 GBABoxPokemon_GetLevel(GBABoxPokemon *gbaBoxMon)
{
    int species = GBAPokemon_ConvertSpeciesToDS(GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_SPECIES, NULL));
    u32 exp = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_EXP, NULL);

    return Pokemon_GetSpeciesLevelAt(species, exp);
}

int ConvertBoxMonGBAtoDSAbility(GBABoxPokemon *gbaBoxMon, BoxPokemon *boxMon)
{
    int i;
    int ability;
    u16 species;
    int abilityNum;

    species = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL);
    abilityNum = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_ABILITY_NUM, NULL);
    ability = SpeciesData_GetSpeciesValue(species, SPECIES_DATA_ABILITY_2);

    if (ability != ABILITY_NONE) {
        for (i = 0; i < (NELEMS(sSpeciesWithNewAbilities)); i++) {
            if (sSpeciesWithNewAbilities[i] == species) {
                ability = SpeciesData_GetSpeciesValue(species, SPECIES_DATA_ABILITY_1);
                break;
            }
        }

        if ((i == (NELEMS(sSpeciesWithNewAbilities))) && ((abilityNum & 1) == 0)) {
            ability = SpeciesData_GetSpeciesValue(species, SPECIES_DATA_ABILITY_1);
        }
    } else {
        ability = SpeciesData_GetSpeciesValue(species, SPECIES_DATA_ABILITY_1);
    }

    return ability;
}

void BoxMonGBAToBoxMon(GBABoxPokemon *gbaBoxMon, BoxPokemon *boxMon);
