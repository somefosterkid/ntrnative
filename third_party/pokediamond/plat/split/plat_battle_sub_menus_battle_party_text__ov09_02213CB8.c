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

void BattlePartyText_InitializeWindows(BattleParty *battleParty)
{
    for (u32 i = 0; i < NUM_BATTLE_PARTY_MESSAGE_BOX_WINDOWS; i++) {
        Window_AddFromTemplate(battleParty->background, &battleParty->messageBoxWindows[i], &sMessageBoxWindowTemplates[i]);
    }

    BattlePartyText_InitializeScreenWindows(battleParty, battleParty->currentScreen);
}

void BattlePartyText_InitializeScreenWindows(BattleParty *battleParty, enum BattlePartyScreen screen)
{
    const WindowTemplate *windowTemplates;

    switch (screen) {
    case BATTLE_PARTY_SCREEN_POKEMON_PARTY:
        windowTemplates = sPartyPokemonScreenWindowTemplates;
        battleParty->numWindows = BATTLE_POKEMON_PARTY_SCREEN_WINDOW_NUM;
        break;
    case BATTLE_PARTY_SCREEN_SELECT_POKEMON:
        windowTemplates = sSelectPokemonScreenWindowTemplates;
        battleParty->numWindows = BATTLE_SELECT_POKEMON_SCREEN_WINDOW_NUM;
        break;
    case BATTLE_PARTY_SCREEN_POKEMON_SUMMARY:
        windowTemplates = sPokemonSummaryScreenWindowTemplates;
        battleParty->numWindows = BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_NUM;
        break;
    case BATTLE_PARTY_SCREEN_POKEMON_MOVES:
        windowTemplates = sPokemonMovesScreenWindowTemplates;
        battleParty->numWindows = BATTLE_POKEMON_MOVES_SCREEN_WINDOW_NUM;
        break;
    case BATTLE_PARTY_SCREEN_MOVE_SUMMARY:
        windowTemplates = sMoveSummaryScreenWindowTemplates;
        battleParty->numWindows = BATTLE_MOVE_SUMMARY_SCREEN_WINDOW_NUM;
        break;
    case BATTLE_PARTY_SCREEN_RESTORE_MOVE_PP:
        windowTemplates = sRestoreMovePPScreenWindowTemplates;
        battleParty->numWindows = BATTLE_RESTORE_MOVE_PP_SCREEN_WINDOW_NUM;
        break;
    case BATTLE_PARTY_SCREEN_LEARN_MOVE:
    case BATTLE_PARTY_SCREEN_LEARN_MOVE_CONTEST_STATS:
        windowTemplates = sLearnMoveScreenWindowTemplates;
        battleParty->numWindows = BATTLE_LEARN_MOVE_SCREEN_WINDOW_NUM;
        break;
    case BATTLE_PARTY_SCREEN_CONFIRM_LEARN_MOVE:
        windowTemplates = sConfirmLearnMoveScreenWindowTemplates;
        battleParty->numWindows = BATTLE_CONFIRM_LEARN_MOVE_SCREEN_WINDOW_NUM;
        break;
    case BATTLE_PARTY_SCREEN_CONFIRM_LEARN_MOVE_CONTEST_STATS:
        windowTemplates = sConfirmLearnMoveContestStatsWindowTemplates;
        battleParty->numWindows = BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_NUM;
        break;
    }

    battleParty->windows = Window_New(battleParty->context->heapID, battleParty->numWindows);

    for (u8 i = 0; i < battleParty->numWindows; i++) {
        Window_AddFromTemplate(battleParty->background, &battleParty->windows[i], &windowTemplates[i]);
    }
}

void BattlePartyText_ClearScreenWindows(BattleParty *battleParty)
{
    Windows_Delete(battleParty->windows, battleParty->numWindows);
}

void BattlePartyText_ClearWindows(BattleParty *battleParty)
{
    Windows_Delete(battleParty->windows, battleParty->numWindows);

    for (u32 i = 0; i < NUM_BATTLE_PARTY_MESSAGE_BOX_WINDOWS; i++) {
        Window_Remove(&battleParty->messageBoxWindows[i]);
    }
}

void BattlePartyText_ChangeScreen(BattleParty *battleParty, enum BattlePartyScreen screen)
{
    switch (screen) {
    case BATTLE_PARTY_SCREEN_POKEMON_PARTY:
        RenderPartyPokemonScreen(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_SELECT_POKEMON:
        RenderSelectPokemonScreen(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_POKEMON_SUMMARY:
        RenderPokemonSummaryScreen(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_POKEMON_MOVES:
        RenderPokemonMovesScreen(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_MOVE_SUMMARY:
        RenderMoveSummaryScreen(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_RESTORE_MOVE_PP:
        RenderRestoreMovePPScreen(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_LEARN_MOVE:
    case BATTLE_PARTY_SCREEN_LEARN_MOVE_CONTEST_STATS:
        RenderLearnMoveScreen(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_CONFIRM_LEARN_MOVE:
        RenderConfirmLearnMoveScreen(battleParty);
        break;
    case BATTLE_PARTY_SCREEN_CONFIRM_LEARN_MOVE_CONTEST_STATS:
        RenderConfirmLearnMoveContestStatsScreen(battleParty);
        break;
    }
}

void PrintPokemonNameHeader(BattleParty *battleParty, u32 windowIndex, enum Font font, u16 partyIndex, u8 xOffset, u8 yOffset)
{
    Window *window = &battleParty->windows[windowIndex];
    BattlePartyPokemon *pokemon = &battleParty->partyPokemon[partyIndex];
    String *formattedString = String_Init(12, battleParty->context->heapID);
    String *string = MessageLoader_GetNewString(battleParty->messageLoader, sPartyPokemonNameTextIDs[partyIndex]);

    StringTemplate_SetNickname(battleParty->stringTemplate, 0, Pokemon_GetBoxPokemon(pokemon->mon));
    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);

    if (font == FONT_SYSTEM) {
        Text_AddPrinterWithParamsAndColor(window, font, formattedString, xOffset, yOffset, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    } else {
        Text_AddPrinterWithParamsAndColor(window, font, formattedString, xOffset, yOffset, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(7, 8, 9), NULL);
    }

    String_Free(string);
    String_Free(formattedString);

    if (pokemon->hideGenderMarker == FALSE && pokemon->isEgg == FALSE) {
        u32 genderIconXOffset;
        if (pokemon->gender == GENDER_MALE) {
            string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_MaleIcon);
            genderIconXOffset = Window_GetWidth(window) * 8 - Font_CalcStringWidth(FONT_SYSTEM, string, 0);

            if (font == FONT_SYSTEM) {
                Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, genderIconXOffset, yOffset, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(7, 8, 0), NULL);
            } else {
                Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, genderIconXOffset, yOffset, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(10, 11, 0), NULL);
            }

            String_Free(string);
        } else if (pokemon->gender == GENDER_FEMALE) {
            string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_FemaleIcon);
            genderIconXOffset = Window_GetWidth(window) * 8 - Font_CalcStringWidth(FONT_SYSTEM, string, 0);

            if (font == FONT_SYSTEM) {
                Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, genderIconXOffset, yOffset, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(3, 4, 0), NULL);
            } else {
                Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, genderIconXOffset, yOffset, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(12, 13, 0), NULL);
            }

            String_Free(string);
        }
    }

    Window_ScheduleCopyToVRAM(window);
}

void PrintPokemonLevel(BattleParty *battleParty, u32 windowIndex, u16 partyIndex, u8 x, u8 y)
{
    BattlePartyPokemon *pokemon = &battleParty->partyPokemon[partyIndex];

    FontSpecialChars_DrawPartyScreenText(battleParty->unused3, SPECIAL_CHAR_LEVEL, pokemon->level, POKEMON_LEVEL_DIGITS, PADDING_MODE_NONE, &battleParty->windows[windowIndex], x + 8, y);
    Window_ScheduleCopyToVRAM(&battleParty->windows[windowIndex]);
}

void PrintPartyPokemonStats(BattleParty *battleParty, u32 windowIndex, u16 partyIndex, u8 x, u8 y)
{
    BattlePartyPokemon *pokemon = &battleParty->partyPokemon[partyIndex];

    FontSpecialChars_DrawPartyScreenHPText(battleParty->unused3, pokemon->curHP, POKEMON_HP_STAT_DIGITS, PADDING_MODE_SPACES, &battleParty->windows[windowIndex], x, y);
    FontSpecialChars_DrawPartyScreenLevelText(battleParty->unused3, SPECIAL_CHAR_SLASH, &battleParty->windows[windowIndex], x + TILE_WIDTH_PIXELS * POKEMON_HP_STAT_DIGITS, y);
    FontSpecialChars_DrawPartyScreenHPText(battleParty->unused3, pokemon->maxHP, POKEMON_HP_STAT_DIGITS, PADDING_MODE_NONE, &battleParty->windows[windowIndex], x + TILE_WIDTH_PIXELS * POKEMON_HP_STAT_DIGITS + TILE_WIDTH_PIXELS, y);
    Window_ScheduleCopyToVRAM(&battleParty->windows[windowIndex]);
}

void DrawPokemonHealthBar(BattleParty *battleParty, u32 windowIndex, u16 partyIndex, u8 x, u8 y)
{
    BattlePartyPokemon *pokemon = &battleParty->partyPokemon[partyIndex];
    u8 color = 1;
    u8 filledPixels = App_PixelCount(pokemon->curHP, pokemon->maxHP, HEALTH_BAR_MAX_PIXELS);

    switch (HealthBar_Color(pokemon->curHP, pokemon->maxHP, HEALTH_BAR_MAX_PIXELS)) {
    case BARCOLOR_EMPTY:
        Window_ScheduleCopyToVRAM(&battleParty->windows[windowIndex]);
        return;
    case BARCOLOR_MAX:
    case BARCOLOR_GREEN:
        color = 1;
        break;
    case BARCOLOR_YELLOW:
        color = 3;
        break;
    case BARCOLOR_RED:
        color = 5;
        break;
    }

    Window_FillRectWithColor(&battleParty->windows[windowIndex], color + 1, x, y + 1, filledPixels, 1);
    Window_FillRectWithColor(&battleParty->windows[windowIndex], color, x, y + 2, filledPixels, 2);
    Window_FillRectWithColor(&battleParty->windows[windowIndex], color + 1, x, y + 4, filledPixels, 1);
    Window_ScheduleCopyToVRAM(&battleParty->windows[windowIndex]);
}

void PrintPokemonAbilityName(BattleParty *battleParty, u32 windowIndex, u32 partyIndex)
{
    BattlePartyPokemon *pokemon = &battleParty->partyPokemon[partyIndex];
    String *formattedString = String_Init(16, battleParty->context->heapID);
    String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonAbilityName);

    StringTemplate_SetAbilityName(battleParty->stringTemplate, 0, pokemon->ability);
    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);
    Text_AddPrinterWithParamsAndColor(&battleParty->windows[windowIndex], FONT_SYSTEM, formattedString, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);
    String_Free(formattedString);
    Window_ScheduleCopyToVRAM(&battleParty->windows[windowIndex]);
}

void PrintPokemonHeldItem(BattleParty *battleParty, u32 windowIndex, u32 partyIndex)
{
    BattlePartyPokemon *pokemon = &battleParty->partyPokemon[partyIndex];
    String *formattedString;

    if (pokemon->heldItem == ITEM_NONE) {
        formattedString = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonNoItemHeld);
    } else {
        formattedString = String_Init(18, battleParty->context->heapID);
        String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonHeldItemName);

        StringTemplate_SetItemName(battleParty->stringTemplate, 0, pokemon->heldItem);
        StringTemplate_Format(battleParty->stringTemplate, formattedString, string);
        String_Free(string);
    }

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[windowIndex], FONT_SYSTEM, formattedString, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(formattedString);
    Window_ScheduleCopyToVRAM(&battleParty->windows[windowIndex]);
}

void PrintMoveName(BattleParty *battleParty, enum Move move, u32 windowIndex, u32 textID, u16 font, u16 yOffset, TextColor color)
{
    Window *window = &battleParty->windows[windowIndex];
    String *formattedString = String_Init(16, battleParty->context->heapID);
    String *string = MessageLoader_GetNewString(battleParty->messageLoader, textID);
    u32 xOffset;

    StringTemplate_SetMoveName(battleParty->stringTemplate, 0, move);
    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);

    if (font == FONT_SUBSCREEN) {
        xOffset = (Window_GetWidth(window) * TILE_WIDTH_PIXELS - Font_CalcStringWidth(font, formattedString, 0)) / 2;
    } else {
        xOffset = 0;
    }

    Text_AddPrinterWithParamsAndColor(window, font, formattedString, xOffset, yOffset, TEXT_SPEED_NO_TRANSFER, color, NULL);
    String_Free(string);
    String_Free(formattedString);
    Window_ScheduleCopyToVRAM(window);
}

void PrintPPLabel(BattleParty *battleParty, u16 windowIndex, u8 xOffset, u8 yOffset)
{
    String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonPPLabel);

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[windowIndex], FONT_SYSTEM, string, xOffset, yOffset, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);
    Window_ScheduleCopyToVRAM(&battleParty->windows[windowIndex]);
}

void PrintSelectOptionText(BattleParty *battleParty, u32 textID)
{
    String *string;

    Window_DrawMessageBoxWithScrollCursor(&battleParty->messageBoxWindows[BATTLE_PARTY_MESSAGE_BOX_SELECT_OPTION], TRUE, 1, 14);
    Window_FillTilemap(&battleParty->messageBoxWindows[BATTLE_PARTY_MESSAGE_BOX_SELECT_OPTION], 15);

    string = MessageLoader_GetNewString(battleParty->messageLoader, textID);

    Text_AddPrinterWithParamsAndColor(&battleParty->messageBoxWindows[BATTLE_PARTY_MESSAGE_BOX_SELECT_OPTION], FONT_MESSAGE, string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);
    Window_ScheduleCopyToVRAM(&battleParty->messageBoxWindows[BATTLE_PARTY_MESSAGE_BOX_SELECT_OPTION]);
}

void PrintButtonText(BattleParty *battleParty, u32 windowIndex, u32 textID)
{
    Window *window = &battleParty->windows[windowIndex];
    String *string = MessageLoader_GetNewString(battleParty->messageLoader, textID);
    u32 stringWidth = Font_CalcStringWidth(FONT_SUBSCREEN, string, 0);

    Text_AddPrinterWithParamsAndColor(window, FONT_SUBSCREEN, string, (Window_GetWidth(window) * TILE_WIDTH_PIXELS - stringWidth) / 2, 6, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(7, 8, 9), NULL);
    String_Free(string);
    Window_ScheduleCopyToVRAM(window);
}

void PrintSelectedPokemonLevel(BattleParty *battleParty, u32 partyIndex)
{
    BattlePartyPokemon *pokemon = &battleParty->partyPokemon[partyIndex];
    u16 windowIndexOffset = BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ALT_POKEMON_NAME * battleParty->useAltSummaryWindows;
    String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonLevelLabel);
    String *formattedString;
    u16 xOffset;

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_LEVEL_LABEL], FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonLevelValue);
    formattedString = String_Init(8, battleParty->context->heapID);

    StringTemplate_SetNumber(battleParty->stringTemplate, 0, pokemon->level, POKEMON_LEVEL_DIGITS, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);
    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_LEVEL + windowIndexOffset], FONT_SYSTEM, formattedString, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);
    String_Free(formattedString);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonExpToNextLevelLabel);

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_EXP_TO_NEXT_LVL_LABEL], FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonExpToNextLevelValue);
    formattedString = String_Init(14, battleParty->context->heapID);

    if (pokemon->level < MAX_POKEMON_LEVEL) {
        StringTemplate_SetNumber(
            battleParty->stringTemplate, 0, pokemon->nextLevelExp - pokemon->exp, POKEMON_XP_TO_NEXT_LEVEL_DIGITS, PADDING_MODE_SPACES, CHARSET_MODE_EN);
    } else {
        StringTemplate_SetNumber(
            battleParty->stringTemplate, 0, 0, POKEMON_XP_TO_NEXT_LEVEL_DIGITS, PADDING_MODE_SPACES, CHARSET_MODE_EN);
    }

    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);

    xOffset = Window_GetWidth(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_EXP_TO_NEXT_LVL + windowIndexOffset]) * TILE_WIDTH_PIXELS - Font_CalcStringWidth(FONT_SYSTEM, formattedString, 0);

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_EXP_TO_NEXT_LVL + windowIndexOffset], FONT_SYSTEM, formattedString, xOffset, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);
    String_Free(formattedString);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_LEVEL_LABEL]);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_LEVEL + windowIndexOffset]);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_EXP_TO_NEXT_LVL_LABEL]);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_EXP_TO_NEXT_LVL + windowIndexOffset]);
}

void PrintPokemonAttackStat(BattleParty *battleParty, u32 partyIndex)
{
    BattlePartyPokemon *pokemon = &battleParty->partyPokemon[partyIndex];
    u16 windowIndexOffset = BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ALT_POKEMON_NAME * battleParty->useAltSummaryWindows;
    String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonAttackStatLabel);
    String *formattedString;
    u8 stringWidth;
    u8 xOffset;

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ATTACK_LABEL], FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonAttackStatValue);
    formattedString = String_Init(8, battleParty->context->heapID);

    StringTemplate_SetNumber(battleParty->stringTemplate, 0, pokemon->attack, POKEMON_ATTACK_STAT_DIGITS, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);

    stringWidth = Font_CalcStringWidth(FONT_SYSTEM, formattedString, 0);
    xOffset = Window_GetWidth(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ATTACK + windowIndexOffset]) * TILE_WIDTH_PIXELS - stringWidth;

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ATTACK + windowIndexOffset], FONT_SYSTEM, formattedString, xOffset, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);
    String_Free(formattedString);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ATTACK_LABEL]);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ATTACK + windowIndexOffset]);
}

void PrintPokemonDefenseStat(BattleParty *battleParty, u32 partyIndex)
{
    BattlePartyPokemon *pokemon = &battleParty->partyPokemon[partyIndex];
    u16 windowIndexOffset = BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ALT_POKEMON_NAME * battleParty->useAltSummaryWindows;
    String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonDefenseStatLabel);
    String *formattedString;
    u8 stringWidth;
    u8 xOffset;

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_DEFENSE_LABEL], FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonDefenseStatValue);
    formattedString = String_Init(8, battleParty->context->heapID);

    StringTemplate_SetNumber(battleParty->stringTemplate, 0, pokemon->defence, POKEMON_DEFENSE_STAT_DIGITS, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);

    stringWidth = Font_CalcStringWidth(FONT_SYSTEM, formattedString, 0);
    xOffset = Window_GetWidth(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_DEFENSE + windowIndexOffset]) * TILE_WIDTH_PIXELS - stringWidth;

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_DEFENSE + windowIndexOffset], FONT_SYSTEM, formattedString, xOffset, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);
    String_Free(formattedString);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_DEFENSE_LABEL]);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_DEFENSE + windowIndexOffset]);
}

void PrintPokemonSpeedStat(BattleParty *battleParty, u32 partyIndex)
{
    BattlePartyPokemon *pokemon = &battleParty->partyPokemon[partyIndex];
    u16 windowIndexOffset = BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ALT_POKEMON_NAME * battleParty->useAltSummaryWindows;
    String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonSpeedStatLabel);
    String *formattedString;
    u8 stringWidth;
    u8 xOffset;

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SPEED_LABEL], FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonSpeedStatValue);
    formattedString = String_Init(8, battleParty->context->heapID);

    StringTemplate_SetNumber(battleParty->stringTemplate, 0, pokemon->speed, POKEMON_SPEED_STAT_DIGITS, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);

    stringWidth = Font_CalcStringWidth(FONT_SYSTEM, formattedString, 0);
    xOffset = Window_GetWidth(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SPEED + windowIndexOffset]) * TILE_WIDTH_PIXELS - stringWidth;

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SPEED + windowIndexOffset], FONT_SYSTEM, formattedString, xOffset, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);
    String_Free(formattedString);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SPEED_LABEL]);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SPEED + windowIndexOffset]);
}

void PrintPokemonSpAtkStat(BattleParty *battleParty, u32 partyIndex)
{
    BattlePartyPokemon *pokemon = &battleParty->partyPokemon[partyIndex];
    u16 windowIndexOffset = BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ALT_POKEMON_NAME * battleParty->useAltSummaryWindows;
    String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonSpAtkStatLabel);
    String *formattedString;
    u8 stringWidth;
    u8 xOffset;

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SP_ATK_LABEL], FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonSpAtkStatValue);
    formattedString = String_Init(8, battleParty->context->heapID);

    StringTemplate_SetNumber(battleParty->stringTemplate, 0, pokemon->spAtk, POKEMON_SP_ATK_STAT_DIGITS, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);

    stringWidth = Font_CalcStringWidth(FONT_SYSTEM, formattedString, 0);
    xOffset = Window_GetWidth(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SP_ATK + windowIndexOffset]) * TILE_WIDTH_PIXELS - stringWidth;

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SP_ATK + windowIndexOffset], FONT_SYSTEM, formattedString, xOffset, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);
    String_Free(formattedString);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SP_ATK_LABEL]);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SP_ATK + windowIndexOffset]);
}

void PrintPokemonSpDefStat(BattleParty *battleParty, u32 partyIndex)
{
    BattlePartyPokemon *pokemon = &battleParty->partyPokemon[partyIndex];
    u16 windowIndexOffset = BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ALT_POKEMON_NAME * battleParty->useAltSummaryWindows;
    String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonSpDefStatLabel);
    String *formattedString;
    u8 stringWidth;
    u8 xOffset;

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SP_DEF_LABEL], FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonSpDefStatValue);
    formattedString = String_Init(8, battleParty->context->heapID);

    StringTemplate_SetNumber(battleParty->stringTemplate, 0, pokemon->spDef, POKEMON_SP_DEF_STAT_DIGITS, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);

    stringWidth = Font_CalcStringWidth(FONT_SYSTEM, formattedString, 0);
    xOffset = Window_GetWidth(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SP_DEF + windowIndexOffset]) * TILE_WIDTH_PIXELS - stringWidth;

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SP_DEF + windowIndexOffset], FONT_SYSTEM, formattedString, xOffset, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);
    String_Free(formattedString);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SP_DEF_LABEL]);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_SP_DEF + windowIndexOffset]);
}

void PrintPokemonHPStat(BattleParty *battleParty, u32 partyIndex)
{
    BattlePartyPokemon *pokemon = &battleParty->partyPokemon[partyIndex];
    u16 windowIndexOffset = BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_ALT_POKEMON_NAME * battleParty->useAltSummaryWindows;
    String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonHPStatLabel);
    String *formattedString;
    u32 stringWidth, formattedStringWidth;
    u16 xOffset;

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_HP_LABEL], FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    String_Free(string);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonHPStatDivider);
    stringWidth = Font_CalcStringWidth(FONT_SYSTEM, string, 0);
    xOffset = (Window_GetWidth(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_HP]) * TILE_WIDTH_PIXELS - stringWidth) / 2;

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_HP + windowIndexOffset], FONT_SYSTEM, string, xOffset, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonHPStatValue);
    formattedString = String_Init(8, battleParty->context->heapID);

    StringTemplate_SetNumber(battleParty->stringTemplate, 0, pokemon->curHP, POKEMON_HP_STAT_DIGITS, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);

    formattedStringWidth = Font_CalcStringWidth(FONT_SYSTEM, formattedString, 0);

    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_HP + windowIndexOffset], FONT_SYSTEM, formattedString, xOffset - formattedStringWidth, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);
    String_Free(formattedString);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_PokemonMaxHPStatValue);
    formattedString = String_Init(8, battleParty->context->heapID);

    StringTemplate_SetNumber(battleParty->stringTemplate, 0, pokemon->maxHP, POKEMON_HP_STAT_DIGITS, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_Format(battleParty->stringTemplate, formattedString, string);
    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_HP + windowIndexOffset], FONT_SYSTEM, formattedString, xOffset + stringWidth, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);
    String_Free(formattedString);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_HP_LABEL]);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_POKEMON_SUMMARY_SCREEN_WINDOW_HP + windowIndexOffset]);
}

void PrintPokemonAbilityDescription(BattleParty *battleParty, u32 partyIndex);

void PrintMoveAccuracyLabel(BattleParty *battleParty, u32 windowIndex);

void PrintMoveAccuracyValue(BattleParty *battleParty, u32 windowIndex, u32 moveAccuracyStat);

void PrintMovePowerLabel(BattleParty *battleParty, u32 windowIndex);

void PrintMovePowerValue(BattleParty *battleParty, u32 windowIndex, u32 movePowerStat);

void PrintMoveDescription(BattleParty *battleParty, u32 windowIndex, u32 textID);

void PrintMoveContestEffect(BattleParty *battleParty, u32 windowIndex, enum Move move);

void PrintMoveCategoryLabel(BattleParty *battleParty, u32 windowIndex);

void PrintMoveCategory(BattleParty *battleParty, u32 windowIndex, u32 moveCategory);

void PrintSummaryScreenMovePPStats(BattleParty *battleParty, u32 windowIndex, u32 currentPP, u32 maxPP);

void PrintConfirmMoveButton(BattleParty *battleParty, u32 windowIndex);

void BattlePartyText_PrintHMMovesCantBeForgottenText(BattleParty *battleParty);

void PrintMovesScreenMovePPStats(BattleParty *battleParty, BattlePartyPokemonMove *move, u32 windowIndex);

void PrintMoveCurrentPP(BattleParty *battleParty, BattlePartyPokemonMove *move, u32 windowIndex);

void RenderPartyPokemonScreen(BattleParty *battleParty);

void BattlePartyText_RenderPartyPokemonStats(BattleParty *battleParty, u8 windowIndex);

void BattlePartyText_PrintPartyPokemonLevel(BattleParty *battleParty, u8 partyIndex);

void RenderSelectPokemonScreen(BattleParty *battleParty);

void PrintSelectedPokemonName(BattleParty *battleParty, u32 partyIndex);

void RenderPokemonMovesScreen(BattleParty *battleParty);

void RenderPokemonSummaryScreen(BattleParty *battleParty);

void RenderMoveSummaryScreen(BattleParty *battleParty);

void RenderLearnMoveScreen(BattleParty *battleParty);

void RenderConfirmLearnMoveScreen(BattleParty *battleParty);

void RenderRestoreMovePPScreen(BattleParty *battleParty);

void BattlePartyText_PrintSelectedMoveCurrentPP(BattleParty *battleParty, u16 windowIndex, u16 moveIndex);

void RenderConfirmLearnMoveContestStatsScreen(BattleParty *battleParty);

void BattlePartyText_DisplayErrorMessage(BattleParty *battleParty);

void BattlePartyText_PrintToErrorMessageBox(BattleParty *battleParty);

void BattlePartyText_PrintUseItemEffect(BattleParty *battleParty);

void BattlePartyText_PrintEmbargoPreventingItemUse(BattleParty *battleParty);
