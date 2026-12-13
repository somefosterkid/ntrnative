#include "battle_sub_menus/battle_party_text.h"

#include "constants/graphics.h"

#include "applications/pokemon_summary_screen/main.h"
#include "battle/battle_system.h"
#include "battle_sub_menus/battle_party.h"

#include "bg_window.h"
#include "font.h"
#include "font_special_chars.h"
#include "heap.h"
#include "item.h"
#include "message.h"
#include "move_table.h"
#include "party.h"
#include "pokemon.h"
#include "render_text.h"
#include "render_window.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"
#include "unk_0208C098.h"
#include "unk_02094EDC.h"

#include "res/text/bank/battle_party.h"

#define BATTLE_POKEMON_PARTY_SCREEN_WINDOW_NUM                    6
#define BATTLE_SELECT_POKEMON_SCREEN_WINDOW_NUM                   4
#define BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_NUM                  35
#define BATTLE_POKEMON_MOVES_SCREEN_WINDOW_NUM                    11
#define BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_NUM                     17
#define BATTLE_RESTORE_MOVE_PP_SCREEN_WINDOW_NUM                  5
#define BATTLE_LEARN_MOVE_SCREEN_WINDOW_NUM                       6
#define BATTLE_CONFIRM_LEARN_MOVE_SCREEN_WINDOW_NUM               12
#define BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_NUM 7

#define POKEMON_LEVEL_DIGITS              3
#define POKEMON_XP_TO_NEXT_LEVEL_DIGITS   6
#define POKEMON_HP_STAT_DIGITS            3
#define POKEMON_ATTACK_STAT_DIGITS        3
#define POKEMON_DEFENSE_STAT_DIGITS       3
#define POKEMON_SP_ATK_STAT_DIGITS        3
#define POKEMON_SP_DEF_STAT_DIGITS        3
#define POKEMON_SPEED_STAT_DIGITS         3
#define MOVE_ACCURACY_STAT_DIGITS         3
#define MOVE_POWER_STAT_DIGITS            3
#define MOVE_PP_STAT_DIGIT                2
#define SUMMARY_SCREEN_MOVE_PP_STAT_DIGIT 3

enum BattlePartyMessageBox {
    BATTLE_PARTY_MESSAGE_BOX_SELECT_OPTION = 0,
    BATTLE_PARTY_MESSAGE_BOX_ERROR,
};

enum BattlePartyPokemonMoveCategory {
    BATTLE_PARTY_POKEMON_MOVE_CATEGORY_PHYSICAL = 0,
    BATTLE_PARTY_POKEMON_MOVE_CATEGORY_SPECIAL,
    BATTLE_PARTY_POKEMON_MOVE_CATEGORY_STATUS,
};

enum HealedStatusEffectFlag {
    HEALED_STATUS_EFFECT_FLAG_SLEEP = 1,
    HEALED_STATUS_EFFECT_FLAG_POISON = 2,
    HEALED_STATUS_EFFECT_FLAG_BURN = 4,
    HEALED_STATUS_EFFECT_FLAG_FREEZE = 8,
    HEALED_STATUS_EFFECT_FLAG_PARALYSIS = 16,
    HEALED_STATUS_EFFECT_FLAG_CONFUSION = 32,
    HEALED_STATUS_EFFECT_FLAG_INFATUATION = 64,
};

void RenderPartyPokemonScreen(BattleParty *battleParty);
void RenderSelectPokemonScreen(BattleParty *battleParty);
void RenderPokemonSummaryScreen(BattleParty *battleParty);
void RenderPokemonMovesScreen(BattleParty *battleParty);
void RenderMoveSummaryScreen(BattleParty *battleParty);
void RenderRestoreMovePPScreen(BattleParty *battleParty);
void RenderLearnMoveScreen(BattleParty *battleParty);
void RenderConfirmLearnMoveScreen(BattleParty *battleParty);
void RenderConfirmLearnMoveContestStatsScreen(BattleParty *battleParty);
void PrintSelectedPokemonName(BattleParty *battleParty, u32 partyIndex);

extern const WindowTemplate sMessageBoxWindowTemplates[];

extern const WindowTemplate sPartyPokemonScreenWindowTemplates[];

extern const WindowTemplate sSelectPokemonScreenWindowTemplates[];

extern const WindowTemplate sPokemonSummaryScreenWindowTemplates[];

extern const WindowTemplate sPokemonMovesScreenWindowTemplates[];

extern const WindowTemplate sMoveSummaryScreenWindowTemplates[];

extern const WindowTemplate sRestoreMovePPScreenWindowTemplates[];

extern const WindowTemplate sLearnMoveScreenWindowTemplates[];

extern const WindowTemplate sConfirmLearnMoveScreenWindowTemplates[];

extern const WindowTemplate sConfirmLearnMoveContestStatsWindowTemplates[];

extern const u32 sPartyPokemonNameTextIDs[6];

extern const u32 sMoveNameTextIDs[5];

void BattlePartyText_InitializeWindows(BattleParty *battleParty);

void BattlePartyText_InitializeScreenWindows(BattleParty *battleParty, enum BattlePartyScreen screen);

void BattlePartyText_ClearScreenWindows(BattleParty *battleParty);

void BattlePartyText_ClearWindows(BattleParty *battleParty);

void BattlePartyText_ChangeScreen(BattleParty *battleParty, enum BattlePartyScreen screen);

void PrintPokemonNameHeader(BattleParty *battleParty, u32 windowIndex, enum Font font, u16 partyIndex, u8 xOffset, u8 yOffset);

void PrintPokemonLevel(BattleParty *battleParty, u32 windowIndex, u16 partyIndex, u8 x, u8 y);

void PrintPartyPokemonStats(BattleParty *battleParty, u32 windowIndex, u16 partyIndex, u8 x, u8 y);

void DrawPokemonHealthBar(BattleParty *battleParty, u32 windowIndex, u16 partyIndex, u8 x, u8 y);

void PrintPokemonAbilityName(BattleParty *battleParty, u32 windowIndex, u32 partyIndex);

void PrintPokemonHeldItem(BattleParty *battleParty, u32 windowIndex, u32 partyIndex);

void PrintMoveName(BattleParty *battleParty, enum Move move, u32 windowIndex, u32 textID, u16 font, u16 yOffset, TextColor color);

void PrintPPLabel(BattleParty *battleParty, u16 windowIndex, u8 xOffset, u8 yOffset);

void PrintSelectOptionText(BattleParty *battleParty, u32 textID);

void PrintButtonText(BattleParty *battleParty, u32 windowIndex, u32 textID);

void PrintSelectedPokemonLevel(BattleParty *battleParty, u32 partyIndex);

void PrintPokemonAttackStat(BattleParty *battleParty, u32 partyIndex);

void PrintPokemonDefenseStat(BattleParty *battleParty, u32 partyIndex);

void PrintPokemonSpeedStat(BattleParty *battleParty, u32 partyIndex);

void PrintPokemonSpAtkStat(BattleParty *battleParty, u32 partyIndex);

void PrintPokemonSpDefStat(BattleParty *battleParty, u32 partyIndex);

void PrintPokemonHPStat(BattleParty *battleParty, u32 partyIndex);

void PrintPokemonAbilityDescription(BattleParty *battleParty, u32 partyIndex);

void PrintMoveAccuracyLabel(BattleParty *battleParty, u32 windowIndex);

void PrintMoveAccuracyValue(BattleParty *battleParty, u32 windowIndex, u32 moveAccuracyStat);

void PrintMovePowerLabel(BattleParty *battleParty, u32 windowIndex);

void PrintMovePowerValue(BattleParty *battleParty, u32 windowIndex, u32 movePowerStat);

void PrintMoveDescription(BattleParty *battleParty, u32 windowIndex, u32 textID);

void PrintMoveContestEffect(BattleParty *battleParty, u32 windowIndex, enum Move move);

void PrintMoveCategoryLabel(BattleParty *battleParty, u32 windowIndex)
{
    Window *window = &battleParty->windows[windowIndex];
    String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_MoveCategoryLabel);
    u16 stringWidth = Font_CalcStringWidth(FONT_SYSTEM, string, 0);
    u16 xOffset = (Window_GetWidth(window) * TILE_WIDTH_PIXELS - stringWidth) / 2;

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, xOffset, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);
    Window_ScheduleCopyToVRAM(window);
}

void PrintMoveCategory(BattleParty *battleParty, u32 windowIndex, u32 moveCategory)
{
    Window *window = &battleParty->windows[windowIndex];
    String *string;
    u32 xOffset;

    switch (moveCategory) {
    case BATTLE_PARTY_POKEMON_MOVE_CATEGORY_PHYSICAL:
        string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_MoveCategoryPhysical);
        break;
    case BATTLE_PARTY_POKEMON_MOVE_CATEGORY_SPECIAL:
        string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_MoveCategorySpecial);
        break;
    case BATTLE_PARTY_POKEMON_MOVE_CATEGORY_STATUS:
        string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_MoveCategoryStatus);
    }

    xOffset = Font_CalcCenterAlignment(FONT_SYSTEM, string, 0, 56);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, xOffset, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);

    String_Free(string);
    Window_ScheduleCopyToVRAM(window);
}

void PrintSummaryScreenMovePPStats(BattleParty *battleParty, u32 windowIndex, u32 currentPP, u32 maxPP)
{
    Window *window = &battleParty->windows[windowIndex];
    String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_MovePPDivider);
    u32 stringWidth = Font_CalcStringWidth(FONT_SYSTEM, string, 0);
    u32 xOffset = (Window_GetWidth(window) * TILE_WIDTH_PIXELS - stringWidth) / 2;
    String *formattedString;
    u32 formattedStringWidth;

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, xOffset, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_MoveCurrentPP);
    formattedString = String_Init(6, battleParty->context->heapID);

    StringTemplate_SetNumber(battleParty->stringTemplate, 0, currentPP, SUMMARY_SCREEN_MOVE_PP_STAT_DIGIT, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);

    formattedStringWidth = Font_CalcStringWidth(FONT_SYSTEM, formattedString, 0);

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, formattedString, xOffset - formattedStringWidth, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);
    String_Free(formattedString);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_MoveMaxPP);
    formattedString = String_Init(6, battleParty->context->heapID);

    StringTemplate_SetNumber(battleParty->stringTemplate, 0, maxPP, SUMMARY_SCREEN_MOVE_PP_STAT_DIGIT, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, formattedString, xOffset + stringWidth, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);
    String_Free(formattedString);
    Window_ScheduleCopyToVRAM(window);
}

void PrintConfirmMoveButton(BattleParty *battleParty, u32 windowIndex)
{
    Window *window = &battleParty->windows[windowIndex];
    String *string;
    u32 stringWidth;

    if (battleParty->context->selectedMoveSlot == MOVE_TO_LEARN_SLOT) {
        string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_CancelMoveButton);
    } else {
        string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_ForgetMoveButton);
    }

    stringWidth = Font_CalcStringWidth(FONT_SUBSCREEN, string, 0);

    Text_AddPrinterWithParamsAndColor(window, FONT_SUBSCREEN, string, (96 - stringWidth) / 2, 6, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(7, 8, 9), NULL);
    String_Free(string);
    Window_ScheduleCopyToVRAM(window);
}

void BattlePartyText_PrintHMMovesCantBeForgottenText(BattleParty *battleParty)
{
    Window *window;
    String *string;

    if (battleParty->currentScreen == BATTLE_PARTY_SCREEN_CONFIRM_LEARN_MOVE) {
        window = &battleParty->windows[BATTLE_PARTY_SCREEN_LEARN_MOVE_CONTEST_STATS];
    } else {
        window = &battleParty->windows[BATTLE_PARTY_SCREEN_RESTORE_MOVE_PP];
    }

    Window_FillTilemap(window, 0);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_HMMovesCantBeForgotten);

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);
    Window_ScheduleCopyToVRAM(window);
}

void PrintMovesScreenMovePPStats(BattleParty *battleParty, BattlePartyPokemonMove *move, u32 windowIndex)
{
    Window *window = &battleParty->windows[windowIndex];
    String *formattedString = String_Init(6, battleParty->context->heapID);
    String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_MovePPLabel);
    u32 stringWidth;

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, 40, 24, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_MovePPDivider);
    stringWidth = Font_CalcStringWidth(FONT_SYSTEM, string, 0);

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, 80, 24, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_MoveMaxPP);

    StringTemplate_SetNumber(battleParty->stringTemplate, 0, move->maxPP, MOVE_PP_STAT_DIGIT, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, formattedString, 80 + stringWidth, 24, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_MoveCurrentPP);

    StringTemplate_SetNumber(battleParty->stringTemplate, 0, move->currentPP, MOVE_PP_STAT_DIGIT, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);

    stringWidth = Font_CalcStringWidth(FONT_SYSTEM, formattedString, 0);

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, formattedString, 80 - stringWidth, 24, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);
    String_Free(formattedString);
    Window_ScheduleCopyToVRAM(window);
}

void PrintMoveCurrentPP(BattleParty *battleParty, BattlePartyPokemonMove *move, u32 windowIndex)
{
    Window *window = &battleParty->windows[windowIndex];
    String *formattedString = String_Init(6, battleParty->context->heapID);
    String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_MovePPLabel);
    u32 stringWidth = Font_CalcStringWidth(FONT_SYSTEM, string, 0);

    String_Free(string);
    Window_FillRectWithColor(window, 0, 40 + stringWidth, 24, 80 - (40 + stringWidth), 16);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_MoveCurrentPP);

    StringTemplate_SetNumber(battleParty->stringTemplate, 0, move->currentPP, MOVE_PP_STAT_DIGIT, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);

    stringWidth = Font_CalcStringWidth(FONT_SYSTEM, formattedString, 0);

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, formattedString, 80 - stringWidth, 24, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);
    String_Free(formattedString);
    Window_ScheduleCopyToVRAM(window);
}

void RenderPartyPokemonScreen(BattleParty *battleParty)
{
    for (s32 i = 0; i < Party_GetCurrentCount(battleParty->context->party); i++) {
        Window_FillTilemap(&battleParty->windows[i], 0);

        if (battleParty->partyPokemon[i].species == SPECIES_NONE) {
            continue;
        }

        PrintPokemonNameHeader(battleParty, i, FONT_SUBSCREEN, i, 32, 8);

        if (battleParty->partyPokemon[i].isEgg == FALSE) {
            BattlePartyText_RenderPartyPokemonStats(battleParty, i);
        }

        if (PokemonSummaryScreen_StatusIconAnimIdx(battleParty->partyPokemon[i].mon) != SUMMARY_CONDITION_NONE) {
            continue;
        }

        BattlePartyText_PrintPartyPokemonLevel(battleParty, i);
    }

    if (battleParty->context->battlePartyMode == BATTLE_PARTY_MODE_USE_ITEM) {
        PrintSelectOptionText(battleParty, BattleParty_Text_UseOnWhichPokemon);
    } else {
        PrintSelectOptionText(battleParty, BattleParty_Text_ChooseAPokemon);
    }
}

void BattlePartyText_RenderPartyPokemonStats(BattleParty *battleParty, u8 windowIndex)
{
    Window_FillRectWithColor(&battleParty->windows[windowIndex], 0, 56, 32, 24, 8);
    Window_FillRectWithColor(&battleParty->windows[windowIndex], 0, 64, 24, 64, 8);

    PrintPartyPokemonStats(battleParty, windowIndex, windowIndex, 56, 32);
    DrawPokemonHealthBar(battleParty, windowIndex, windowIndex, 64, 24);
}

void BattlePartyText_PrintPartyPokemonLevel(BattleParty *battleParty, u8 partyIndex)
{
    if (battleParty->partyPokemon[partyIndex].isEgg == FALSE) {
        PrintPokemonLevel(battleParty, partyIndex, partyIndex, 0, 32);
    }
}

void RenderSelectPokemonScreen(BattleParty *battleParty)
{
    Window_FillTilemap(&battleParty->windows[BATTLE_SELECT_POKEMON_SCREEN_WINDOW_POKEMON_NAME], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_SELECT_POKEMON_SCREEN_WINDOW_SHIFT], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_SELECT_POKEMON_SCREEN_WINDOW_SUMMARY], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_SELECT_POKEMON_SCREEN_WINDOW_CHECK_MOVES], 0);

    PrintSelectedPokemonName(battleParty, battleParty->context->selectedPartyIndex);

    PrintButtonText(battleParty, BATTLE_SELECT_POKEMON_SCREEN_WINDOW_SHIFT, BattleParty_Text_ShiftButton);

    if (battleParty->partyPokemon[battleParty->context->selectedPartyIndex].isEgg == FALSE) {
        PrintButtonText(battleParty, BATTLE_SELECT_POKEMON_SCREEN_WINDOW_SUMMARY, BattleParty_Text_SummaryButton);
        PrintButtonText(battleParty, BATTLE_SELECT_POKEMON_SCREEN_WINDOW_CHECK_MOVES, BattleParty_Text_CheckMovesButton);
    } else {
        Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_SELECT_POKEMON_SCREEN_WINDOW_SUMMARY]);
        Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_SELECT_POKEMON_SCREEN_WINDOW_CHECK_MOVES]);
    }
}

void PrintSelectedPokemonName(BattleParty *battleParty, u32 partyIndex)
{
    Window *window = &battleParty->windows[BATTLE_SELECT_POKEMON_SCREEN_WINDOW_POKEMON_NAME];
    BattlePartyPokemon *pokemon = &battleParty->partyPokemon[partyIndex];
    String *string = String_Init(12, battleParty->context->heapID);
    String *formattedString = MessageLoader_GetNewString(battleParty->messageLoader, sPartyPokemonNameTextIDs[partyIndex]);
    u8 stringWidth;
    u8 formattedStringWidth;
    u8 genderIconOffset;
    u8 xOffset;

    StringTemplate_SetNickname(battleParty->stringTemplate, 0, Pokemon_GetBoxPokemon(pokemon->mon));
    StringTemplate_Format(battleParty->stringTemplate, string, formattedString);
    String_Free(formattedString);

    formattedString = NULL;

    if (pokemon->hideGenderMarker == FALSE && pokemon->isEgg == FALSE) {
        if (pokemon->gender == GENDER_MALE) {
            formattedString = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_MaleIcon);
        } else if (pokemon->gender == GENDER_FEMALE) {
            formattedString = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_FemaleIcon);
        }
    }

    stringWidth = Font_CalcStringWidth(FONT_SUBSCREEN, string, 0);

    if (formattedString == NULL) {
        formattedStringWidth = 0;
        genderIconOffset = 0;
    } else {
        formattedStringWidth = Font_CalcStringWidth(FONT_SYSTEM, formattedString, 0);
        genderIconOffset = TILE_WIDTH_PIXELS;
    }

    xOffset = (Window_GetWidth(window) * TILE_WIDTH_PIXELS - stringWidth - formattedStringWidth - genderIconOffset) / 2;

    Text_AddPrinterWithParamsAndColor(window, FONT_SUBSCREEN, string, xOffset, 8, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(7, 8, 9), NULL);
    String_Free(string);

    if (formattedString != NULL) {
        if (pokemon->gender == GENDER_MALE) {
            Text_AddPrinterWithParamsAndColor(
                window, FONT_SYSTEM, formattedString, xOffset + stringWidth + genderIconOffset, 8, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(10, 11, 0), NULL);
        } else {
            Text_AddPrinterWithParamsAndColor(
                window, FONT_SYSTEM, formattedString, xOffset + stringWidth + genderIconOffset, 8, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(12, 13, 0), NULL);
        }

        String_Free(formattedString);
    }

    Window_ScheduleCopyToVRAM(window);
}

void RenderPokemonMovesScreen(BattleParty *battleParty)
{
    u16 windowIndexOffset = BATTLE_POKEMON_MOVES_SCREEN_WINDOW_ALT_POKEMON_NAME * battleParty->useAltSummaryWindows;

    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_MOVES_SCREEN_WINDOW_POKEMON_NAME + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_MOVES_SCREEN_WINDOW_MOVE_1 + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_MOVES_SCREEN_WINDOW_MOVE_2 + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_MOVES_SCREEN_WINDOW_MOVE_3 + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_MOVES_SCREEN_WINDOW_MOVE_4 + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_MOVES_SCREEN_WINDOW_SUMMARY], 0);

    PrintPokemonNameHeader(battleParty, 0 + windowIndexOffset, FONT_SYSTEM, battleParty->context->selectedPartyIndex, 0, 0);

    for (u16 i = 0; i < LEARNED_MOVES_MAX; i++) {
        BattlePartyPokemonMove *move = &battleParty->partyPokemon[battleParty->context->selectedPartyIndex].moves[i];

        if (move->move == MOVE_NONE) {
            continue;
        }

        PrintMoveName(battleParty, move->move, BATTLE_POKEMON_MOVES_SCREEN_WINDOW_MOVE_1 + windowIndexOffset + i, sMoveNameTextIDs[i], FONT_SUBSCREEN, 8, TEXT_COLOR(7, 8, 9));
        PrintMovesScreenMovePPStats(battleParty, move, BATTLE_POKEMON_MOVES_SCREEN_WINDOW_MOVE_1 + windowIndexOffset + i);
    }

    PrintButtonText(battleParty, BATTLE_POKEMON_MOVES_SCREEN_WINDOW_SUMMARY, BattleParty_Text_SummaryButton);

    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_MOVES_SCREEN_WINDOW_MOVE_1 + windowIndexOffset]);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_MOVES_SCREEN_WINDOW_MOVE_2 + windowIndexOffset]);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_MOVES_SCREEN_WINDOW_MOVE_3 + windowIndexOffset]);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_MOVES_SCREEN_WINDOW_MOVE_4 + windowIndexOffset]);

    battleParty->useAltSummaryWindows ^= TRUE;
}

void RenderPokemonSummaryScreen(BattleParty *battleParty)
{
    u32 windowIndexOffset = BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ALT_POKEMON_NAME * battleParty->useAltSummaryWindows;

    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_LEVEL_LABEL], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_EXP_TO_NEXT_LVL_LABEL], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ATTACK_LABEL], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_DEFENSE_LABEL], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SPEED_LABEL], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SP_ATK_LABEL], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SP_DEF_LABEL], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_HP_LABEL], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_CHECK_MOVES], 0);

    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_POKEMON_NAME + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_HEALTH_BAR + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_LEVEL + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_EXP_TO_NEXT_LVL + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ATTACK + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_DEFENSE + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SPEED + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SP_ATK + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SP_DEF + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_HP + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ABILITY_NAME + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ABILITY_DESC + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_HELD_ITEM + windowIndexOffset], 0);

    PrintPokemonNameHeader(battleParty, BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_POKEMON_NAME + windowIndexOffset, FONT_SYSTEM, battleParty->context->selectedPartyIndex, 0, 0);
    PrintPokemonHPStat(battleParty, battleParty->context->selectedPartyIndex);
    DrawPokemonHealthBar(battleParty, BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_HEALTH_BAR + windowIndexOffset, battleParty->context->selectedPartyIndex, 0, 0);
    PrintSelectedPokemonLevel(battleParty, battleParty->context->selectedPartyIndex);
    PrintPokemonAttackStat(battleParty, battleParty->context->selectedPartyIndex);
    PrintPokemonDefenseStat(battleParty, battleParty->context->selectedPartyIndex);
    PrintPokemonSpeedStat(battleParty, battleParty->context->selectedPartyIndex);
    PrintPokemonSpAtkStat(battleParty, battleParty->context->selectedPartyIndex);
    PrintPokemonSpDefStat(battleParty, battleParty->context->selectedPartyIndex);
    PrintPokemonAbilityName(battleParty, BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ABILITY_NAME + windowIndexOffset, battleParty->context->selectedPartyIndex);
    PrintPokemonHeldItem(battleParty, BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_HELD_ITEM + windowIndexOffset, battleParty->context->selectedPartyIndex);
    PrintPokemonAbilityDescription(battleParty, battleParty->context->selectedPartyIndex);
    PrintButtonText(battleParty, BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_CHECK_MOVES, BattleParty_Text_CheckMovesButton);

    battleParty->useAltSummaryWindows ^= TRUE;
}

void RenderMoveSummaryScreen(BattleParty *battleParty)
{
    u32 windowIndexOffset = BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_ALT_MOVE_NAME * battleParty->useAltSummaryWindows;
    BattlePartyPokemonMove *move;

    Window_FillTilemap(&battleParty->windows[BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_POKEMON_NAME], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_PP_LABEL], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_ACCURACY_LABEL], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_POWER_LABEL], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_CATEGORY_LABEL], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_PP + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_MOVE_NAME + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_ACCURACY + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_POWER + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_CATEGORY + windowIndexOffset], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_DESCRIPTION + windowIndexOffset], 0);

    move = &battleParty->partyPokemon[battleParty->context->selectedPartyIndex].moves[battleParty->context->selectedMoveSlot];

    PrintPokemonNameHeader(battleParty, BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_POKEMON_NAME, FONT_SYSTEM, battleParty->context->selectedPartyIndex, 0, 0);
    PrintPPLabel(battleParty, BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_PP_LABEL, 0, 0);
    PrintMoveName(battleParty, move->move, BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_MOVE_NAME + windowIndexOffset, sMoveNameTextIDs[battleParty->context->selectedMoveSlot], FONT_SYSTEM, 0, TEXT_COLOR(15, 14, 0));
    PrintMoveAccuracyLabel(battleParty, BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_ACCURACY_LABEL);
    PrintMoveAccuracyValue(battleParty, BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_ACCURACY + windowIndexOffset, move->accuracy);
    PrintMovePowerLabel(battleParty, BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_POWER_LABEL);
    PrintMovePowerValue(battleParty, BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_POWER + windowIndexOffset, move->power);
    PrintMoveDescription(battleParty, BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_DESCRIPTION + windowIndexOffset, move->move);
    PrintMoveCategoryLabel(battleParty, BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_CATEGORY_LABEL);
    PrintMoveCategory(battleParty, BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_CATEGORY + windowIndexOffset, move->class);
    PrintSummaryScreenMovePPStats(battleParty, BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_PP + windowIndexOffset, move->currentPP, move->maxPP);

    battleParty->useAltSummaryWindows ^= TRUE;
}

void RenderLearnMoveScreen(BattleParty *battleParty);

void RenderConfirmLearnMoveScreen(BattleParty *battleParty);

void RenderRestoreMovePPScreen(BattleParty *battleParty);

void BattlePartyText_PrintSelectedMoveCurrentPP(BattleParty *battleParty, u16 windowIndex, u16 moveIndex);

void RenderConfirmLearnMoveContestStatsScreen(BattleParty *battleParty);

void BattlePartyText_DisplayErrorMessage(BattleParty *battleParty);

void BattlePartyText_PrintToErrorMessageBox(BattleParty *battleParty);

void BattlePartyText_PrintUseItemEffect(BattleParty *battleParty);

void BattlePartyText_PrintEmbargoPreventingItemUse(BattleParty *battleParty);
