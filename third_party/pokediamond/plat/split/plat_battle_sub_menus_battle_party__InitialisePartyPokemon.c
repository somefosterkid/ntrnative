#include "pch/global_pch.h"
#define MoveTable_CalcMaxPP WazaGetMaxPp
#define MoveTable_LoadParam GetWazaAttr
#define Party_GetCurrentCount Party_GetCount
#define Party_GetPokemonBySlotIndex Party_GetMonByIndex
#define Pokemon_GetGender GetMonGender
#define Pokemon_GetSpeciesBaseExpAt GetMonExpBySpeciesAndLevel
#define Pokemon_GetValue GetMonData
#include "pch/global_pch.h"
#include "battle_sub_menus/battle_party.h"

#include "constants/contests.h"
#include "constants/moves.h"
#include "constants/pokemon.h"
#include "generated/move_contest_effects.h"

#include "struct_decls/battle_system.h"

#include "applications/pokemon_summary_screen/main.h"
#include "battle/battle_system.h"
#include "battle_sub_menus/battle_party.h"
#include "battle_sub_menus/battle_party_buttons.h"
#include "battle_sub_menus/battle_party_sprites.h"
#include "battle_sub_menus/battle_party_text.h"
#include "battle_sub_menus/battle_sub_menu_cursor.h"

#include "bag.h"
#include "bg_window.h"
#include "font.h"
#include "font_special_chars.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "item.h"
#include "message.h"
#include "move_table.h"
#include "narc.h"
#include "palette.h"
#include "party.h"
#include "pokemon.h"
#include "render_window.h"
#include "sound_playback.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "touch_screen.h"
#include "unk_0208C098.h"
#include "unk_02094EDC.h"

#include "res/text/bank/battle_party.h"

#define TASK_STATE_INITIALIZE                          0
#define TASK_STATE_PARTY_POKEMON_SCREEN                1
#define TASK_STATE_SELECT_POKEMON_SCREEN               2
#define TASK_STATE_POKEMON_SUMMARY_SCREEN              3
#define TASK_STATE_POKEMON_MOVES_SCREEN                4
#define TASK_STATE_MOVE_SUMMARY_SCREEN                 5
#define TASK_STATE_SETUP_PARTY_POKEMON_SCREEN          6
#define TASK_STATE_SETUP_SELECT_POKEMON_SCREEN         7
#define TASK_STATE_SETUP_POKEMON_SUMMARY_SCREEN        8
#define TASK_STATE_SETUP_POKEMON_MOVES_SCREEN          9
#define TASK_STATE_SETUP_MOVE_SUMMARY_SCREEN           10
#define TASK_STATE_SETUP_LEARN_MOVE_SCREEN             11
#define TASK_STATE_SETUP_CONFIRM_LEARN_MOVE_SCREEN     12
#define TASK_STATE_SETUP_RESTORE_MOVE_PP_SCREEN        13
#define TASK_STATE_REFRESH_POKEMON_DETAILS_SCREENS     14
#define TASK_STATE_DISPLAY_CANT_SWITCH_POKEMON_MESSAGE 15
#define TASK_STATE_CLEAR_ERROR_MESSAGE                 16
#define TASK_STATE_AWAITING_TEXT_FINISH                17
#define TASK_STATE_AWAITING_INPUT                      18
#define TASK_STATE_LEARN_MOVE_SCREEN                   19
#define TASK_STATE_CONFIRM_LEARN_MOVE_SCREEN           20
#define TASK_STATE_RESTORE_MOVE_PP_SCREEN              21
#define TASK_STATE_SCREEN_TRANSITION                   22
#define TASK_STATE_USE_RESTORATION_ITEM                23
#define TASK_STATE_USE_ALL_MOVES_PP_RESTORATION_ITEM   24
#define TASK_STATE_EXIT                                25
#define TASK_STATE_FINISH_TASK                         26

#define NO_SELECTION_PARTY_SLOT MAX_PARTY_SIZE

#define NO_BUTTON_PRESSED     255
#define NO_PARTY_INDEX_CHANGE 255

#define PARTY_NEXT_POKEMON 1
#define PARTY_PREV_POKEMON -1

#define EXP_BAR_NUM_SEGMENTS   8
#define EXP_BAR_SEGMENT_PIXELS 8
#define EXP_BAR_MAX_PIXELS     EXP_BAR_NUM_SEGMENTS *EXP_BAR_SEGMENT_PIXELS

enum BattlePartyUseRestorationItemState {
    BATTLE_PARTY_USE_RESTORATION_ITEM_STATE_INITIALISING = 0,
    BATTLE_PARTY_USE_RESTORATION_ITEM_STATE_RESTORING_HP,
    BATTLE_PARTY_USE_RESTORATION_ITEM_STATE_RESTORING_PP,
    BATTLE_PARTY_USE_RESTORATION_ITEM_STATE_FINISHING,
    BATTLE_PARTY_USE_RESTORATION_ITEM_STATE_START_RESTORING_HP,
};

enum BattlePartyUseAllMovePPRestorationItemState {
    BATTLE_PARTY_USE_ALL_MOVE_PP_RESTORATION_ITEM_STATE_INTIALISING = 0,
    BATTLE_PARTY_USE_ALL_MOVE_PP_RESTORATION_ITEM_STATE_RESTORING_PP,
    BATTLE_PARTY_USE_ALL_MOVE_PP_RESTORATION_ITEM_STATE_FINISHING,
};

void BattlePartyTask_Tick(SysTask *task, void *taskParam);
u8 BattlePartyTask_Initialize(BattleParty *battleParty);
u8 BattlePartyTask_PartyPokemonScreen(BattleParty *battleParty);
u8 BattlePartyTask_SelectPokemonScreen(BattleParty *battleParty);
u8 BattlePartyTask_PokemonSummaryScreen(BattleParty *battleParty);
u8 BattlePartyTask_DisplayCantSwitchMessage(BattleParty *battleParty);
u8 BattlePartyTask_ClearErrorMessage(BattleParty *battleParty);
u8 BattlePartyTask_AwaitingTextFinish(BattleParty *battleParty);
u8 BattlePartyTask_AwaitingInput(BattleParty *battleParty);
u8 BattlePartyTask_RefreshPokemonDetailsScreens(BattleParty *battleParty);
u8 BattlePartyTask_MoveSummaryScreen(BattleParty *battleParty);
u8 BattlePartyTask_LearnMoveScreen(BattleParty *battleParty);
u8 BattlePartyTask_ConfirmLearnMoveScreen(BattleParty *battleParty);
u8 BattlePartyTask_RestoreMovePPScreen(BattleParty *battleParty);
u8 BattlePartyTask_ScreenTransition(BattleParty *battleParty);
u8 BattlePartyTask_SetupPartyPokemonScreen(BattleParty *battleParty);
u8 BattlePartyTask_SetupSelectPokemonScreen(BattleParty *battleParty);
u8 BattlePartyTask_SetupPokemonMovesScreen(BattleParty *battleParty);
u8 BattlePartyTask_SetupPokemonSummaryScreen(BattleParty *battleParty);
u8 BattlePartyTask_SetupMoveSummaryScreen(BattleParty *battleParty);
u8 BattlePartyTask_SetupLearnMoveScreen(BattleParty *battleParty);
u8 BattlePartyTask_SetupConfirmLearnMoveScreen(BattleParty *battleParty);
u8 BattlePartyTask_SetupRestoreMovePPScreen(BattleParty *battleParty);
u8 BattlePartyTask_UseRestorationItem(BattleParty *battleParty);
u8 BattlePartyTask_UseAllMovePPRestorationItem(BattleParty *battleParty);
u8 BattlePartyTask_Exit(BattleParty *battleParty);
BOOL BattlePartyTask_FinishTask(SysTask *task, BattleParty *battleParty);
u8 BattlePartyTask_PokemonMovesScreen(BattleParty *battleParty);
u8 PartyUseItemScreen(BattleParty *battleParty);
void InitializeBackground(BattleParty *battleParty);
void CleanupBackground(BgConfig *background);
void LoadGraphicsData(BattleParty *battleParty);
void InitializeMessageLoader(BattleParty *battleParty);
void CleanupMessageLoader(BattleParty *battleParty);
void InitialisePartyPokemon(BattleParty *battleParty);
BOOL CheckPartyPokemonScreenButtonPressed(BattleParty *battleParty);
enum BattleSelectPokemonScreenButton CheckSelectPokemonScreenButtonsPressed(BattleParty *battleParty);
enum BattlePokemonSummaryScreenButton CheckPokemonSummaryScreenButtonsPressed(BattleParty *battleParty);
enum BattleMoveSummaryScreenButton CheckMoveSummaryScreenButtonsPressed(BattleParty *battleParty);
enum BattlePokemonMovesScreenButton CheckPokemonMovesScreenButtonsPressed(BattleParty *battleParty);
int CheckTouchRectIsPressed(BattleParty *battleParty, const TouchScreenRect *rect);
void ChangeBattlePartyScreen(BattleParty *battleParty, enum BattlePartyScreen screen);
void DrawScreenBackground(BattleParty *battleParty, enum BattlePartyScreen screen);
BOOL CheckCanSwitchPokemon(BattleParty *battleParty);
u8 UpdateSelectedPartyIndex(BattleParty *battleParty, s32 selectedPartyIndex, s32 indexChange);
void DrawXPBar(BattleParty *battleParty, enum BattlePartyScreen screen);
void DrawXPBarSegment(BattleParty *battleParty, u16 fillVal, u16 x, u16 y);
void DrawMoveContestStats(BattleParty *battleParty, enum BattlePartyScreen screen);
BOOL CheckSelectedMoveIsHM(BattleParty *battleParty);
void ClearMoveStats(BattleParty *battleParty);
void ClearMoveContestStats(BattleParty *battleParty);
u8 CheckSelectedPokemonIsEgg(BattleParty *battleParty);
void UseBagItem(BattleSystem *battleSys, u16 item, u16 category, enum HeapID heapID);

extern const TouchScreenRect sPartyPokemonScreenTouchRects[];

extern const TouchScreenRect sSelectPokemonScreenTouchRects[];

extern const TouchScreenRect sPokemonSummaryScreenTouchRects[];

extern const TouchScreenRect sPokemonMovesScreenTouchRects[];

extern const TouchScreenRect sMoveSummaryScreenTouchRects[];

extern const TouchScreenRect sLearnMoveScreenTouchRects[];

extern const TouchScreenRect sConfirmLearnMoveScreenTouchRects[];

extern const TouchScreenRect sRestoreMovePPScreenTouchRects[];

void BattlePartyTask_Start(BattlePartyContext *context);

void BattlePartyTask_Tick(SysTask *task, void *taskParam);

u8 BattlePartyTask_Initialize(BattleParty *battleParty);

u8 BattlePartyTask_PartyPokemonScreen(BattleParty *battleParty);

u8 PartyUseItemScreen(BattleParty *battleParty);

u8 BattlePartyTask_SelectPokemonScreen(BattleParty *battleParty);

u8 BattlePartyTask_PokemonSummaryScreen(BattleParty *battleParty);

u8 BattlePartyTask_PokemonMovesScreen(BattleParty *battleParty);

u8 BattlePartyTask_MoveSummaryScreen(BattleParty *battleParty);

u8 BattlePartyTask_LearnMoveScreen(BattleParty *battleParty);

u8 BattlePartyTask_ConfirmLearnMoveScreen(BattleParty *battleParty);

u8 BattlePartyTask_RestoreMovePPScreen(BattleParty *battleParty);

u8 BattlePartyTask_SetupPartyPokemonScreen(BattleParty *battleParty);

u8 BattlePartyTask_SetupSelectPokemonScreen(BattleParty *battleParty);

u8 BattlePartyTask_SetupPokemonSummaryScreen(BattleParty *battleParty);

u8 BattlePartyTask_SetupPokemonMovesScreen(BattleParty *battleParty);

u8 BattlePartyTask_SetupMoveSummaryScreen(BattleParty *battleParty);

u8 BattlePartyTask_SetupLearnMoveScreen(BattleParty *battleParty);

u8 BattlePartyTask_SetupConfirmLearnMoveScreen(BattleParty *battleParty);

u8 BattlePartyTask_SetupRestoreMovePPScreen(BattleParty *battleParty);

u8 BattlePartyTask_RefreshPokemonDetailsScreens(BattleParty *battleParty);

u8 BattlePartyTask_DisplayCantSwitchMessage(BattleParty *battleParty);

u8 BattlePartyTask_ClearErrorMessage(BattleParty *battleParty);

u8 BattlePartyTask_AwaitingTextFinish(BattleParty *battleParty);

u8 BattlePartyTask_AwaitingInput(BattleParty *battleParty);

u8 BattlePartyTask_ScreenTransition(BattleParty *battleParty);

u8 BattlePartyTask_UseRestorationItem(BattleParty *battleParty);

u8 BattlePartyTask_UseAllMovePPRestorationItem(BattleParty *battleParty);

u8 BattlePartyTask_Exit(BattleParty *battleParty);

BOOL BattlePartyTask_FinishTask(SysTask *task, BattleParty *battleParty);

void InitializeBackground(BattleParty *battleParty);

void CleanupBackground(BgConfig *battleParty);

void LoadGraphicsData(BattleParty *battleParty);

void InitializeMessageLoader(BattleParty *battleParty);

void CleanupMessageLoader(BattleParty *battleParty);

void InitialisePartyPokemon(BattleParty *battleParty)
{
    for (u16 i = 0; i < Party_GetCurrentCount(battleParty->context->party); i++) {
        battleParty->partyPokemon[i].mon = Party_GetPokemonBySlotIndex(battleParty->context->party, i);
        battleParty->partyPokemon[i].species = Pokemon_GetValue(battleParty->partyPokemon[i].mon, MON_DATA_SPECIES, NULL);

        if (battleParty->partyPokemon[i].species == SPECIES_NONE) {
            continue;
        }

        battleParty->partyPokemon[i].attack = Pokemon_GetValue(battleParty->partyPokemon[i].mon, 0xa4, NULL);
        battleParty->partyPokemon[i].defence = Pokemon_GetValue(battleParty->partyPokemon[i].mon, 0xa5, NULL);
        battleParty->partyPokemon[i].speed = Pokemon_GetValue(battleParty->partyPokemon[i].mon, 0xa6, NULL);
        battleParty->partyPokemon[i].spAtk = Pokemon_GetValue(battleParty->partyPokemon[i].mon, 0xa7, NULL);
        battleParty->partyPokemon[i].spDef = Pokemon_GetValue(battleParty->partyPokemon[i].mon, 0xa8, NULL);
        battleParty->partyPokemon[i].curHP = Pokemon_GetValue(battleParty->partyPokemon[i].mon, 0xa2, NULL);
        battleParty->partyPokemon[i].maxHP = Pokemon_GetValue(battleParty->partyPokemon[i].mon, 0xa3, NULL);
        battleParty->partyPokemon[i].type_1 = (u8)Pokemon_GetValue(battleParty->partyPokemon[i].mon, 0xb0, NULL);
        battleParty->partyPokemon[i].type_2 = (u8)Pokemon_GetValue(battleParty->partyPokemon[i].mon, 0xb1, NULL);
        battleParty->partyPokemon[i].level = (u8)Pokemon_GetValue(battleParty->partyPokemon[i].mon, 0xa0, NULL);

        if (Pokemon_GetValue(battleParty->partyPokemon[i].mon, 0xaf, NULL) == TRUE) {
            battleParty->partyPokemon[i].hideGenderMarker = FALSE;
        } else {
            battleParty->partyPokemon[i].hideGenderMarker = TRUE;
        }

        battleParty->partyPokemon[i].gender = Pokemon_GetGender(battleParty->partyPokemon[i].mon);
        battleParty->partyPokemon[i].summaryStatus = PokemonSummaryScreen_StatusIconAnimIdx(battleParty->partyPokemon[i].mon);
        battleParty->partyPokemon[i].isEgg = (u8)Pokemon_GetValue(battleParty->partyPokemon[i].mon, MON_DATA_IS_EGG, NULL);
        battleParty->partyPokemon[i].ability = (u16)Pokemon_GetValue(battleParty->partyPokemon[i].mon, MON_DATA_ABILITY, NULL);
        battleParty->partyPokemon[i].heldItem = (u16)Pokemon_GetValue(battleParty->partyPokemon[i].mon, MON_DATA_HELD_ITEM, NULL);
        battleParty->partyPokemon[i].exp = Pokemon_GetValue(battleParty->partyPokemon[i].mon, MON_DATA_EXPERIENCE, NULL);
        battleParty->partyPokemon[i].currentLevelBaseExp = Pokemon_GetSpeciesBaseExpAt(battleParty->partyPokemon[i].species, battleParty->partyPokemon[i].level);

        if (battleParty->partyPokemon[i].level == MAX_POKEMON_LEVEL) {
            battleParty->partyPokemon[i].nextLevelExp = battleParty->partyPokemon[i].currentLevelBaseExp;
        } else {
            battleParty->partyPokemon[i].nextLevelExp = Pokemon_GetSpeciesBaseExpAt(battleParty->partyPokemon[i].species, battleParty->partyPokemon[i].level + 1);
        }

        battleParty->partyPokemon[i].cool = (u8)Pokemon_GetValue(battleParty->partyPokemon[i].mon, MON_DATA_COOL, NULL);
        battleParty->partyPokemon[i].beauty = (u8)Pokemon_GetValue(battleParty->partyPokemon[i].mon, MON_DATA_BEAUTY, NULL);
        battleParty->partyPokemon[i].cute = (u8)Pokemon_GetValue(battleParty->partyPokemon[i].mon, MON_DATA_CUTE, NULL);
        battleParty->partyPokemon[i].smart = (u8)Pokemon_GetValue(battleParty->partyPokemon[i].mon, MON_DATA_SMART, NULL);
        battleParty->partyPokemon[i].tough = (u8)Pokemon_GetValue(battleParty->partyPokemon[i].mon, MON_DATA_TOUGH, NULL);
        battleParty->partyPokemon[i].mail = (u16)Pokemon_GetValue(battleParty->partyPokemon[i].mon, 0xa1, NULL);
        battleParty->partyPokemon[i].form = (u8)Pokemon_GetValue(battleParty->partyPokemon[i].mon, MON_DATA_FORM, NULL);

        for (u16 l = 0; l < LEARNED_MOVES_MAX; l++) {
            BattlePartyPokemonMove *move = &battleParty->partyPokemon[i].moves[l];

            move->move = Pokemon_GetValue(battleParty->partyPokemon[i].mon, MON_DATA_MOVE1 + l, NULL);

            if (move->move == MOVE_NONE) {
                continue;
            }

            move->currentPP = Pokemon_GetValue(battleParty->partyPokemon[i].mon, MON_DATA_MOVE1_PP + l, NULL);
            move->maxPP = Pokemon_GetValue(battleParty->partyPokemon[i].mon, MON_DATA_MOVE1_PP_UPS + l, NULL);
            move->maxPP = MoveTable_CalcMaxPP(move->move, move->maxPP);
            move->type = MoveTable_LoadParam(move->move, MOVEATTRIBUTE_TYPE);
            move->class = MoveTable_LoadParam(move->move, MOVEATTRIBUTE_CLASS);
            move->accuracy = MoveTable_LoadParam(move->move, MOVEATTRIBUTE_ACCURACY);
            move->power = MoveTable_LoadParam(move->move, MOVEATTRIBUTE_POWER);
        }
    }
}

BOOL CheckPartyPokemonScreenButtonPressed(BattleParty *battleParty);

enum BattleSelectPokemonScreenButton CheckSelectPokemonScreenButtonsPressed(BattleParty *battleParty);

enum BattlePokemonSummaryScreenButton CheckPokemonSummaryScreenButtonsPressed(BattleParty *battleParty);

enum BattlePokemonMovesScreenButton CheckPokemonMovesScreenButtonsPressed(BattleParty *battleParty);

enum BattleMoveSummaryScreenButton CheckMoveSummaryScreenButtonsPressed(BattleParty *battleParty);

int CheckTouchRectIsPressed(BattleParty *battleParty, const TouchScreenRect *rect);

u8 BattlePartyTask_CheckCanPartySlotBeSelected(BattleParty *battleParty, s32 partySlot);

u8 UpdateSelectedPartyIndex(BattleParty *battleParty, s32 selectedPartyIndex, s32 indexChange);

void DrawXPBar(BattleParty *battleParty, enum BattlePartyScreen screen);

void DrawXPBarSegment(BattleParty *battleParty, u16 fillVal, u16 x, u16 y);

void DrawAppealPt(BattleParty *battleParty, u16 fillVal, u8 pointSlot);

void DrawEmptyAppealPts(BattleParty *battleParty);

void DrawMoveContestStats(BattleParty *battleParty, enum BattlePartyScreen screen);

void ChangeBattlePartyScreen(BattleParty *battleParty, enum BattlePartyScreen screen);

extern const u32 ScreenBackgroundDataMemberIndexes[][2];

void DrawScreenBackground(BattleParty *battleParty, enum BattlePartyScreen screen);

BOOL CheckCanSwitchPokemon(BattleParty *battleParty);

u8 CheckSelectedPokemonIsEgg(BattleParty *battleParty);

BOOL BattlePartyTask_CheckIfPartnerBattle(BattleParty *battleParty);

BOOL BattlePartyTask_CheckIf2V2Battle(BattleParty *battleParty);

BOOL BattlePartyTask_CheckIfSwitchingWithPartnersPokemon(BattleParty *battleParty, u8 partySlot);

BOOL CheckSelectedMoveIsHM(BattleParty *battleParty);

void ClearMoveStats(BattleParty *battleParty);

void ClearMoveContestStats(BattleParty *battleParty);

void UseBagItem(BattleSystem *battleSys, u16 item, u16 category, enum HeapID heapID);
