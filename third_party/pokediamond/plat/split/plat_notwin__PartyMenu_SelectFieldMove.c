/* PartyMenu_SelectFieldMove: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m10 gen: Platinum body on PartyMenuApplicationDP), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field_move_tasks.h"
#include "menu.h"
#include "render_window.h"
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
void PartyMenu_PrintLongMessage(PartyMenuApplicationDP *application, u32 bankEntry, u8 drawBox);

void PartyMenu_SelectFieldMove(PartyMenuApplicationDP *windowLayout, int *partyMenuState)
{
    FieldMoveErrContext fieldMoveErrorCtx;
    u32 fieldMoveResult;
    u32 msgID;

    fieldMoveErrorCtx = (FieldMoveErrContext)FieldMove_GetTaskOrError(FIELD_MOVE_ERROR, windowLayout->partyMenu->menuSelectionResult - 11);

    if (fieldMoveErrorCtx != NULL) {
        fieldMoveResult = fieldMoveErrorCtx(windowLayout->partyMenu->fieldMoveContext);
    } else {
        fieldMoveResult = 1;
    }

    switch (fieldMoveResult) {
    case 0:
        Menu_Free(windowLayout->contextMenu, NULL);
        ListMenuItems_Delete(windowLayout->contextMenuChoices);
        *partyMenuState = PARTY_MENU_STATE_FADE_OUT_DP;
        return;
    case 1:
        msgID = PartyMenu_Text_CantUseThatHere;
        break;
    case 2:
        msgID = PartyMenu_Text_CantBeUsedUntilBadgeIsObtained;
        break;
    case 3:
        msgID = PartyMenu_Text_CantUseWhenYouHaveSomeoneWithYou;
        break;
    case 4:
        msgID = PartyMenu_Text_YoureAlreadySurfing;
        break;
    }

    Window_EraseMessageBox(&windowLayout->windows[33], 1);
    PartyMenu_ClearContextWindow(windowLayout);
    PartyMenu_PrintLongMessage(windowLayout, msgID, TRUE);

    windowLayout->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_DP;
    *partyMenuState = PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
}
