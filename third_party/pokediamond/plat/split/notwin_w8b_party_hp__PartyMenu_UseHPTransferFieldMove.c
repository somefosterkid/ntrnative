#include "pch/global_pch.h"
#include "../notwin/party_menu_dp.h"

#include <nitro.h>
#include "constants/heap.h"
#include "constants/pokemon.h"
#include "constants/string.h"
#include "generated/pokemon_data_params.h"
#include "struct_defs/pokemon.h"
#include "applications/party_menu/defs.h"
#include "bg_window.h"
#include "heap.h"
#include "journal.h"
#include "field/field_system.h"
#include "menu.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "render_window.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "sprite.h"
#include "system.h"
#include "text.h"
#include "res/text/bank/party_menu.h"

#define PRINT_MESSAGE_PRELOADED -1
enum PartyMenuInput {
    PARTY_MENU_INPUT_CONFIRM,
    PARTY_MENU_INPUT_DIRECTION_PAD,
    PARTY_MENU_INPUT_TOUCH_SCREEN,
    PARTY_MENU_INPUT_CANCEL,
    PARTY_MENU_INPUT_4,
    PARTY_MENU_INPUT_NONE
};

void PartyMenu_ResetCursor(PartyMenuApplicationDP *application);
void PartyMenu_PrintLongMessage(PartyMenuApplicationDP *application, int messageIndex, BOOL doAsync);
void PartyMenu_PrintShortMessage(PartyMenuApplicationDP *application, int messageIndex, BOOL doAsync);
u8 PartyMenu_HandleNavigationAndTouchScreen(PartyMenuApplicationDP *application);
void PartyMenu_ClearMemberHP(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_PrintMemberCurrentHP(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_DrawMemberHealthbar(PartyMenuApplicationDP *application, u8 slot);
int PartyMenuCB_TeachMove(PartyMenuApplicationDP *application);
u8 CheckCanUseHPTransferFieldMove(PartyMenuApplicationDP *application);
BOOL PartyMenu_HPTransferUpdateHP(PartyMenuApplicationDP *application, u8 slot, s8 hpAmount);
int PartyMenu_UseHPTransferFieldMove(PartyMenuApplicationDP *application);
u8 HandleSpecialInput(PartyMenuApplicationDP *application);

enum FieldMoveTransferHPTarget {
    HP_TRANSFER_VALID_TARGET,
    HP_TRANSFER_INVALID_TARGET,
    HP_TRANSFER_EGG_TARGET
};

int PartyMenu_UseHPTransferFieldMove(PartyMenuApplicationDP *application)
{
    switch (application->monHpTransfer[HP_TRANSFER_STATE]) {
    case HP_TRANSFER_STATE_HANDLE_INPUT:
        if (JOY_NEW(PAD_BUTTON_A)) {
            if (application->currPartySlot >= MAX_PARTY_SIZE) { // cancel button
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                PartyMenu_ResetCursor(application);
                return PARTY_MENU_STATE_DEFAULT_DP;
            } else {
                switch (CheckCanUseHPTransferFieldMove(application)) {
                case HP_TRANSFER_VALID_TARGET:
                    Sound_PlayEffect(SEQ_SE_DP_KAIFUKU_sseq);
                    Sprite_SetExplicitPalette2(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], 1);

                    if (application->partyMembers[application->currPartySlot].maxHP - application->partyMembers[application->currPartySlot].curHP < application->monHpTransfer[HP_TRANSFER_HP_BUFFER]) {
                        application->monHpTransfer[HP_TRANSFER_HP_BUFFER] = application->partyMembers[application->currPartySlot].maxHP - application->partyMembers[application->currPartySlot].curHP;
                    }

                    application->monHpTransfer[HP_TRANSFER_STATE] = HP_TRANSFER_STATE_DONATE_HP;
                    application->monHpTransfer[HP_TRANSFER_COUNTER] = 0;
                    break;
                case HP_TRANSFER_INVALID_TARGET:
                    Sound_PlayEffect(SE_CONFIRM_sseq_3);
                    application->monHpTransfer[HP_TRANSFER_STATE] = HP_TRANSFER_STATE_SELECT_TARGET;
                    return PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
                case HP_TRANSFER_EGG_TARGET:
                    Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
                    return PARTY_MENU_STATE_HP_TRANSFER_FIELD_MOVE_DP;
                }
            }
        }

        if (JOY_NEW(PAD_BUTTON_B)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            PartyMenu_ResetCursor(application);
            return PARTY_MENU_STATE_DEFAULT_DP;
        }

        if (PartyMenu_HandleNavigationAndTouchScreen(application) == PARTY_MENU_INPUT_TOUCH_SCREEN) {
            if (application->currPartySlot == application->selectTargetSlot) {
                PartyMenu_ResetCursor(application);
                return PARTY_MENU_STATE_DEFAULT_DP;
            } else {
                switch (CheckCanUseHPTransferFieldMove(application)) {
                case HP_TRANSFER_VALID_TARGET:
                    Sound_PlayEffect(SEQ_SE_DP_KAIFUKU_sseq);
                    Sprite_SetExplicitPalette2(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], 1);

                    if (application->partyMembers[application->currPartySlot].maxHP - application->partyMembers[application->currPartySlot].curHP < application->monHpTransfer[HP_TRANSFER_HP_BUFFER]) {
                        application->monHpTransfer[HP_TRANSFER_HP_BUFFER] = application->partyMembers[application->currPartySlot].maxHP - application->partyMembers[application->currPartySlot].curHP;
                    }

                    application->monHpTransfer[HP_TRANSFER_STATE] = HP_TRANSFER_STATE_DONATE_HP;
                    application->monHpTransfer[HP_TRANSFER_COUNTER] = 0;
                    break;
                case HP_TRANSFER_INVALID_TARGET:
                    application->monHpTransfer[HP_TRANSFER_STATE] = HP_TRANSFER_STATE_SELECT_TARGET;
                    return PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
                case HP_TRANSFER_EGG_TARGET:
                    Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
                    return PARTY_MENU_STATE_HP_TRANSFER_FIELD_MOVE_DP;
                }
            }
        }
        break;
    case HP_TRANSFER_STATE_SELECT_TARGET:
        if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            Window_EraseMessageBox(&application->windows[34], 1);
            Sprite_SetExplicitPalette2(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], 0);
            PartyMenu_PrintShortMessage(application, PartyMenu_Text_UseOnWhichPokemon, TRUE);
            application->monHpTransfer[HP_TRANSFER_STATE] = HP_TRANSFER_STATE_HANDLE_INPUT;
        }
        break;
    case HP_TRANSFER_STATE_DONATE_HP:
        if (PartyMenu_HPTransferUpdateHP(application, application->selectTargetSlot, -1) == TRUE) {
            Sound_PlayEffect(SEQ_SE_DP_KAIFUKU_sseq);
            application->monHpTransfer[HP_TRANSFER_STATE] = HP_TRANSFER_STATE_RECEIVE_HP;
            application->monHpTransfer[HP_TRANSFER_COUNTER] = 0;
        }
        break;
    case HP_TRANSFER_STATE_RECEIVE_HP:
        if (PartyMenu_HPTransferUpdateHP(application, application->currPartySlot, 1) == TRUE) {
            Pokemon *mon = Party_GetPokemonBySlotIndex(application->partyMenu->party, application->currPartySlot);
            String *string = MessageLoader_GetNewString(application->messageLoader, PartyMenu_Text_MonsHPWasRestored);

            StringTemplate_SetNickname(application->template, 0, Pokemon_GetBoxPokemon(mon));
            StringTemplate_SetNumber(application->template, 1, application->monHpTransfer[HP_TRANSFER_COUNTER], 3, 0, 1);
            StringTemplate_Format(application->template, application->tmpString, string);
            String_Free(string);
            PartyMenu_PrintLongMessage(application, PRINT_MESSAGE_PRELOADED, TRUE);

            void *journalEntryLocationEvent = JournalEntry_CreateEventUsedMove((u8)application->monHpTransfer[HP_TRANSFER_JOURNAL_MOVE_IDX], 0, HEAP_ID_PARTY_MENU);
            FieldSystem *fieldSystem = application->partyMenu->fieldSystem;
            JournalEntry_SaveData(fieldSystem->journalEntry, journalEntryLocationEvent, JOURNAL_LOCATION);
            application->monHpTransfer[HP_TRANSFER_STATE] = HP_TRANSFER_STATE_CONFIRM_DONE;
            application->stateAfterMessage = PARTY_MENU_STATE_HP_TRANSFER_FIELD_MOVE_DP;
            return PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
        }
        break;
    case HP_TRANSFER_STATE_CONFIRM_DONE:
        if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            Window_EraseMessageBox(&application->windows[34], 1);
            Sprite_SetExplicitPalette2(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], 0);
            PartyMenu_ResetCursor(application);
            return PARTY_MENU_STATE_DEFAULT_DP;
        }
        break;
    }

    return PARTY_MENU_STATE_HP_TRANSFER_FIELD_MOVE_DP;
}

u8 CheckCanUseHPTransferFieldMove(PartyMenuApplicationDP *application)
{
    if (application->partyMembers[application->currPartySlot].isEgg != FALSE) {
        return HP_TRANSFER_EGG_TARGET;
    }

    if (application->currPartySlot == application->selectTargetSlot
        || application->partyMembers[application->currPartySlot].curHP == 0
        || application->partyMembers[application->currPartySlot].curHP == application->partyMembers[application->currPartySlot].maxHP) {
        Sprite_SetExplicitPalette2(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], 1);
        PartyMenu_PrintLongMessage(application, PartyMenu_Text_ThisCantBeUsedOnThatPokemon, TRUE);

        application->monHpTransfer[HP_TRANSFER_STATE] = HP_TRANSFER_STATE_SELECT_TARGET;
        application->stateAfterMessage = PARTY_MENU_STATE_HP_TRANSFER_FIELD_MOVE_DP;

        return HP_TRANSFER_INVALID_TARGET;
    }

    return HP_TRANSFER_VALID_TARGET;
}

BOOL PartyMenu_HPTransferUpdateHP(PartyMenuApplicationDP *application, u8 slot, s8 hpAmount)
{
    application->partyMembers[slot].curHP += hpAmount;
    application->monHpTransfer[HP_TRANSFER_COUNTER]++;

    PartyMenu_ClearMemberHP(application, slot);
    Window_FillTilemap(&application->windows[3 + slot * 5], 0);
    PartyMenu_PrintMemberCurrentHP(application, slot);
    PartyMenu_DrawMemberHealthbar(application, slot);

    if (application->monHpTransfer[HP_TRANSFER_HP_BUFFER] == application->monHpTransfer[HP_TRANSFER_COUNTER]
        || application->partyMembers[slot].curHP == application->partyMembers[slot].maxHP) {

        Pokemon *mon = Party_GetPokemonBySlotIndex(application->partyMenu->party, slot);
        u32 currentHP = application->partyMembers[slot].curHP;
        Pokemon_SetValue(mon, MON_DATA_HP, &currentHP);
        return TRUE;
    }

    return FALSE;
}

u8 HandleSpecialInput(PartyMenuApplicationDP *application)
{
    if (JOY_NEW(PAD_BUTTON_A)) {
        if (application->currPartySlot == PARTY_MENU_SLOT_CANCEL) {
            if (!application->hideCancel) {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                return PARTY_MENU_INPUT_CANCEL;
            }
        } else if (!application->partyMembers[application->currPartySlot].isEgg) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            return PARTY_MENU_INPUT_CONFIRM;
        } else {
            Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
        }

        return PARTY_MENU_INPUT_NONE;
    }

    if (JOY_NEW(PAD_BUTTON_B)) {
        if (!application->hideCancel) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            application->currPartySlot = PARTY_MENU_SLOT_CANCEL;
            return PARTY_MENU_INPUT_CANCEL;
        }

        return PARTY_MENU_INPUT_NONE;
    }

    u8 menuInput = PartyMenu_HandleNavigationAndTouchScreen(application);

    if (menuInput == PARTY_MENU_INPUT_TOUCH_SCREEN) {
        if (application->partyMembers[application->currPartySlot].isEgg) {
            Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
            return PARTY_MENU_INPUT_NONE;
        }
    }

    return menuInput;
}

int HandleTeachMove(PartyMenuApplicationDP *application);
