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

void GBABoxPokemon_SetData(GBABoxPokemon *gbaBoxMon, int field, const u8 *dataArg)
{
    GBAPokemonSubstruct0 *substruct0 = 0;
    GBAPokemonSubstruct1 *substruct1 = 0;
    GBAPokemonSubstruct2 *substruct2 = 0;
    GBAPokemonSubstruct3 *substruct3 = 0;
    u16 checksum;

    if (field > GBA_MON_DATA_ENCRYPT_SEPARATOR) {
        substruct0 = (GBAPokemonSubstruct0 *)GetGBASubstruct(gbaBoxMon, gbaBoxMon->personality, 0);
        substruct1 = (GBAPokemonSubstruct1 *)GetGBASubstruct(gbaBoxMon, gbaBoxMon->personality, 1);
        substruct2 = (GBAPokemonSubstruct2 *)GetGBASubstruct(gbaBoxMon, gbaBoxMon->personality, 2);
        substruct3 = (GBAPokemonSubstruct3 *)GetGBASubstruct(gbaBoxMon, gbaBoxMon->personality, 3);

        GBADecryptBoxMon(gbaBoxMon);
        checksum = CalculateGBABoxMonChecksum(gbaBoxMon);

        if (checksum != gbaBoxMon->checksum) {
            gbaBoxMon->isBadEgg = TRUE;
            gbaBoxMon->isEgg = TRUE;
            substruct3->isEgg = TRUE;
            GBAEncryptBoxMon(gbaBoxMon);
            return;
        }
    }

    switch (field) {
    case GBA_MON_DATA_NICKNAME: {
        s32 i;
        for (i = 0; i < MON_NAME_LEN; i++) {
            gbaBoxMon->nickname[i] = dataArg[i];
        }
        break;
    }
    case GBA_MON_DATA_LANGUAGE:
        SET8(gbaBoxMon->language);
        break;
    case GBA_MON_DATA_SANITY_IS_BAD_EGG:
        SET8(gbaBoxMon->isBadEgg);
        break;
    case GBA_MON_DATA_SANITY_HAS_SPECIES:
        SET8(gbaBoxMon->hasSpecies);
        break;
    case GBA_MON_DATA_SANITY_IS_EGG:
        SET8(gbaBoxMon->isEgg);
        break;
    case GBA_MON_DATA_OT_NAME: {
        s32 i;
        for (i = 0; i < TRAINER_NAME_LEN; i++) {
            gbaBoxMon->otName[i] = dataArg[i];
        }
        break;
    }
    case GBA_MON_DATA_SPECIES: {
        SET16(substruct0->species);
        if (substruct0->species) {
            gbaBoxMon->hasSpecies = TRUE;
        } else {
            gbaBoxMon->hasSpecies = FALSE;
        }
        break;
    }
    }

    if (field > GBA_MON_DATA_ENCRYPT_SEPARATOR) {
        gbaBoxMon->checksum = CalculateGBABoxMonChecksum(gbaBoxMon);
        GBAEncryptBoxMon(gbaBoxMon);
    }
}

int GBAPokemon_ConvertSpeciesToDS(int species);

u32 GBABoxPokemon_GetLevel(GBABoxPokemon *gbaBoxMon);

int ConvertBoxMonGBAtoDSAbility(GBABoxPokemon *gbaBoxMon, BoxPokemon *boxMon);

void BoxMonGBAToBoxMon(GBABoxPokemon *gbaBoxMon, BoxPokemon *boxMon);
