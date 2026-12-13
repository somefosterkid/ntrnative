/* sub_02042F6C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/pokemon_data_params.h"
#include "constants/heap.h"
#include "field/field_system.h"
#include "generated/ribbons.h"
#include "heap.h"
#include "math_util.h"
#include "mystery_gift.h"
#include "nitro/os/common/tick.h"
#include "party.h"
#include "pokemon.h"
#include "ribbon.h"
#include "ribbon_save_data.h"
#include "save_catchrecords.h"
#include "save_player.h"
#include "string_gf.h"
#include "struct_defs/pokemon.h"
#include "trainer_info.h"
#include "unk_02017038.h"
#include "unk_02092494.h"
#include "dp_mon_data.h"

GiftData *GetCurrentPgtData(FieldSystem *fieldSystem);

void sub_02042F6C(FieldSystem *fieldSystem)
{
    GiftData *giftData = GetCurrentPgtData(fieldSystem);
    TrainerInfo *trainerInfo = SaveData_GetTrainerInfo(fieldSystem->saveData);
    Pokemon *tmpPoke = NULL;

    Pokemon *mon = &giftData->pokemonGiftData.pokemon;
    u8 *giftSpecialRibbons = giftData->pokemonGiftData.specialRibbonsDescIDs;
    int metLocation = Pokemon_GetValue(mon, MON_DATA_EGG_LOCATION, NULL);
    u32 giftPersonality = Pokemon_GetValue(mon, MON_DATA_PERSONALITY, NULL);
    u32 giftOtID = Pokemon_GetValue(mon, MON_DATA_OT_ID, NULL);
    u32 personality = ARNG_Next(OS_GetTick());

    if (giftPersonality == 0) {
        (void)0;
    } else if (giftPersonality == 1) {
        while (Pokemon_IsPersonalityShiny(giftOtID, personality)) {
            personality = ARNG_Next(personality);
        }
    } else {
        personality = giftPersonality;
    }

    sub_020780C4(mon, personality);
    u32 tmp = Pokemon_GetGender(mon);

    Pokemon_SetValue(mon, MON_DATA_GENDER, &tmp);

    // couldn't get a match without reusing the variable
    tmp = Pokemon_GetValue(mon, MON_DATA_HP_IV, NULL) + Pokemon_GetValue(mon, MON_DATA_ATK_IV, NULL) + Pokemon_GetValue(mon, MON_DATA_DEF_IV, NULL) + Pokemon_GetValue(mon, MON_DATA_SPEED_IV, NULL) + Pokemon_GetValue(mon, MON_DATA_SPATK_IV, NULL) + Pokemon_GetValue(mon, MON_DATA_SPDEF_IV, NULL);

    if (tmp == 0) {
        u32 rand = LCRNG_Next();
        personality = (rand & (0x1F << 0)) >> 0; // couldn't get a match without reusing the variable

        Pokemon_SetValue(mon, MON_DATA_HP_IV, &personality);

        personality = (rand & (0x1F << 5)) >> 5;
        Pokemon_SetValue(mon, MON_DATA_ATK_IV, &personality);

        personality = (rand & (0x1F << 10)) >> 10;
        Pokemon_SetValue(mon, MON_DATA_DEF_IV, &personality);

        rand = LCRNG_Next();
        personality = (rand & (0x1F << 0)) >> 0;
        Pokemon_SetValue(mon, MON_DATA_SPEED_IV, &personality);

        personality = (rand & (0x1F << 5)) >> 5;
        Pokemon_SetValue(mon, MON_DATA_SPATK_IV, &personality);

        personality = (rand & (0x1F << 10)) >> 10;
        Pokemon_SetValue(mon, MON_DATA_SPDEF_IV, &personality);
    }

    u8 *specialRibbons = SaveData_GetRibbons(fieldSystem->saveData);

    if (Pokemon_GetValue(mon, MON_DATA_RED_RIBBON, NULL)) {
        specialRibbons[Ribbon_TryGetSpecialDescriptionID(RIBBON_RED)] = giftSpecialRibbons[0];
    }

    if (Pokemon_GetValue(mon, MON_DATA_GREEN_RIBBON, NULL)) {
        specialRibbons[Ribbon_TryGetSpecialDescriptionID(RIBBON_GREEN)] = giftSpecialRibbons[1];
    }

    if (Pokemon_GetValue(mon, MON_DATA_BLUE_RIBBON, NULL)) {
        specialRibbons[Ribbon_TryGetSpecialDescriptionID(RIBBON_BLUE)] = giftSpecialRibbons[2];
    }

    if (Pokemon_GetValue(mon, MON_DATA_FESTIVAL_RIBBON, NULL)) {
        specialRibbons[Ribbon_TryGetSpecialDescriptionID(RIBBON_FESTIVAL)] = giftSpecialRibbons[3];
    }

    if (Pokemon_GetValue(mon, MON_DATA_CARNIVAL_RIBBON, NULL)) {
        specialRibbons[Ribbon_TryGetSpecialDescriptionID(RIBBON_CARNIVAL)] = giftSpecialRibbons[4];
    }

    if (Pokemon_GetValue(mon, MON_DATA_CLASSIC_RIBBON, NULL)) {
        specialRibbons[Ribbon_TryGetSpecialDescriptionID(RIBBON_CLASSIC)] = giftSpecialRibbons[5];
    }

    if (Pokemon_GetValue(mon, MON_DATA_PREMIER_RIBBON, NULL)) {
        specialRibbons[Ribbon_TryGetSpecialDescriptionID(RIBBON_PREMIER)] = giftSpecialRibbons[6];
    }

    if (Pokemon_GetValue(mon, MON_DATA_MARINE_RIBBON, NULL)) {
        specialRibbons[Ribbon_TryGetSpecialDescriptionID(RIBBON_HOENN_MARINE)] = giftSpecialRibbons[7];
    }

    if (Pokemon_GetValue(mon, MON_DATA_LAND_RIBBON, NULL)) {
        specialRibbons[Ribbon_TryGetSpecialDescriptionID(RIBBON_HOENN_LAND)] = giftSpecialRibbons[8];
    }

    if (Pokemon_GetValue(mon, MON_DATA_SKY_RIBBON, NULL)) {
        specialRibbons[Ribbon_TryGetSpecialDescriptionID(RIBBON_HOENN_SKY)] = giftSpecialRibbons[9];
    }

    if (giftData->pokemonGiftData.hasCustomOT == FALSE) {
        String *playerName = TrainerInfo_NameNewString(trainerInfo, HEAP_ID_FIELD3);
        u32 playerID = TrainerInfo_ID(trainerInfo);
        u32 playerGender = TrainerInfo_Gender(trainerInfo);

        tmpPoke = Pokemon_New(HEAP_ID_FIELD3);

        Pokemon_Copy(mon, tmpPoke);
        Pokemon_SetValue(tmpPoke, MON_DATA_OT_NAME_STRING, playerName);
        Pokemon_SetValue(tmpPoke, MON_DATA_OT_ID, &playerID);
        Pokemon_SetValue(tmpPoke, MON_DATA_OT_GENDER, &playerGender);

        mon = tmpPoke;
        String_Free(playerName);
    }

    UpdateMonStatusAndTrainerInfo(mon, trainerInfo, 4, SpecialMetLoc_GetId(2, metLocation), HEAP_ID_FIELD3);

    Pokemon_CalcLevelAndStats(mon);

    Party *party = SaveData_GetParty(fieldSystem->saveData);
    BOOL added = Party_AddPokemon(party, mon);

    if (added) {
        SaveData_UpdateCatchRecords(fieldSystem->saveData, mon);
    }

    if (tmpPoke) {
        Heap_Free(tmpPoke);
    }
}
