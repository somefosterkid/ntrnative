#include "pch/global_pch.h"
#include <nitro.h>
#include <string.h>

#include "constants/dp_mon_data.h"
#include "constants/species.h"

#include "heap.h"
#include "pokemon.h"
#include "math_util.h"
#include "unk_02017038.h"
#include "string_gf.h"

void Egg_CreateHatchedMonInternal(Pokemon *egg, enum HeapID heapID)
{
    u16 species;
    u16 moves[LEARNED_MOVES_MAX];
    u8 movesPP[LEARNED_MOVES_MAX];
    u32 personality, otID;
    u8 ivs[STAT_MAX], pokerus;
    u8 i, language, metGame, marks, friendship, fatefulEncounter, form, gender;
    String *string = String_Init(7 + 1, heapID);
    Pokemon *mon = Pokemon_New(heapID);

    species = Pokemon_GetValue(egg, MON_DATA_SPECIES, NULL);

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        moves[i] = Pokemon_GetValue(egg, MON_DATA_MOVE1 + i, NULL);
        movesPP[i] = Pokemon_GetValue(egg, MON_DATA_MOVE1_PP + i, NULL);
    }

    personality = Pokemon_GetValue(egg, MON_DATA_PERSONALITY, NULL);

    for (i = 0; i < STAT_MAX; i++) {
        ivs[i] = Pokemon_GetValue(egg, MON_DATA_HP_IV + i, NULL);
    }

    language = Pokemon_GetValue(egg, MON_DATA_LANGUAGE, NULL);
    metGame = Pokemon_GetValue(egg, DP_MON_DATA_MET_GAME, NULL);
    marks = Pokemon_GetValue(egg, MON_DATA_MARKINGS, NULL);
    pokerus = Pokemon_GetValue(egg, DP_MON_DATA_POKERUS, NULL);
    fatefulEncounter = Pokemon_GetValue(egg, MON_DATA_FATEFUL_ENCOUNTER, NULL);
    Pokemon_GetValue(egg, DP_MON_DATA_OT_NAME_STRING, string);
    gender = Pokemon_GetValue(egg, DP_MON_DATA_OT_GENDER, NULL);
    otID = Pokemon_GetValue(egg, MON_DATA_OT_ID, NULL);
    form = Pokemon_GetValue(egg, MON_DATA_FORM, NULL);

    if (species == SPECIES_MANAPHY) {
        if (Pokemon_GetValue(egg, DP_MON_DATA_EGG_LOCATION, NULL) == SpecialMetLoc_GetId(2, 1)) {
            while (Pokemon_IsPersonalityShiny(otID, personality)) {
                personality = ARNG_Next(personality);
            }
        }
    }

    Pokemon_InitWith(mon, species, 1, INIT_IVS_RANDOM, TRUE, personality, OTID_NOT_SET, 0);

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        Pokemon_SetValue(mon, MON_DATA_MOVE1 + i, &(moves[i]));
        Pokemon_SetValue(mon, MON_DATA_MOVE1_PP + i, &(movesPP[i]));
    }

    for (i = 0; i < STAT_MAX; i++) {
        Pokemon_SetValue(mon, MON_DATA_HP_IV + i, &(ivs[i]));
    }

    Pokemon_SetValue(mon, MON_DATA_LANGUAGE, &language);
    Pokemon_SetValue(mon, DP_MON_DATA_MET_GAME, &metGame);
    Pokemon_SetValue(mon, MON_DATA_MARKINGS, &marks);

    friendship = 120;
    Pokemon_SetValue(mon, MON_DATA_FRIENDSHIP, &friendship);
    Pokemon_SetValue(mon, DP_MON_DATA_POKERUS, &pokerus);
    Pokemon_SetValue(mon, MON_DATA_FATEFUL_ENCOUNTER, &fatefulEncounter);
    Pokemon_SetValue(mon, DP_MON_DATA_OT_NAME_STRING, string);
    Pokemon_SetValue(mon, DP_MON_DATA_OT_GENDER, &gender);
    Pokemon_SetValue(mon, MON_DATA_OT_ID, &otID);
    Pokemon_SetValue(mon, MON_DATA_FORM, &form);

    u16 location = Pokemon_GetValue(egg, DP_MON_DATA_EGG_LOCATION, NULL);
    u8 year = Pokemon_GetValue(egg, DP_MON_DATA_EGG_YEAR, NULL);
    u8 month = Pokemon_GetValue(egg, DP_MON_DATA_EGG_MONTH, NULL);
    u8 day = Pokemon_GetValue(egg, DP_MON_DATA_EGG_DAY, NULL);

    Pokemon_SetValue(mon, DP_MON_DATA_EGG_LOCATION, &location);
    Pokemon_SetValue(mon, DP_MON_DATA_EGG_YEAR, &year);
    Pokemon_SetValue(mon, DP_MON_DATA_EGG_MONTH, &month);
    Pokemon_SetValue(mon, DP_MON_DATA_EGG_DAY, &day);

    location = Pokemon_GetValue(egg, DP_MON_DATA_MET_LOCATION, NULL);
    year = Pokemon_GetValue(egg, DP_MON_DATA_MET_YEAR, NULL);
    month = Pokemon_GetValue(egg, DP_MON_DATA_MET_MONTH, NULL);
    day = Pokemon_GetValue(egg, DP_MON_DATA_MET_DAY, NULL);

    Pokemon_SetValue(mon, DP_MON_DATA_MET_LOCATION, &location);
    Pokemon_SetValue(mon, DP_MON_DATA_MET_YEAR, &year);
    Pokemon_SetValue(mon, DP_MON_DATA_MET_MONTH, &month);
    Pokemon_SetValue(mon, DP_MON_DATA_MET_DAY, &day);

    Pokemon_Copy(mon, egg);
    String_Free(string);
    Heap_Free(mon);
}
