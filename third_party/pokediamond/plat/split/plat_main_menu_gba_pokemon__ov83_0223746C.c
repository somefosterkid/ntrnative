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

union GBAPokemonSubstruct *GetGBASubstruct(GBABoxPokemon *gbaBoxMon, u32 personality, u8 substructType)
{
    union GBAPokemonSubstruct *substruct = NULL;

    switch (personality % 24) {
        SUBSTRUCT_CASE(0, 0, 1, 2, 3)
        SUBSTRUCT_CASE(1, 0, 1, 3, 2)
        SUBSTRUCT_CASE(2, 0, 2, 1, 3)
        SUBSTRUCT_CASE(3, 0, 3, 1, 2)
        SUBSTRUCT_CASE(4, 0, 2, 3, 1)
        SUBSTRUCT_CASE(5, 0, 3, 2, 1)
        SUBSTRUCT_CASE(6, 1, 0, 2, 3)
        SUBSTRUCT_CASE(7, 1, 0, 3, 2)
        SUBSTRUCT_CASE(8, 2, 0, 1, 3)
        SUBSTRUCT_CASE(9, 3, 0, 1, 2)
        SUBSTRUCT_CASE(10, 2, 0, 3, 1)
        SUBSTRUCT_CASE(11, 3, 0, 2, 1)
        SUBSTRUCT_CASE(12, 1, 2, 0, 3)
        SUBSTRUCT_CASE(13, 1, 3, 0, 2)
        SUBSTRUCT_CASE(14, 2, 1, 0, 3)
        SUBSTRUCT_CASE(15, 3, 1, 0, 2)
        SUBSTRUCT_CASE(16, 2, 3, 0, 1)
        SUBSTRUCT_CASE(17, 3, 2, 0, 1)
        SUBSTRUCT_CASE(18, 1, 2, 3, 0)
        SUBSTRUCT_CASE(19, 1, 3, 2, 0)
        SUBSTRUCT_CASE(20, 2, 1, 3, 0)
        SUBSTRUCT_CASE(21, 3, 1, 2, 0)
        SUBSTRUCT_CASE(22, 2, 3, 1, 0)
        SUBSTRUCT_CASE(23, 3, 2, 1, 0)
    }

    return substruct;
}

void GBADecryptBoxMon(GBABoxPokemon *gbaBoxMon)
{
    int v0;
    u32 *v1 = (u32 *)&gbaBoxMon->secure;

    for (v0 = 0; v0 < (sizeof(GBAPokemonSubstruct0) + sizeof(GBAPokemonSubstruct1) + sizeof(GBAPokemonSubstruct2) + sizeof(GBAPokemonSubstruct3)) / 4; v0++) {
        v1[v0] ^= gbaBoxMon->otId;
        v1[v0] ^= gbaBoxMon->personality;
    }
}

void GBAEncryptBoxMon(GBABoxPokemon *gbaBoxMon)
{
    int v0;
    u32 *v1 = (u32 *)&gbaBoxMon->secure;

    for (v0 = 0; v0 < (sizeof(GBAPokemonSubstruct0) + sizeof(GBAPokemonSubstruct1) + sizeof(GBAPokemonSubstruct2) + sizeof(GBAPokemonSubstruct3)) / 4; v0++) {
        v1[v0] ^= gbaBoxMon->personality;
        v1[v0] ^= gbaBoxMon->otId;
    }
}

u16 CalculateGBABoxMonChecksum(GBABoxPokemon *gbaBoxMon)
{
    u16 checksum = 0;
    union GBAPokemonSubstruct *substruct0 = GetGBASubstruct(gbaBoxMon, gbaBoxMon->personality, 0);
    union GBAPokemonSubstruct *substruct1 = GetGBASubstruct(gbaBoxMon, gbaBoxMon->personality, 1);
    union GBAPokemonSubstruct *substruct2 = GetGBASubstruct(gbaBoxMon, gbaBoxMon->personality, 2);
    union GBAPokemonSubstruct *substruct3 = GetGBASubstruct(gbaBoxMon, gbaBoxMon->personality, 3);

    for (int i = 0; i < SNELEMS(substruct0->raw); i++) {
        checksum += substruct0->raw[i];
    }

    for (int i = 0; i < SNELEMS(substruct1->raw); i++) {
        checksum += substruct1->raw[i];
    }

    for (int i = 0; i < SNELEMS(substruct2->raw); i++) {
        checksum += substruct2->raw[i];
    }

    for (int i = 0; i < SNELEMS(substruct3->raw); i++) {
        checksum += substruct3->raw[i];
    }

    return checksum;
}

u32 GBABoxPokemon_GetData(GBABoxPokemon *gbaBoxMon, int field, u8 *param2);

#define SET8(lhs)  (lhs) = *dataArg
#define SET16(lhs) (lhs) = dataArg[0] + (dataArg[1] << 8)
#define SET32(lhs) (lhs) = dataArg[0] + (dataArg[1] << 8) + (dataArg[2] << 16) + (dataArg[3] << 24)

void GBABoxPokemon_SetData(GBABoxPokemon *gbaBoxMon, int field, const u8 *dataArg);

int GBAPokemon_ConvertSpeciesToDS(int species);

u32 GBABoxPokemon_GetLevel(GBABoxPokemon *gbaBoxMon);

int ConvertBoxMonGBAtoDSAbility(GBABoxPokemon *gbaBoxMon, BoxPokemon *boxMon);

void BoxMonGBAToBoxMon(GBABoxPokemon *gbaBoxMon, BoxPokemon *boxMon);
