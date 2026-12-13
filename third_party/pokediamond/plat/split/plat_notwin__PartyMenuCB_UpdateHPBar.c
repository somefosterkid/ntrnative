/* PartyMenuCB_UpdateHPBar: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum source)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/party_menu_dp.h"
#include "applications/party_menu/defs.h"
#include "bg_window.h"
#include "party.h"
#include "pokemon.h"
#include "struct_defs/pokemon.h"
#include "dp_mon_data.h"

u16 GetCurrentMapLabel(PartyMenuApplicationDP *application);
void PartyMenu_ClearMemberHP(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_PrintMemberCurrentHP(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_DrawMemberHealthbar(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_PrintLongMessage(PartyMenuApplicationDP *application, int messageIndex, BOOL doAsync);
void PartyMenu_DrawMemberStatusCondition(PartyMenuApplicationDP *application, u8 slot, u8 icon);
void PartyMenu_PrintMemberLevel(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_UpdateSlotPalette(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_UpdateCursor(PartyMenuApplicationDP *application, u8 slot, u8 palette);
void PartyMenu_DrawMemberPanelData(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_LoadMemberWindowTiles(PartyMenuApplicationDP *application, u8 slot);
u8 FindNextFaintedMember(PartyMenuApplicationDP *application, u8 startIndex);
enum PartyMenuState PartyMenuCB_PrintThenWaitABPress(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenuCB_LevelUp(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenuCB_UpdateHPBar(PartyMenuApplicationDP *application);

#include "res/text/bank/party_menu.h"


enum PartyMenuState PartyMenuCB_UpdateHPBar(PartyMenuApplicationDP *application)
{
    Pokemon *mon = Party_GetPokemonBySlotIndex(application->partyMenu->party, application->currPartySlot);
    u32 curHP = Pokemon_GetValue(mon, MON_DATA_HP, NULL);

    if (application->partyMembers[application->currPartySlot].curHP != curHP) {
        application->partyMembers[application->currPartySlot].curHP++;
    }

    PartyMenu_ClearMemberHP(application, application->currPartySlot);
    Window_FillTilemap(&application->windows[PARTY_MENU_WIN_HEALTHBAR_MEMB0 + application->currPartySlot * PARTY_MENU_WIN_NUM_PER_MEMBER], 0);
    PartyMenu_PrintMemberCurrentHP(application, application->currPartySlot);
    PartyMenu_DrawMemberHealthbar(application, application->currPartySlot);

    if (application->partyMembers[application->currPartySlot].curHP == curHP) {
        PartyMenu_PrintLongMessage(application, -1, TRUE);
        application->callback = PartyMenuCB_PrintThenWaitABPress;
    }

    return PARTY_MENU_STATE_EXEC_CALLBACK_DP;
}
