/* ProcessPokemonItemSwap: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/party_menu/defs.h"
#include "applications/party_menu/windows.h"
#include "bag.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/menu.h"
#include "item.h"
#include "menu.h"
#include "message.h"
#include "party.h"
#include "string_template.h"
#include "struct_defs/pokemon.h"

int ProcessPokemonItemSwap(PartyMenuApplication *application);
void UpdatePokemonWithItem(PartyMenuApplication *application, Pokemon *mon);
int ResetWindowOnInput(PartyMenuApplication *application);
void SwapPokemonItem(PartyMenuApplication *application, Pokemon *mon, u32 oldItem, u32 newItem);

#include "../notwin/party_menu_dp.h"
#include "res/text/bank/party_menu.h"

int ProcessPokemonItemSwap(PartyMenuApplication *application)
{
    switch (Menu_ProcessInputAndHandleExit(application->contextMenu, HEAP_ID_PARTY_MENU)) {
    case MENU_YES: {
        Pokemon *mon = Party_GetPokemonBySlotIndex(application->partyMenu->party, application->currPartySlot);
        u32 v4 = application->partyMenu->usedItemID;
        u32 v5 = application->partyMembers[application->currPartySlot].heldItem;

        UpdatePokemonWithItem(application, mon);

        if (Bag_TryAddItem(application->partyMenu->bag, (u16)v5, 1, HEAP_ID_PARTY_MENU) == FALSE) {
            SwapPokemonItem(application, mon, v4, v5);
            MessageLoader_GetString(application->messageLoader, PartyMenu_Text_BagIsFull, application->tmpString);
        } else {
            if (Item_IsMail(application->partyMenu->usedItemID) == 1) {
                Bag_TryRemoveItem(application->partyMenu->bag, (u16)v5, 1, HEAP_ID_PARTY_MENU);
                SwapPokemonItem(application, mon, v4, v5);
                application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_WRITE_MAIL;
                return PARTY_MENU_STATE_FADE_OUT_DP;
            }

            MessageLoader_GetString(application->messageLoader, PartyMenu_Text_ItemWasTakenAndReplacedWithItem, application->tmpFormat);
            StringTemplate_SetItemName(application->template, 1, v5);
            StringTemplate_SetItemName(application->template, 2, v4);
            StringTemplate_Format(application->template, application->tmpString, application->tmpFormat);
        }

        Window_FillTilemap(&application->windows[34], 15);
        PartyMenu_AddLongMessagePrinter(application);
    }
        return PARTY_MENU_STATE_CONFIRM_ITEM_UPDATE_DP;
    case 0xfffffffe:
        return ResetWindowOnInput(application);
    }

    return PARTY_MENU_STATE_HELD_ITEM_SWAP_DP;
}
