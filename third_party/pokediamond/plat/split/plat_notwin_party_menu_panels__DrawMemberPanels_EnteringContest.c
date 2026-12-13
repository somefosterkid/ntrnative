/* m10: D/P party menu functions with no Platinum twin (D/P PartyMenuApplication layout): Platinum text on the D/P struct */
#include "pch/global_pch.h"
#include "../notwin/party_menu_panels_dp.h"
#include "narc.h"
#include <nitro/gx/gx_load.h>
#include <nnsys/g2d/g2d_Image.h>
#include "constants/pokemon.h"
#include "generated/items.h"
#include "applications/party_menu/defs.h"
#include "applications/pokemon_summary_screen/main.h"
#include "graphics.h"
#include "grid_menu_cursor_position.h"
#include "gx_layers.h"
#include "heap.h"
#include "item.h"
#include "narc.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sprite_util.h"
#include "unk_0208C098.h"
#include "vram_transfer.h"

void PartyMenu_DrawMemberPanelData(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_DrawMemberPokeBall(PartyMenuApplicationDP *application, u8 slot, u16 x, u16 y);
void PartyMenu_DrawMemberHeldItem(PartyMenuApplicationDP *application, u8 slot, u16 item);
void PartyMenu_AlignMemberHeldItem(PartyMenuApplicationDP *application, u8 slot, s16 x, s16 y);
void PartyMenu_DrawMemberBallSeal(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_AlignMemberBallSeal(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_DrawMemberStatusCondition(PartyMenuApplicationDP *application, u8 slot, u8 status);
void PartyMenu_DrawMemberSpeciesIcon(PartyMenuApplicationDP *application, u8 slot, u16 x, u16 y);
void PartyMenu_PrintMemberComment_IsContestEligible(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_PrintMemberNameAndLevel(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_PrintSelectionEligibility(PartyMenuApplicationDP *application, u8 slot);
void DrawMemberPanel(PartyMenuApplicationDP *application, u8 slot, u8 panelXPos, u8 panelYPos, u8 showHPBar);
void DrawEmptyMemberPanel(PartyMenuApplicationDP *application, u8 slot, s16 x, s16 y);
void DrawMemberTouchScreenButton(PartyMenuApplicationDP *application, u8 slot, u8 anim);
u8 PartyMenu_LoadMember(PartyMenuApplicationDP *application, u8 slot);

void DrawMemberPanels_Standard(PartyMenuApplicationDP *application, const MemberPanelTemplate *templates);
void DrawMemberPanels_EnteringContest(PartyMenuApplicationDP *application, const MemberPanelTemplate *templates);
void DrawMemberPanels_SelectingOrder(PartyMenuApplicationDP *application, const MemberPanelTemplate *templates);

void DrawMemberPanels_Standard(PartyMenuApplicationDP *application, const MemberPanelTemplate *templates);

void DrawMemberPanels_EnteringContest(PartyMenuApplicationDP *application, const MemberPanelTemplate *templates)
{
    for (u8 slot = 0; slot < MAX_PARTY_SIZE; slot++) {
        if (PartyMenu_LoadMember(application, slot) == TRUE) {
            DrawMemberPanel(application, slot, templates[slot].panelX, templates[slot].panelY, FALSE);
            PartyMenu_PrintMemberComment_IsContestEligible(application, slot);
            PartyMenu_DrawMemberSpeciesIcon(application, slot, templates[slot].speciesIconX, templates[slot].speciesIconY);
            PartyMenu_DrawMemberPokeBall(application, slot, templates[slot].ballSpriteX, templates[slot].ballSpriteY);
            PartyMenu_DrawMemberHeldItem(application, slot, application->partyMembers[slot].heldItem);
            PartyMenu_AlignMemberHeldItem(application, slot, templates[slot].speciesIconX, templates[slot].speciesIconY);
            PartyMenu_DrawMemberBallSeal(application, slot);
            PartyMenu_AlignMemberBallSeal(application, slot);
            PartyMenu_DrawMemberStatusCondition(application, slot, application->partyMembers[slot].statusIcon);
            DrawMemberTouchScreenButton(application, slot, 0);
        } else {
            DrawEmptyMemberPanel(application, slot, templates[slot].panelX, templates[slot].panelY);
        }
    }
}

void DrawMemberPanels_SelectingOrder(PartyMenuApplicationDP *application, const MemberPanelTemplate *templates)
{
    for (u8 slot = 0; slot < MAX_PARTY_SIZE; slot++) {
        if (PartyMenu_LoadMember(application, slot) == TRUE) {
            DrawMemberPanel(application, slot, templates[slot].panelX, templates[slot].panelY, FALSE);
            PartyMenu_PrintMemberNameAndLevel(application, slot);
            PartyMenu_PrintSelectionEligibility(application, slot);
            PartyMenu_DrawMemberSpeciesIcon(application, slot, templates[slot].speciesIconX, templates[slot].speciesIconY);
            PartyMenu_DrawMemberPokeBall(application, slot, templates[slot].ballSpriteX, templates[slot].ballSpriteY);
            PartyMenu_DrawMemberHeldItem(application, slot, application->partyMembers[slot].heldItem);
            PartyMenu_AlignMemberHeldItem(application, slot, templates[slot].speciesIconX, templates[slot].speciesIconY);
            PartyMenu_DrawMemberBallSeal(application, slot);
            PartyMenu_AlignMemberBallSeal(application, slot);
            PartyMenu_DrawMemberStatusCondition(application, slot, application->partyMembers[slot].statusIcon);
            DrawMemberTouchScreenButton(application, slot, 0);
        } else {
            DrawEmptyMemberPanel(application, slot, templates[slot].panelX, templates[slot].panelY);
        }
    }
}
