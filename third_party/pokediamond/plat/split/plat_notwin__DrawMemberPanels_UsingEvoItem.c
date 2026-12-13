/* DrawMemberPanels_UsingEvoItem: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/party_menu_dp.h"
#include "../notwin/party_menu_panels_dp.h"
#include "constants/pokemon.h"

void PartyMenu_DrawMemberPokeBall(PartyMenuApplicationDP *application, u8 slot, u16 x, u16 y);
void PartyMenu_DrawMemberHeldItem(PartyMenuApplicationDP *application, u8 slot, u16 item);
void PartyMenu_AlignMemberHeldItem(PartyMenuApplicationDP *application, u8 slot, s16 x, s16 y);
void PartyMenu_DrawMemberBallSeal(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_AlignMemberBallSeal(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_DrawMemberStatusCondition(PartyMenuApplicationDP *application, u8 slot, u8 status);
void PartyMenu_DrawMemberSpeciesIcon(PartyMenuApplicationDP *application, u8 slot, u16 x, u16 y);
void DrawMemberPanel(PartyMenuApplicationDP *application, u8 slot, u8 panelXPos, u8 panelYPos, u8 showHPBar);
void DrawEmptyMemberPanel(PartyMenuApplicationDP *application, u8 slot, s16 x, s16 y);
void DrawMemberTouchScreenButton(PartyMenuApplicationDP *application, u8 slot, u8 anim);
u8 PartyMenu_LoadMember(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_PrintMemberComment_CanUseEvoItem(PartyMenuApplicationDP *application, u8 slot);

void DrawMemberPanels_UsingEvoItem(PartyMenuApplicationDP *application, const MemberPanelTemplate *templates)
{
    for (u8 slot = 0; slot < MAX_PARTY_SIZE; slot++) {
        if (PartyMenu_LoadMember(application, slot) == TRUE) {
            DrawMemberPanel(application, slot, templates[slot].panelX, templates[slot].panelY, FALSE);
            PartyMenu_PrintMemberComment_CanUseEvoItem(application, slot);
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
