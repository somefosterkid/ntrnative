#include "pch/global_pch.h"
#include "unk_0205DFC4.h"

#include <nitro.h>

#include "struct_decls/map_object.h"

#include "field/field_system.h"

#include "field_task.h"
#include "heap.h"
#include "map_object.h"
#include "math_util.h"
#include "party.h"
#include "pokedex.h"
#include "pokemon.h"
#include "savedata.h"

#include "res/text/bank/pokedex_ratings.h"

typedef struct MapObjectShakeData {
    MapObject *mapObj;
    fx32 xOffset;
    fx32 zOffset;
    u16 times;
    u16 degrees;
    u16 speed;
} MapObjectShakeData;

typedef struct MapObjectFlickerData {
    MapObject *mapObj;
    u16 times;
    u16 delay;
    u8 timer;
    u8 hiddenFlag;
} MapObjectFlickerData;

static u8 GetPartnerGameCode(void);
u8 sub_0205E6D8(SaveData *saveData);

/* D/P message IDs differ from Platinum */
u16 Pokedex_GetRatingMessageID_National(u16 pokemonCaught, u16 playerGender)
{
    if (pokemonCaught <= 39) {
        return 19;
    }

    if (pokemonCaught <= 59) {
        return 20;
    }

    if (pokemonCaught <= 89) {
        return 21;
    }

    if (pokemonCaught <= 119) {
        return 22;
    }

    if (pokemonCaught <= 149) {
        return 23;
    }

    if (pokemonCaught <= 189) {
        return 24;
    }

    if (pokemonCaught <= 229) {
        return 25;
    }

    if (pokemonCaught <= 269) {
        return 26;
    }

    if (pokemonCaught <= 309) {
        return 27;
    }

    if (pokemonCaught <= 349) {
        return 28;
    }

    if (pokemonCaught <= 379) {
        return 29;
    }

    if (pokemonCaught <= 409) {
        return 30;
    }

    if (pokemonCaught <= 429) {
        if (playerGender) {
            return 32;
        } else {
            return 31;
        }
    }

    if (pokemonCaught <= 449) {
        return 33;
    }

    if (pokemonCaught <= 459) {
        return 34;
    }

    if (pokemonCaught <= 469) {
        return 35;
    }

    if (pokemonCaught <= 475) {
        return 36;
    }

    if (pokemonCaught <= 481) {
        return 37;
    }

    if (playerGender) {
        return 39;
    } else {
        return 38;
    }
}
