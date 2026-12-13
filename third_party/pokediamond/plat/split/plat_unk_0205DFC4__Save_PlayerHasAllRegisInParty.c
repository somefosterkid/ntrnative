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

u16 GetNumberDigitCount(u32 number);

u16 Item_IsTMHM(u16 item);

u16 Pokedex_GetRatingMessageID_Local(u16 pokemonSeen, u16 reachedEternaCity);

u16 Pokedex_GetRatingMessageID_National(u16 pokemonCaught, u16 playerGender);

u16 SaveData_GetFirstNonEggInParty(SaveData *saveData);

BOOL HasAllLegendaryTitansInParty(SaveData *saveData)
{
    int i, j, titansInParty = 0;
    static const u16 titans[] = { SPECIES_REGIROCK, SPECIES_REGICE, SPECIES_REGISTEEL };
    u16 partySpecies[MAX_PARTY_SIZE];

    Party *party = SaveData_GetParty(saveData);
    int partyCount = Party_GetCurrentCount(party);

    for (i = 0; i < partyCount; i++) {
        partySpecies[i] = Pokemon_GetValue(Party_GetPokemonBySlotIndex(party, i), MON_DATA_SPECIES, NULL);
    }

    for (i = 0; i < 3; i++) {
        for (j = 0; j < partyCount; j++) {
            if (partySpecies[j] == titans[i]) {
                ++titansInParty;
                break;
            }
        }
    }

    if (titansInParty == 3) {
        return TRUE;
    }

    return FALSE;
}

BOOL Task_ShakeMapObject(FieldTask *task);

void MapObject_Shake(FieldTask *task, MapObject *mapObj, u16 times, u16 speed, u16 xOffset, u16 zOffset);

BOOL Task_FlickerMapObject(FieldTask *task);

void MapObject_Flicker(FieldTask *task, MapObject *mapObj, u16 times, u16 delay);
