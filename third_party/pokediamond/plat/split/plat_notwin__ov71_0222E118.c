/* TradeRoom_CachePokemonDisplayData: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "generated/pokemon_data_params.h"
#include "generated/species_data_params.h"
#include "item.h"
#include "pokemon.h"
#include "struct_defs/pokemon.h"
#include "dpcall/ReleaseMonLock.h"

void TradeRoom_CachePokemonDisplayData(Pokemon *mon, TradeRoomMonDisplayData *displayData) {
    s32 temp_r7;
    u16 temp_r0;
    u32 temp_r6;

    temp_r7 = Pokemon_EnterDecryptionContext(mon);
    displayData->pokeBall = (u8) Pokemon_GetValue(mon, MON_DATA_POKEBALL, NULL);
    displayData->species = (u16) Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
    displayData->form = (u8) Pokemon_GetValue(mon, MON_DATA_FORM, NULL);
    displayData->isEgg = (u8) Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL);
    displayData->gender = (u16) Pokemon_GetValue(mon, MON_DATA_GENDER, NULL);
    displayData->ballCapsuleId = (s32) Pokemon_GetValue(mon, MON_DATA_BALL_CAPSULE_ID, NULL);
    temp_r6 = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL);
    ReleaseMonLock(mon, temp_r7);
    temp_r0 = displayData->species;
    if (temp_r0 != 0) {
        displayData->iconShouldFlip = (u16) SpeciesData_GetSpeciesValue((s32) temp_r0, SPECIES_DATA_FLIP_SPRITE);
    }
    if (temp_r6 != 0) {
        displayData->heldItemType = Item_IsMail((u16) temp_r6) + 1;
    }
}
