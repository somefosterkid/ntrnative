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

static void RenderPartyPokemonScreen(BattleParty *battleParty);
static void RenderSelectPokemonScreen(BattleParty *battleParty);
static void RenderPokemonSummaryScreen(BattleParty *battleParty);
static void RenderPokemonMovesScreen(BattleParty *battleParty);
static void RenderMoveSummaryScreen(BattleParty *battleParty);
static void RenderRestoreMovePPScreen(BattleParty *battleParty);
static void RenderLearnMoveScreen(BattleParty *battleParty);
static void RenderConfirmLearnMoveScreen(BattleParty *battleParty);
static void RenderConfirmLearnMoveContestStatsScreen(BattleParty *battleParty);
static void PrintSelectedPokemonName(BattleParty *battleParty, u32 partyIndex);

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

void RenderConfirmLearnMoveContestStatsScreen(BattleParty *battleParty);

void BattlePartyText_DisplayErrorMessage(BattleParty *battleParty);

void BattlePartyText_PrintToErrorMessageBox(BattleParty *battleParty);

void BattlePartyText_PrintUseItemEffect(BattleParty *battleParty)
{
    BattlePartyContext *context = battleParty->context;
    Pokemon *mon;
    void *itemData = Item_Load(context->selectedBattleBagItem, ITEM_FILE_TYPE_DATA, context->heapID);
    u16 newHP;
    u8 healedStatusEffectFlags;

    mon = BattleSystem_GetPartyPokemon(context->battleSys, context->battler, context->pokemonPartySlots[context->selectedPartyIndex]);
    newHP = Pokemon_GetValue(mon, 0xa2, NULL);
    healedStatusEffectFlags = 0;

    if (Item_Get(itemData, ITEM_PARAM_HEAL_SLEEP) != FALSE) {
        healedStatusEffectFlags |= HEALED_STATUS_EFFECT_FLAG_SLEEP;
    }

    if (Item_Get(itemData, ITEM_PARAM_HEAL_POISON) != FALSE) {
        healedStatusEffectFlags |= HEALED_STATUS_EFFECT_FLAG_POISON;
    }

    if (Item_Get(itemData, ITEM_PARAM_HEAL_BURN) != FALSE) {
        healedStatusEffectFlags |= HEALED_STATUS_EFFECT_FLAG_BURN;
    }

    if (Item_Get(itemData, ITEM_PARAM_HEAL_FREEZE) != FALSE) {
        healedStatusEffectFlags |= HEALED_STATUS_EFFECT_FLAG_FREEZE;
    }

    if (Item_Get(itemData, ITEM_PARAM_HEAL_PARALYSIS) != FALSE) {
        healedStatusEffectFlags |= HEALED_STATUS_EFFECT_FLAG_PARALYSIS;
    }

    if (Item_Get(itemData, ITEM_PARAM_HEAL_CONFUSION) != FALSE) {
        healedStatusEffectFlags |= HEALED_STATUS_EFFECT_FLAG_CONFUSION;
    }

    if (Item_Get(itemData, ITEM_PARAM_HEAL_ATTRACT) != FALSE) {
        healedStatusEffectFlags |= HEALED_STATUS_EFFECT_FLAG_INFATUATION;
    }

    if (battleParty->partyPokemon[context->selectedPartyIndex].curHP == 0 && newHP != 0) {
        String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_ItemRevivedPokemon);
        StringTemplate_SetNickname(battleParty->stringTemplate, 0, Pokemon_GetBoxPokemon(mon));
        StringTemplate_Format(battleParty->stringTemplate, battleParty->string, string);
        String_Free(string);
    } else if (battleParty->partyPokemon[context->selectedPartyIndex].curHP != newHP) {
        String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_ItemRestoredHealth);
        StringTemplate_SetNickname(battleParty->stringTemplate, 0, Pokemon_GetBoxPokemon(mon));
        StringTemplate_SetNumber(battleParty->stringTemplate, 1, newHP - battleParty->partyPokemon[context->selectedPartyIndex].curHP, POKEMON_HP_STAT_DIGITS, PADDING_MODE_NONE, CHARSET_MODE_EN);
        StringTemplate_Format(battleParty->stringTemplate, battleParty->string, string);
        String_Free(string);
    } else if (Item_Get(itemData, ITEM_PARAM_PP_RESTORE) != FALSE || Item_Get(itemData, ITEM_PARAM_PP_RESTORE_ALL) != FALSE) {
        MessageLoader_GetString(battleParty->messageLoader, BattleParty_Text_ItemRestoredPP, battleParty->string);
    } else if (healedStatusEffectFlags == HEALED_STATUS_EFFECT_FLAG_SLEEP) {
        String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_ItemCuredSleep);
        StringTemplate_SetNickname(battleParty->stringTemplate, 0, Pokemon_GetBoxPokemon(mon));
        StringTemplate_Format(battleParty->stringTemplate, battleParty->string, string);
        String_Free(string);
    } else if (healedStatusEffectFlags == HEALED_STATUS_EFFECT_FLAG_POISON) {
        String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_ItemCuredPoisoning);
        StringTemplate_SetNickname(battleParty->stringTemplate, 0, Pokemon_GetBoxPokemon(mon));
        StringTemplate_Format(battleParty->stringTemplate, battleParty->string, string);
        String_Free(string);
    } else if (healedStatusEffectFlags == HEALED_STATUS_EFFECT_FLAG_BURN) {
        String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_ItemCuredBurn);
        StringTemplate_SetNickname(battleParty->stringTemplate, 0, Pokemon_GetBoxPokemon(mon));
        StringTemplate_Format(battleParty->stringTemplate, battleParty->string, string);
        String_Free(string);
    } else if (healedStatusEffectFlags == HEALED_STATUS_EFFECT_FLAG_FREEZE) {
        String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_ItemCuredFreeze);
        StringTemplate_SetNickname(battleParty->stringTemplate, 0, Pokemon_GetBoxPokemon(mon));
        StringTemplate_Format(battleParty->stringTemplate, battleParty->string, string);
        String_Free(string);
    } else if (healedStatusEffectFlags == HEALED_STATUS_EFFECT_FLAG_PARALYSIS) {
        String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_ItemCuredParalysis);
        StringTemplate_SetNickname(battleParty->stringTemplate, 0, Pokemon_GetBoxPokemon(mon));
        StringTemplate_Format(battleParty->stringTemplate, battleParty->string, string);
        String_Free(string);
    } else if (healedStatusEffectFlags == HEALED_STATUS_EFFECT_FLAG_CONFUSION) {
        String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_ItemCuredConfusion);
        StringTemplate_SetNickname(battleParty->stringTemplate, 0, Pokemon_GetBoxPokemon(mon));
        StringTemplate_Format(battleParty->stringTemplate, battleParty->string, string);
        String_Free(string);
    } else if (healedStatusEffectFlags == HEALED_STATUS_EFFECT_FLAG_INFATUATION) {
        String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_ItemCuredInfatuation);
        StringTemplate_SetNickname(battleParty->stringTemplate, 0, Pokemon_GetBoxPokemon(mon));
        StringTemplate_Format(battleParty->stringTemplate, battleParty->string, string);
        String_Free(string);
    } else {
        String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_ItemCuredMultipleStatuses);
        StringTemplate_SetNickname(battleParty->stringTemplate, 0, Pokemon_GetBoxPokemon(mon));
        StringTemplate_Format(battleParty->stringTemplate, battleParty->string, string);
        String_Free(string);
    }

    Heap_Free(itemData);
}

void BattlePartyText_PrintEmbargoPreventingItemUse(BattleParty *battleParty);
