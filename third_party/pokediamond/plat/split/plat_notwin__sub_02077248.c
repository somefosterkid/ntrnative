/* sub_02077248: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/party_menu/defs.h"
#include "generated/items.h"
#include "message.h"
#include "render_window.h"

#define PRINT_MESSAGE_PRELOADED (-1)
#include "pch/global_pch.h"
#include "../notwin/party_menu_dp.h"
#include "narc.h"
#include <nitro.h>
#include "constants/heap.h"
#include "constants/moves.h"
#include "constants/pokemon.h"
#include "constants/string.h"
#include "generated/moves.h"
#include "generated/pokemon_data_params.h"
#include "generated/pokemon_stats.h"
#include "struct_defs/pokemon.h"
#include "struct_defs/species.h"
#include "applications/party_menu/defs.h"
#include "applications/pokemon_summary_screen/main.h"
#include "field/field_system.h"
#include "bag.h"
#include "bg_window.h"
#include "font.h"
#include "heap.h"
#include "item.h"
#include "item_use_pokemon.h"
#include "map_header.h"
#include "menu.h"
#include "message.h"
#include "move_table.h"
#include "party.h"
#include "pokemon.h"
#include "render_window.h"
#include "sound_playback.h"
#include "species.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "res/text/bank/party_menu.h"
void PartyMenu_UpdateSlotPalette(PartyMenuApplicationDP *application, u8 slot);
enum PartyMenuState PartyMenuCB_PrintThenWaitABPress(PartyMenuApplicationDP *application);
void PartyMenu_PrintMemberLevel(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_PrintMemberCurrentHP(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_ClearMemberHP(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_DrawMemberHealthbar(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_PrintLongMessage(PartyMenuApplicationDP *application, u32 bankEntry, u8 drawBox);
void PartyMenu_DrawMemberStatusCondition(PartyMenuApplicationDP *application, u8 slot, u8 icon);
enum PartyMenuState PartyMenuCB_UseItem_RestoreHP(PartyMenuApplicationDP *application);
u16 GetCurrentMapLabel(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenuCB_UseItem_RestoreHP(PartyMenuApplicationDP *application);
void PartyMenu_DrawMemberMail(PartyMenuApplicationDP *application, u8 slot);

void sub_02077248(PartyMenuApplicationDP *application)
{
    Window_EraseMessageBox(&application->windows[PARTY_MENU_WIN_SHORT_MESSAGE], TRUE);

    if (application->partyMembers[application->currPartySlot].heldItem == ITEM_NONE) {
        MessageLoader_GetString(application->messageLoader, PartyMenu_Text_MailWasTransferredFromMailbox, application->tmpString);
        PartyMenu_DrawMemberMail(application, application->currPartySlot);
    } else {
        MessageLoader_GetString(application->messageLoader, PartyMenu_Text_MonHoldingItemCannotHoldMail, application->tmpString);
        application->currPartySlot = PARTY_MENU_SLOT_CANCEL;
    }

    PartyMenu_PrintLongMessage(application, PRINT_MESSAGE_PRELOADED, TRUE);

    application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DONE;
    application->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_BEFORE_FADE_DP;
}
