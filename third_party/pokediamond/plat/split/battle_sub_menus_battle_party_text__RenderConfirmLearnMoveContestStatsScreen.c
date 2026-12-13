#include "pch/global_pch.h"
#define MessageLoader_GetNewString NewString_ReadMsgData
#define MoveTable_LoadParam GetWazaAttr
#define PrintConfirmMoveButton ov09_022152DC
#define PrintMoveName ov09_022142FC
#define PrintPPLabel ov09_022143A0
#define PrintPokemonNameHeader ov09_02213E84
#define PrintSummaryScreenMovePPStats ov09_022151A8
#define String_Free String_Delete
#define Text_AddPrinterWithParamsAndColor AddTextPrinterParameterized2
#define Window_FillTilemap FillWindowPixelBuffer
#define Window_ScheduleCopyToVRAM ScheduleWindowCopyToVram
#define sMoveNameTextIDs ov09_0221B07C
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

void RenderConfirmLearnMoveContestStatsScreen(BattleParty *battleParty)
{
    String *string;
    u32 xOffset;

    Window_FillTilemap(&battleParty->windows[BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_POKEMON_NAME], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_PP_LABEL], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_PP], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_MOVE_NAME], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_APPEAL_PTS], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_CONTEST_EFFECT], 0);
    Window_FillTilemap(&battleParty->windows[BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_CONFIRM], 0);

    PrintPokemonNameHeader(battleParty, BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_POKEMON_NAME, FONT_SYSTEM, battleParty->context->selectedPartyIndex, 0, 0);
    PrintPPLabel(battleParty, BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_PP_LABEL, 0, 0);

    string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_AppealPtsLabel);
    xOffset = Font_CalcCenterAlignment(FONT_SYSTEM, string, 0, 96);
    Text_AddPrinterWithParamsAndColor(&battleParty->windows[BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_APPEAL_PTS], FONT_SYSTEM, string, xOffset, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);

    String_Free(string);
    Window_ScheduleCopyToVRAM(&battleParty->windows[BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_APPEAL_PTS]);

    if (battleParty->context->selectedMoveSlot < MOVE_TO_LEARN_SLOT) {
        BattlePartyPokemonMove *move = &battleParty->partyPokemon[battleParty->context->selectedPartyIndex].moves[battleParty->context->selectedMoveSlot];

        PrintMoveName(battleParty, move->move, BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_MOVE_NAME, sMoveNameTextIDs[battleParty->context->selectedMoveSlot], FONT_SYSTEM, 0, TEXT_COLOR(15, 14, 0));
        PrintMoveContestEffect(battleParty, BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_CONTEST_EFFECT, move->move);
        PrintSummaryScreenMovePPStats(battleParty, BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_PP, move->currentPP, move->maxPP);
    } else {
        u32 pp = MoveTable_LoadParam(battleParty->context->moveToLearn, MOVEATTRIBUTE_PP);

        PrintMoveName(battleParty, battleParty->context->moveToLearn, BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_MOVE_NAME, 73 /* D/P: literal, not the table */, FONT_SYSTEM, 0, TEXT_COLOR(15, 14, 0));
        PrintMoveContestEffect(battleParty, BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_CONTEST_EFFECT, battleParty->context->moveToLearn);
        PrintSummaryScreenMovePPStats(battleParty, BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_PP, pp, pp);
    }

    PrintConfirmMoveButton(battleParty, BATTLE_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_WINDOW_CONFIRM);
}

void BattlePartyText_DisplayErrorMessage(BattleParty *battleParty);

void BattlePartyText_PrintToErrorMessageBox(BattleParty *battleParty);

void BattlePartyText_PrintUseItemEffect(BattleParty *battleParty);

void BattlePartyText_PrintEmbargoPreventingItemUse(BattleParty *battleParty);
