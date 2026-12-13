#include "pch/global_pch.h"
#include "../notwin/party_menu_panels_dp.h"

#include <nitro.h>
#include "constants/heap.h"
#include "constants/pokemon.h"
#include "constants/string.h"
#include "applications/party_menu/defs.h"
#include "bg_window.h"
#include "heap.h"
#include "item.h"
#include "menu.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "system.h"
#include "text.h"
#include "overlay_manager.h"
#include "screen_fade.h"


#define TILEMAP_FILL_VAL_KEEP_PALETTE 0x10

void PartyMenu_UpdateSlotPalette(PartyMenuApplicationDP *application, u8 slot);
void DrawMemberPanels_Standard(PartyMenuApplicationDP *application, const MemberPanelTemplate *templates);
void DrawMemberPanels_UsingEvoItem(PartyMenuApplicationDP *application, const MemberPanelTemplate *templates);
void DrawMemberPanels_TeachingMove(PartyMenuApplicationDP *application, const MemberPanelTemplate *templates);
void DrawMemberPanels_EnteringContest(PartyMenuApplicationDP *application, const MemberPanelTemplate *templates);
void DrawMemberPanels_SelectingOrder(PartyMenuApplicationDP *application, const MemberPanelTemplate *templates);
void DrawMemberPanel(PartyMenuApplicationDP *application, u8 slot, u8 panelXPos, u8 panelYPos, u8 showHPBar);
void SetupRequestedModePanels(PartyMenuApplicationDP *application);
int sub_0206F750(PartyMenuApplicationDP *application);
BOOL CheckItemSacredAsh(u16 item);
int PartyMenuCB_TeachMove_Exit(PartyMenuApplicationDP *application);
int PartyMenuCB_LevelMove_Exit(PartyMenuApplicationDP *application);
extern const MemberPanelTemplate sMemberPanelTemplates[2][MAX_PARTY_SIZE];

void DrawMemberPanel(PartyMenuApplicationDP *application, u8 slot, u8 panelXPos, u8 panelYPos, u8 showHPBar);

void SetupRequestedModePanels(PartyMenuApplicationDP *application);

int sub_0206F750(PartyMenuApplicationDP *application)
{
    if (IsScreenFadeDone() == TRUE) {
        if ((application->partyMenu->mode == PARTY_MENU_MODE_USE_ITEM) || (application->partyMenu->mode == PARTY_MENU_MODE_USE_EVO_ITEM)) {
            if (CheckItemSacredAsh(application->partyMenu->usedItemID) == TRUE) {
                application->stateAfterMessage = PARTY_MENU_STATE_START_DP;
                return PARTY_MENU_STATE_USE_SACRED_ASH_DP;
            }

            return PARTY_MENU_STATE_USE_ITEM_DP;
        } else if (application->partyMenu->mode == PARTY_MENU_MODE_TEACH_MOVE) {
            return PARTY_MENU_STATE_TEACH_MOVE_DP;
        } else if (application->partyMenu->mode == PARTY_MENU_MODE_TEACH_MOVE_DONE) {
            return PartyMenuCB_TeachMove_Exit(application);
        } else if (application->partyMenu->mode == PARTY_MENU_MODE_LEVEL_MOVE_DONE) {
            return PartyMenuCB_LevelMove_Exit(application);
        } else if ((application->partyMenu->mode == PARTY_MENU_MODE_GIVE_MAIL) || (application->partyMenu->mode == PARTY_MENU_MODE_GIVE_MAIL_DONE)) {
            return PARTY_MENU_STATE_14_DP;
        } else if (application->partyMenu->mode == PARTY_MENU_MODE_GIVE_ITEM) {
            return PARTY_MENU_STATE_GIVE_ITEM_DP;
        } else if (application->partyMenu->mode == PARTY_MENU_MODE_GIVE_ITEM_DONE) {
            return PARTY_MENU_STATE_16_DP;
        } else {
            return PARTY_MENU_STATE_DEFAULT_DP;
        }
    }

    return PARTY_MENU_STATE_START_DP;
}
