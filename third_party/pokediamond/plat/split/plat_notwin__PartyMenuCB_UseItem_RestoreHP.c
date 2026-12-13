/* PartyMenuCB_UseItem_RestoreHP: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum source)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/party_menu_dp.h"
#include "applications/party_menu/defs.h"
#include "applications/pokemon_summary_screen/main.h"
#include "constants/heap.h"
#include "constants/string.h"
#include "item_use_pokemon.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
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


enum PartyMenuState PartyMenuCB_UseItem_RestoreHP(PartyMenuApplicationDP *application)
{
    PartyMenu *partyMenu = application->partyMenu;

    Party_ApplyItemEffectsToMember(
        partyMenu->party,
        partyMenu->usedItemID,
        application->currPartySlot,
        0,
        GetCurrentMapLabel(application),
        HEAP_ID_PARTY_MENU);

    Pokemon *mon = Party_GetPokemonBySlotIndex(application->partyMenu->party, application->currPartySlot);
    u32 curHP = Pokemon_GetValue(mon, MON_DATA_HP, NULL);

    String *string;
    if (application->partyMembers[application->currPartySlot].curHP == 0) {
        string = MessageLoader_GetNewString(application->messageLoader, PartyMenu_Text_MonRegainedHealth);
    } else if (application->partyMembers[application->currPartySlot].curHP == curHP) {
        string = MessageLoader_GetNewString(application->messageLoader, PartyMenu_Text_MonBecameHealthy);
    } else {
        string = MessageLoader_GetNewString(application->messageLoader, PartyMenu_Text_MonsHPWasRestored);
    }

    StringTemplate_SetNickname(application->template, 0, Pokemon_GetBoxPokemon(mon));
    StringTemplate_SetNumber(application->template, 1, curHP - application->partyMembers[application->currPartySlot].curHP, 3, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_Format(application->template, application->tmpString, string);
    String_Free(string);

    u32 summaryCondition = PokemonSummaryScreen_StatusIconAnimIdx(mon);
    PartyMenu_DrawMemberStatusCondition(application, application->currPartySlot, summaryCondition);

    if (summaryCondition == SUMMARY_CONDITION_NONE) {
        application->partyMembers[application->currPartySlot].statusIcon = SUMMARY_CONDITION_NONE;
        PartyMenu_PrintMemberLevel(application, application->currPartySlot);
    }

    PartyMenu_UpdateSlotPalette(application, application->currPartySlot);
    application->callback = PartyMenuCB_UpdateHPBar;
    Sound_PlayEffect(SEQ_SE_DP_KAIFUKU_sseq);

    return PARTY_MENU_STATE_EXEC_CALLBACK_DP;
}
