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

u32 GBABoxPokemon_GetLevel(GBABoxPokemon *gbaBoxMon);

int ConvertBoxMonGBAtoDSAbility(GBABoxPokemon *gbaBoxMon, BoxPokemon *boxMon);

void BoxMonGBAToBoxMon(GBABoxPokemon *gbaBoxMon, BoxPokemon *boxMon)
{
    BOOL reencrypt;
    u32 value;
    int i, v3;
    int language;
    u8 gbaNickname[GBA_MON_NAME_LEN + 1];
    u16 dsNickName[MON_NAME_LEN + 2];

    BoxPokemon_Init(boxMon);
    reencrypt = BoxPokemon_EnterDecryptionContext(boxMon);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_PERSONALITY, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_PERSONALITY, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_SPECIES, NULL);
    value = GBAPokemon_ConvertSpeciesToDS(value);
    BoxPokemon_SetValue(boxMon, MON_DATA_SPECIES, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_HELD_ITEM, NULL);
    if (value) {
        value = Item_FromGBAID(value);
    }
    BoxPokemon_SetValue(boxMon, MON_DATA_HELD_ITEM, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_OT_ID, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_OT_ID, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_EXP, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_EXPERIENCE, (u8 *)&value);

    value = BASE_FRIENDSHIP_VALUE;
    BoxPokemon_SetValue(boxMon, MON_DATA_FRIENDSHIP, (u8 *)&value);

    value = ConvertBoxMonGBAtoDSAbility(gbaBoxMon, boxMon);
    BoxPokemon_SetValue(boxMon, MON_DATA_ABILITY, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_MARKINGS, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_MARKINGS, (u8 *)&value);

    language = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_LANGUAGE, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_LANGUAGE, (u8 *)&language);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_HP_EV, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_HP_EV, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_ATK_EV, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_ATK_EV, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_DEF_EV, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_DEF_EV, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_SPEED_EV, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_SPEED_EV, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_SPATK_EV, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_SPATK_EV, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_SPDEF_EV, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_SPDEF_EV, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_COOL, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_COOL, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_BEAUTY, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_BEAUTY, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_CUTE, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_CUTE, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_SMART, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_SMART, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_TOUGH, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_TOUGH, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_SHEEN, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_SHEEN, (u8 *)&value);

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_MOVE1 + i, NULL);
        if (value > GBA_NUM_VALID_MOVES) {
            (void)0;
        }
        BoxPokemon_SetValue(boxMon, MON_DATA_MOVE1 + i, (u8 *)&value);

        value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_PP_BONUSES, NULL);
        value = (value & (0x3 << (i * 2))) >> (i * 2);
        BoxPokemon_SetValue(boxMon, MON_DATA_MOVE1_PP_UPS + i, (u8 *)&value);

        value = BoxPokemon_GetValue(boxMon, MON_DATA_MOVE1_MAX_PP + i, NULL);
        BoxPokemon_SetValue(boxMon, MON_DATA_MOVE1_PP + i, (u8 *)&value);
    }

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_HP_IV, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_HP_IV, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_ATK_IV, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_ATK_IV, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_DEF_IV, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_DEF_IV, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_SPEED_IV, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_SPEED_IV, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_SPATK_IV, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_SPATK_IV, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_SPDEF_IV, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_SPDEF_IV, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_IS_EGG, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_IS_EGG, (u8 *)&value);

    v3 = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_COOL_RIBBON, NULL);
    if (v3 <= 4) {
        for (i = 0; i < v3; i++) {
            value = 1;
            BoxPokemon_SetValue(boxMon, MON_DATA_COOL_RIBBON + i, (u8 *)&value);
        }
    }

    v3 = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_BEAUTY_RIBBON, NULL);
    if (v3 <= 4) {
        for (i = 0; i < v3; i++) {
            value = 1;
            BoxPokemon_SetValue(boxMon, MON_DATA_BEAUTY_RIBBON + i, (u8 *)&value);
        }
    }

    v3 = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_CUTE_RIBBON, NULL);
    if (v3 <= 4) {
        for (i = 0; i < v3; i++) {
            value = 1;
            BoxPokemon_SetValue(boxMon, MON_DATA_CUTE_RIBBON + i, (u8 *)&value);
        }
    }

    v3 = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_SMART_RIBBON, NULL);
    if (v3 <= 4) {
        for (i = 0; i < v3; i++) {
            value = 1;
            BoxPokemon_SetValue(boxMon, MON_DATA_SMART_RIBBON + i, (u8 *)&value);
        }
    }

    v3 = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_TOUGH_RIBBON, NULL);
    if (v3 <= 4) {
        for (i = 0; i < v3; i++) {
            value = 1;
            BoxPokemon_SetValue(boxMon, MON_DATA_TOUGH_RIBBON + i, (u8 *)&value);
        }
    }

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_CHAMPION_RIBBON, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_CHAMPION_RIBBON, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_WINNING_RIBBON, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_WINNING_RIBBON, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_VICTORY_RIBBON, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_VICTORY_RIBBON, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_ARTIST_RIBBON, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_ARTIST_RIBBON, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_EFFORT_RIBBON, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_EFFORT_RIBBON, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_MARINE_RIBBON, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_MARINE_RIBBON, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_LAND_RIBBON, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_LAND_RIBBON, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_SKY_RIBBON, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_SKY_RIBBON, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_COUNTRY_RIBBON, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_COUNTRY_RIBBON, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_NATIONAL_RIBBON, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_NATIONAL_RIBBON, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_EARTH_RIBBON, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_EARTH_RIBBON, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_WORLD_RIBBON, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_WORLD_RIBBON, (u8 *)&value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_MODERN_FATEFUL_ENCOUNTER, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_FATEFUL_ENCOUNTER, (u8 *)&value);

    value = BoxPokemon_GetGender(boxMon);
    BoxPokemon_SetValue(boxMon, MON_DATA_GENDER, (u8 *)&value);

    if (BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL) == SPECIES_UNOWN) {
        value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_PERSONALITY, NULL);
        value = (((value & 0x3000000) >> 18) | ((value & 0x30000) >> 12) | ((value & 0x300) >> 6) | (value & 0x3)) % 28;

        BoxPokemon_SetValue(boxMon, MON_DATA_FORM, (u8 *)&value);
    }

    if (BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL) == SPECIES_DEOXYS) {
        switch (gSystem.gbaCartridgeVersion) {
        default:
        case VERSION_RUBY:
        case VERSION_SAPPHIRE:
            value = 0;
            break;
        case VERSION_FIRERED:
            value = 1;
            break;
        case VERSION_LEAFGREEN:
            value = 2;
            break;
        case VERSION_EMERALD:
            value = 3;
            break;
        }

        BoxPokemon_SetValue(boxMon, MON_DATA_FORM, (u8 *)&value);
    }

    GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_NICKNAME, gbaNickname);
    GBA_ConvertStringToDS(gbaNickname, dsNickName, MON_NAME_LEN + 2, language);
    BoxPokemon_SetValue(boxMon, MON_DATA_NICKNAME_AND_FLAG, dsNickName);

    if (GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_LANGUAGE, NULL) != gGameLanguage) {
        value = 1;
        BoxPokemon_SetValue(boxMon, MON_DATA_HAS_NICKNAME, &value);
    }

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_MET_GAME, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_MET_GAME, &value);

    GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_OT_NAME, gbaNickname);
    GBA_ConvertStringToDS(gbaNickname, dsNickName, GBA_PLAYER_NAME_LEN + 1, language);
    BoxPokemon_SetValue(boxMon, MON_DATA_OT_NAME, dsNickName);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_MET_LOCATION, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_MET_LOCATION, &value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_POKERUS, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_POKERUS, &value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_POKEBALL, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_POKEBALL, &value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_MET_LEVEL, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_MET_LEVEL, &value);

    value = GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_OT_GENDER, NULL);
    BoxPokemon_SetValue(boxMon, MON_DATA_OT_GENDER, &value);
    BoxPokemon_ExitDecryptionContext(boxMon, reencrypt);
}
