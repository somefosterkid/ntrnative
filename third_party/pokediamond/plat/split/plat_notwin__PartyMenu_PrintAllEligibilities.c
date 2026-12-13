/* PartyMenu_PrintAllEligibilities: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (Platinum PartyMenu_PrintAllEligibilities on the D/P PartyMenuApplicationDP layout), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/party_menu/defs.h"
#include "constants/pokemon.h"
#include "render_window.h"
#include "sprite_system.h"

#include "../notwin/party_menu_dp.h"
#include "render_window.h"
#include "sprite.h"
#include "res/text/bank/party_menu.h"
void PartyMenu_PrintSelectionEligibility(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_ClearContextWindow(PartyMenuApplicationDP *application);
void PartyMenu_PrintShortMessage(PartyMenuApplicationDP *application, u32 entryID, BOOL skipPrintingDelay);

void PartyMenu_PrintAllEligibilities(PartyMenuApplicationDP *application, int *partyMenuState)
{
    for (u8 i = 0; i < application->partyMenu->maxSelectionSlots; i++) {
        if (application->partyMenu->selectionOrder[i] == application->currPartySlot + 1) {
            application->partyMenu->selectionOrder[i] = 0;

            for (u8 j = i; j < application->partyMenu->maxSelectionSlots - 1; j++) {
                application->partyMenu->selectionOrder[j] = application->partyMenu->selectionOrder[j + 1];
                application->partyMenu->selectionOrder[j + 1] = 0;
            }
            break;
        }
    }

    for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
        if (!application->partyMembers[i].isPresent) {
            continue;
        }

        PartyMenu_PrintSelectionEligibility(application, i);
    }

    Window_EraseMessageBox(&application->windows[PARTY_MENU_WIN_MEDIUM_MESSAGE], TRUE);
    PartyMenu_ClearContextWindow(application);
    PartyMenu_PrintShortMessage(application, PartyMenu_Text_ChooseAPokemon, TRUE);
    Sprite_SetExplicitPalette2(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], 0);

    *partyMenuState = PARTY_MENU_STATE_DEFAULT_DP;
}
