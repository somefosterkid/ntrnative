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

u32 AGB_GetBoxMonData(GBABoxPokemon *gbaBoxMon, int field, u8 *param2);

#define SET8(lhs)  (lhs) = *dataArg
#define SET16(lhs) (lhs) = dataArg[0] + (dataArg[1] << 8)
#define SET32(lhs) (lhs) = dataArg[0] + (dataArg[1] << 8) + (dataArg[2] << 16) + (dataArg[3] << 24)

u32 AGB_GetBoxMonData(GBABoxPokemon *gbaBoxMon, int field, u8 *param2)
{
    u32 retVal = 0;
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
        }
    }

    switch (field) {
    case GBA_MON_DATA_PERSONALITY:
        retVal = gbaBoxMon->personality;
        break;
    case GBA_MON_DATA_OT_ID:
        retVal = gbaBoxMon->otId;
        break;
    case GBA_MON_DATA_NICKNAME:
        if (gbaBoxMon->isBadEgg) {
            retVal = 0;
        } else {
            for (retVal = 0; retVal < 10; retVal++) {
                param2[retVal] = gbaBoxMon->nickname[retVal];
            }
        }

        param2[retVal] = 0xff;
        break;
    case GBA_MON_DATA_LANGUAGE:
        retVal = gbaBoxMon->language;
        break;
    case GBA_MON_DATA_SANITY_IS_BAD_EGG:
        retVal = gbaBoxMon->isBadEgg;
        break;
    case GBA_MON_DATA_SANITY_HAS_SPECIES:
        retVal = gbaBoxMon->hasSpecies;
        break;
    case GBA_MON_DATA_SANITY_IS_EGG:
        retVal = gbaBoxMon->isEgg;
        break;
    case GBA_MON_DATA_OT_NAME:
        for (retVal = 0; retVal < 7; retVal++) {
            param2[retVal] = gbaBoxMon->otName[retVal];
        }

        param2[retVal] = 0xffff;
        break;
    case GBA_MON_DATA_MARKINGS:
        retVal = gbaBoxMon->markings;
        break;
    case GBA_MON_DATA_CHECKSUM:
        retVal = gbaBoxMon->checksum;
        break;
    case GBA_MON_DATA_ENCRYPT_SEPARATOR:
        retVal = gbaBoxMon->unknown;
        break;
    case GBA_MON_DATA_SPECIES:
        if (gbaBoxMon->isBadEgg) {
            retVal = GBA_SPECIES_EGG;
        } else {
            retVal = substruct0->species;
        }
        break;
    case GBA_MON_DATA_HELD_ITEM:
        retVal = substruct0->heldItem;
        break;
    case GBA_MON_DATA_EXP:
        retVal = substruct0->experience;
        break;
    case GBA_MON_DATA_PP_BONUSES:
        retVal = substruct0->ppBonuses;
        break;
    case GBA_MON_DATA_FRIENDSHIP:
        retVal = substruct0->friendship;
        break;
    case GBA_MON_DATA_MOVE1:
    case GBA_MON_DATA_MOVE2:
    case GBA_MON_DATA_MOVE3:
    case GBA_MON_DATA_MOVE4:
        retVal = substruct1->moves[field - GBA_MON_DATA_MOVE1];
        break;
    case GBA_MON_DATA_PP1:
    case GBA_MON_DATA_PP2:
    case GBA_MON_DATA_PP3:
    case GBA_MON_DATA_PP4:
        retVal = substruct1->pp[field - GBA_MON_DATA_PP1];
        break;
    case GBA_MON_DATA_HP_EV:
        retVal = substruct2->hpEV;
        break;
    case GBA_MON_DATA_ATK_EV:
        retVal = substruct2->attackEV;
        break;
    case GBA_MON_DATA_DEF_EV:
        retVal = substruct2->defenseEV;
        break;
    case GBA_MON_DATA_SPEED_EV:
        retVal = substruct2->speedEV;
        break;
    case GBA_MON_DATA_SPATK_EV:
        retVal = substruct2->spAttackEV;
        break;
    case GBA_MON_DATA_SPDEF_EV:
        retVal = substruct2->spDefenseEV;
        break;
    case GBA_MON_DATA_COOL:
        retVal = substruct2->cool;
        break;
    case GBA_MON_DATA_BEAUTY:
        retVal = substruct2->beauty;
        break;
    case GBA_MON_DATA_CUTE:
        retVal = substruct2->cute;
        break;
    case GBA_MON_DATA_SMART:
        retVal = substruct2->smart;
        break;
    case GBA_MON_DATA_TOUGH:
        retVal = substruct2->tough;
        break;
    case GBA_MON_DATA_SHEEN:
        retVal = substruct2->sheen;
        break;
    case GBA_MON_DATA_POKERUS:
        retVal = substruct3->pokerus;
        break;
    case GBA_MON_DATA_MET_LOCATION:
        retVal = substruct3->metLocation;
        break;
    case GBA_MON_DATA_MET_LEVEL:
        retVal = substruct3->metLevel;
        break;
    case GBA_MON_DATA_MET_GAME:
        retVal = substruct3->metGame;
        break;
    case GBA_MON_DATA_POKEBALL:
        retVal = substruct3->pokeball;
        break;
    case GBA_MON_DATA_OT_GENDER:
        retVal = substruct3->otGender;
        break;
    case GBA_MON_DATA_HP_IV:
        retVal = substruct3->hpIV;
        break;
    case GBA_MON_DATA_ATK_IV:
        retVal = substruct3->attackIV;
        break;
    case GBA_MON_DATA_DEF_IV:
        retVal = substruct3->defenseIV;
        break;
    case GBA_MON_DATA_SPEED_IV:
        retVal = substruct3->speedIV;
        break;
    case GBA_MON_DATA_SPATK_IV:
        retVal = substruct3->spAttackIV;
        break;
    case GBA_MON_DATA_SPDEF_IV:
        retVal = substruct3->spDefenseIV;
        break;
    case GBA_MON_DATA_IS_EGG:
        retVal = substruct3->isEgg;
        break;
    case GBA_MON_DATA_ABILITY_NUM:
        retVal = substruct3->abilityNum;
        break;
    case GBA_MON_DATA_COOL_RIBBON:
        retVal = substruct3->coolRibbon;
        break;
    case GBA_MON_DATA_BEAUTY_RIBBON:
        retVal = substruct3->beautyRibbon;
        break;
    case GBA_MON_DATA_CUTE_RIBBON:
        retVal = substruct3->cuteRibbon;
        break;
    case GBA_MON_DATA_SMART_RIBBON:
        retVal = substruct3->smartRibbon;
        break;
    case GBA_MON_DATA_TOUGH_RIBBON:
        retVal = substruct3->toughRibbon;
        break;
    case GBA_MON_DATA_CHAMPION_RIBBON:
        retVal = substruct3->championRibbon;
        break;
    case GBA_MON_DATA_WINNING_RIBBON:
        retVal = substruct3->winningRibbon;
        break;
    case GBA_MON_DATA_VICTORY_RIBBON:
        retVal = substruct3->victoryRibbon;
        break;
    case GBA_MON_DATA_ARTIST_RIBBON:
        retVal = substruct3->artistRibbon;
        break;
    case GBA_MON_DATA_EFFORT_RIBBON:
        retVal = substruct3->effortRibbon;
        break;
    case GBA_MON_DATA_MARINE_RIBBON:
        retVal = substruct3->marineRibbon;
        break;
    case GBA_MON_DATA_LAND_RIBBON:
        retVal = substruct3->landRibbon;
        break;
    case GBA_MON_DATA_SKY_RIBBON:
        retVal = substruct3->skyRibbon;
        break;
    case GBA_MON_DATA_COUNTRY_RIBBON:
        retVal = substruct3->countryRibbon;
        break;
    case GBA_MON_DATA_NATIONAL_RIBBON:
        retVal = substruct3->nationalRibbon;
        break;
    case GBA_MON_DATA_EARTH_RIBBON:
        retVal = substruct3->earthRibbon;
        break;
    case GBA_MON_DATA_WORLD_RIBBON:
        retVal = substruct3->worldRibbon;
        break;
    case GBA_MON_DATA_UNUSED_RIBBONS:
        retVal = substruct3->unusedRibbons;
        break;
    case GBA_MON_DATA_MODERN_FATEFUL_ENCOUNTER:
        retVal = substruct3->modernFatefulEncounter;
        break;
    case GBA_MON_DATA_SPECIES_OR_EGG:
        retVal = substruct0->species;

        if (retVal == SPECIES_NONE) {
            break;
        }

        if (substruct3->isEgg || gbaBoxMon->isBadEgg) {
            retVal = GBA_SPECIES_EGG;
        }

        break;
    case GBA_MON_DATA_IVS:
        retVal = substruct3->hpIV
            | (substruct3->attackIV << 5)
            | (substruct3->defenseIV << 10)
            | (substruct3->speedIV << 15)
            | (substruct3->spAttackIV << 20)
            | (substruct3->spDefenseIV << 25);
        break;
    }

    if (field > GBA_MON_DATA_ENCRYPT_SEPARATOR) {
        GBAEncryptBoxMon(gbaBoxMon);
    }

    return retVal;
}
