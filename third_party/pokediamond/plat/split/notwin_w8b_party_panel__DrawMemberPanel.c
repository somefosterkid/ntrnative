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
int PartyMenuCB_TeachMove_Exit(PartyMenuApplicationDP *application);
int PartyMenuCB_LevelMove_Exit(PartyMenuApplicationDP *application);
extern const MemberPanelTemplate sMemberPanelTemplates[2][MAX_PARTY_SIZE];

void DrawMemberPanel(PartyMenuApplicationDP *application, u8 slot, u8 panelXPos, u8 panelYPos, u8 showHPBar)
{
    const u16 *panel;
    if (slot == 0 || (application->partyMenu->type != PARTY_MENU_TYPE_BASIC && slot == 1)) {
        panel = application->leadMemberPanel;
    } else {
        panel = application->backMemberPanel;
    }

    application->partyMembers[slot].panelXPos = panelXPos;
    application->partyMembers[slot].panelYPos = panelYPos;

    Bg_CopyToTilemapRect(
        application->bgConfig,
        BG_LAYER_MAIN_2,
        panelXPos,
        panelYPos,
        MEMBER_PANEL_WIDTH,
        MEMBER_PANEL_HEIGHT,
        panel,
        0,
        0,
        MEMBER_PANEL_WIDTH,
        MEMBER_PANEL_HEIGHT);

    if (showHPBar == FALSE) {
        Bg_FillTilemapRect(application->bgConfig, BG_LAYER_MAIN_2, 0x17, panelXPos + 6, panelYPos + 3, 9, 1, TILEMAP_FILL_VAL_KEEP_PALETTE);
    }

    Bg_ChangeTilemapRectPalette(application->bgConfig, 2, panelXPos, panelYPos, MEMBER_PANEL_WIDTH, MEMBER_PANEL_HEIGHT, 3 + slot);
    PartyMenu_UpdateSlotPalette(application, slot);
}

void SetupRequestedModePanels(PartyMenuApplicationDP *application)
{
    const MemberPanelTemplate *templates;

    if (application->partyMenu->type == PARTY_MENU_TYPE_MULTI_BATTLE) {
        templates = sMemberPanelTemplates[1];
    } else {
        templates = sMemberPanelTemplates[0];
    }

    if (application->partyMenu->mode == PARTY_MENU_MODE_USE_EVO_ITEM) {
        DrawMemberPanels_UsingEvoItem(application, templates);
    } else if (application->partyMenu->mode == PARTY_MENU_MODE_TEACH_MOVE) {
        DrawMemberPanels_TeachingMove(application, templates);
    } else if (application->partyMenu->mode == PARTY_MENU_MODE_CONTEST) {
        DrawMemberPanels_EnteringContest(application, templates);
    } else if (application->partyMenu->mode == PARTY_MENU_MODE_SELECT_CONFIRM
        || application->partyMenu->mode == PARTY_MENU_MODE_BATTLE_TOWER) {
        DrawMemberPanels_SelectingOrder(application, templates);
    } else {
        DrawMemberPanels_Standard(application, templates);
    }

    Bg_ScheduleTilemapTransfer(application->bgConfig, BG_LAYER_MAIN_2);
    Bg_ScheduleTilemapTransfer(application->bgConfig, BG_LAYER_SUB_0);
}

int sub_0206F750(PartyMenuApplicationDP *application);
