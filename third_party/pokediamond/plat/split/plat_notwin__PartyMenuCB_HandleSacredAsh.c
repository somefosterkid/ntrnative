/* PartyMenuCB_HandleSacredAsh: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum source)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/party_menu_dp.h"
#include "applications/party_menu/defs.h"
#include "applications/pokemon_summary_screen/main.h"
#include "bag.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "item_use_pokemon.h"
#include "message.h"
#include "nitro/pad/common/pad.h"
#include "party.h"
#include "pokemon.h"
#include "render_window.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_defs/pokemon.h"
#include "system.h"
#include "text.h"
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


enum PartyMenuState PartyMenuCB_HandleSacredAsh(PartyMenuApplicationDP *application)
{
    Pokemon *mon;
    String *string;
    u32 curHP;

    switch (application->sacredAshState) {
    case 0:
        application->currPartySlot = FindNextFaintedMember(application, 0);

        if (application->currPartySlot == 0xFF) {
            MessageLoader_GetString(application->messageLoader, PartyMenu_Text_ItWontHaveAnyEffect, application->tmpString);
            PartyMenu_PrintLongMessage(application, -1, TRUE);
            application->callback = PartyMenuCB_PrintThenWaitABPress;
            PartyMenu_UpdateCursor(application, 0, 1);
            application->currPartySlot = PARTY_MENU_SLOT_CANCEL;

            return PARTY_MENU_STATE_EXEC_CALLBACK_DP;
        }

        if (application->currPartySlot != 0) {
            PartyMenu_UpdateSlotPalette(application, 0);
        }
        // fall-through
    case 1:
        mon = Party_GetPokemonBySlotIndex(application->partyMenu->party, application->currPartySlot);
        Pokemon_ApplyItemEffects(
            mon,
            application->partyMenu->usedItemID,
            0,
            GetCurrentMapLabel(application),
            HEAP_ID_PARTY_MENU);

        curHP = Pokemon_GetValue(mon, MON_DATA_HP, NULL);
        string = MessageLoader_GetNewString(application->messageLoader, PartyMenu_Text_MonRegainedHealth);
        StringTemplate_SetNickname(application->template, 0, Pokemon_GetBoxPokemon(mon));
        StringTemplate_Format(application->template, application->tmpString, string);
        String_Free(string);

        application->partyMembers[application->currPartySlot].statusIcon = SUMMARY_CONDITION_NONE;

        PartyMenu_DrawMemberStatusCondition(application, application->currPartySlot, application->partyMembers[application->currPartySlot].statusIcon);
        PartyMenu_PrintMemberLevel(application, application->currPartySlot);
        PartyMenu_UpdateSlotPalette(application, application->currPartySlot);
        PartyMenu_UpdateCursor(application, application->currPartySlot, 1);
        Sound_PlayEffect(SEQ_SE_DP_KAIFUKU_sseq);

        application->sacredAshState++;
        break;

    case 2:
        mon = Party_GetPokemonBySlotIndex(application->partyMenu->party, application->currPartySlot);
        curHP = Pokemon_GetValue(mon, MON_DATA_HP, NULL);

        application->partyMembers[application->currPartySlot].curHP++;

    PartyMenu_ClearMemberHP(application, application->currPartySlot);
    Window_FillTilemap(&application->windows[PARTY_MENU_WIN_HEALTHBAR_MEMB0 + application->currPartySlot * PARTY_MENU_WIN_NUM_PER_MEMBER], 0);
    PartyMenu_PrintMemberCurrentHP(application, application->currPartySlot);
    PartyMenu_DrawMemberHealthbar(application, application->currPartySlot);

        if (application->partyMembers[application->currPartySlot].curHP == curHP) {
            PartyMenu_PrintLongMessage(application, -1, TRUE);
            application->sacredAshState++;
        }
        break;

    case 3:
        if (Text_IsPrinterActive(application->textPrinterID)) {
            break;
        }

        if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            u8 prevSlot = application->currPartySlot;
            application->currPartySlot = FindNextFaintedMember(application, application->currPartySlot + 1);

            if (application->currPartySlot != 0xFF) {
                Window_EraseMessageBox(&application->windows[PARTY_MENU_WIN_LONG_MESSAGE], 0);
                PartyMenu_UpdateSlotPalette(application, prevSlot);
                application->sacredAshState = 1;
            } else {
                Bag_TryRemoveItem(application->partyMenu->bag, application->partyMenu->usedItemID, 1, HEAP_ID_PARTY_MENU);
                application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DONE;
                application->currPartySlot = PARTY_MENU_SLOT_CANCEL;
                return PARTY_MENU_STATE_FADE_OUT_DP;
            }
        }
        break;
    }

    return PARTY_MENU_STATE_USE_SACRED_ASH_DP;
}
