/* SwapPokemonItem: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/party_menu_dp.h"
#include "bag.h"
#include "constants/heap.h"
#include "generated/pokemon_data_params.h"
#include "pokemon.h"
#include "struct_defs/pokemon.h"

void PartyMenu_DrawMemberHeldItem(PartyMenuApplicationDP *application, u8 slot, u16 item);

void SwapPokemonItem(PartyMenuApplicationDP *application, Pokemon *mon, u32 oldItem, u32 newItem)
{
    Bag_TryAddItem(application->partyMenu->bag, (u16)oldItem, 1, HEAP_ID_PARTY_MENU);
    Pokemon_SetValue(mon, MON_DATA_HELD_ITEM, &newItem);
    Pokemon_SetArceusForm(mon);
    application->partyMembers[application->currPartySlot].heldItem = (u16)newItem;
    PartyMenu_DrawMemberHeldItem(application, application->currPartySlot, application->partyMembers[application->currPartySlot].heldItem);
}
