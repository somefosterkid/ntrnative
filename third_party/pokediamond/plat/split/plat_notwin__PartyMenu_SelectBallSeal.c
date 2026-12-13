/* PartyMenu_SelectBallSeal: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m10 gen: Platinum body on PartyMenuApplicationDP), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/party_menu/defs.h"
#include "menu.h"
#include "string_list.h"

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

void ListMenuItems_Delete(StringList *list);
void PartyMenu_ClearContextWindow(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenuCB_DetachBallSeal_Clear(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenuCB_DetachBallSeal_Cancel(PartyMenuApplicationDP *application);
void PartyMenu_PrintLongMessage(PartyMenuApplicationDP *application, u32 bankEntry, u8 drawBox);

void PartyMenu_SelectBallSeal(PartyMenuApplicationDP *application, int *partyMenuState)
{
    if (application->partyMembers[application->currPartySlot].ballSeal == 0) {
        Menu_Free(application->contextMenu, NULL);
        ListMenuItems_Delete(application->contextMenuChoices);
        application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DONE;
        *partyMenuState = PARTY_MENU_STATE_FADE_OUT_DP;
        return;
    }

    PartyMenu_ClearContextWindow(application);
    PartyMenu_PrintLongMessage(application, PartyMenu_Text_BallCapsuleWillBeDetached, TRUE);

    application->yesnoCallbacks.onYes = PartyMenuCB_DetachBallSeal_Clear;
    application->yesnoCallbacks.onNo = PartyMenuCB_DetachBallSeal_Cancel;
    application->stateAfterMessage = PARTY_MENU_STATE_DRAW_YES_NO_CHOICE_DP;
    *partyMenuState = PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
}
