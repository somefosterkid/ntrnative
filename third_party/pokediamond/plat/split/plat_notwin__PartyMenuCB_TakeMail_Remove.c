/* PartyMenuCB_TakeMail_Remove: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m10 gen: Platinum body on PartyMenuApplicationDP), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/party_menu/defs.h"
#include "bag.h"
#include "constants/heap.h"
#include "generated/items.h"
#include "generated/pokemon_data_params.h"
#include "party.h"
#include "pokemon.h"
#include "struct_defs/pokemon.h"

#include "pch/global_pch.h"
#include "../notwin/party_menu_dp.h"
#include "narc.h"
#include <nitro.h>
#include <string.h>
#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/pokemon.h"
#include "generated/items.h"
#include "applications/mail.h"
#include "applications/party_menu/defs.h"
#include "field/field_system.h"
#include "bag.h"
#include "bg_window.h"
#include "field_move_tasks.h"
#include "font.h"
#include "heap.h"
#include "menu.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "render_window.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "res/text/bank/party_menu.h"
void PartyMenu_PrintLongMessage(PartyMenuApplicationDP *application, u32 bankEntry, u8 drawBox);
void PartyMenu_DrawMemberHeldItem(PartyMenuApplicationDP *application, u8 slot, u16 item);

enum PartyMenuState PartyMenuCB_TakeMail_Remove(PartyMenuApplicationDP *application)
{
    if (Bag_TryAddItem(application->partyMenu->bag, application->partyMembers[application->currPartySlot].heldItem, 1, HEAP_ID_PARTY_MENU) == TRUE) {
        Pokemon *mon = Party_GetPokemonBySlotIndex(application->partyMenu->party, application->currPartySlot);
        enum Item newItem = ITEM_NONE;

        Pokemon_SetValue(mon, MON_DATA_HELD_ITEM, &newItem);
        Pokemon_SetArceusForm(mon);

        application->partyMembers[application->currPartySlot].heldItem = ITEM_NONE;

        PartyMenu_DrawMemberHeldItem(application, application->currPartySlot, application->partyMembers[application->currPartySlot].heldItem);
        PartyMenu_PrintLongMessage(application, PartyMenu_Text_MailWasTakenFromMon, FALSE);
    } else {
        PartyMenu_PrintLongMessage(application, PartyMenu_Text_BagIsFull, FALSE);
    }

    application->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_2_DP;
    return PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
}
