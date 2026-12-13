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

void BattlePartyTask_Start(BattlePartyContext *context)
{
    BattleParty *battleParty;

    if (context->selectedPartyIndex > 5) {
        context->selectedPartyIndex = 0;
    }

    battleParty = SysTask_GetParam(SysTask_StartAndAllocateParam(BattlePartyTask_Tick, sizeof(BattleParty), 0, context->heapID));
    memset(battleParty, 0, sizeof(BattleParty));

    battleParty->context = context;
    battleParty->background = BattleSystem_GetBgConfig(context->battleSys);
    battleParty->palette = BattleSystem_GetPaletteData(context->battleSys);
    battleParty->currentState = TASK_STATE_INITIALIZE;
    battleParty->partySlotLearningMove = context->selectedPartyIndex;
    battleParty->hasVisitedContestHall = BattleSystem_GetVisitedContestHall(context->battleSys);
    battleParty->battlerSlot = BattleSystem_GetBattlerType(context->battleSys, context->battler);
}

void BattlePartyTask_Tick(SysTask *task, void *taskParam)
{
    BattleParty *battleParty = taskParam;

    switch (battleParty->currentState) {
    case TASK_STATE_INITIALIZE:
        battleParty->currentState = BattlePartyTask_Initialize(battleParty);
        break;
    case TASK_STATE_PARTY_POKEMON_SCREEN:
        battleParty->currentState = BattlePartyTask_PartyPokemonScreen(battleParty);
        break;
    case TASK_STATE_SELECT_POKEMON_SCREEN:
        battleParty->currentState = BattlePartyTask_SelectPokemonScreen(battleParty);
        break;
    case TASK_STATE_POKEMON_SUMMARY_SCREEN:
        battleParty->currentState = BattlePartyTask_PokemonSummaryScreen(battleParty);
        break;
    case TASK_STATE_POKEMON_MOVES_SCREEN:
        battleParty->currentState = BattlePartyTask_PokemonMovesScreen(battleParty);
        break;
    case TASK_STATE_MOVE_SUMMARY_SCREEN:
        battleParty->currentState = BattlePartyTask_MoveSummaryScreen(battleParty);
        break;
    case TASK_STATE_SETUP_PARTY_POKEMON_SCREEN:
        battleParty->currentState = BattlePartyTask_SetupPartyPokemonScreen(battleParty);
        break;
    case TASK_STATE_SETUP_SELECT_POKEMON_SCREEN:
        battleParty->currentState = BattlePartyTask_SetupSelectPokemonScreen(battleParty);
        break;
    case TASK_STATE_SETUP_POKEMON_SUMMARY_SCREEN:
        battleParty->currentState = BattlePartyTask_SetupPokemonSummaryScreen(battleParty);
        break;
    case TASK_STATE_SETUP_POKEMON_MOVES_SCREEN:
        battleParty->currentState = BattlePartyTask_SetupPokemonMovesScreen(battleParty);
        break;
    case TASK_STATE_SETUP_MOVE_SUMMARY_SCREEN:
        battleParty->currentState = BattlePartyTask_SetupMoveSummaryScreen(battleParty);
        break;
    case TASK_STATE_SETUP_LEARN_MOVE_SCREEN:
        battleParty->currentState = BattlePartyTask_SetupLearnMoveScreen(battleParty);
        break;
    case TASK_STATE_SETUP_CONFIRM_LEARN_MOVE_SCREEN:
        battleParty->currentState = BattlePartyTask_SetupConfirmLearnMoveScreen(battleParty);
        break;
    case TASK_STATE_SETUP_RESTORE_MOVE_PP_SCREEN:
        battleParty->currentState = BattlePartyTask_SetupRestoreMovePPScreen(battleParty);
        break;
    case TASK_STATE_REFRESH_POKEMON_DETAILS_SCREENS:
        battleParty->currentState = BattlePartyTask_RefreshPokemonDetailsScreens(battleParty);
        break;
    case TASK_STATE_DISPLAY_CANT_SWITCH_POKEMON_MESSAGE:
        battleParty->currentState = BattlePartyTask_DisplayCantSwitchMessage(battleParty);
        break;
    case TASK_STATE_CLEAR_ERROR_MESSAGE:
        battleParty->currentState = BattlePartyTask_ClearErrorMessage(battleParty);
        break;
    case TASK_STATE_AWAITING_TEXT_FINISH:
        battleParty->currentState = BattlePartyTask_AwaitingTextFinish(battleParty);
        break;
    case TASK_STATE_AWAITING_INPUT:
        battleParty->currentState = BattlePartyTask_AwaitingInput(battleParty);
        break;
    case TASK_STATE_LEARN_MOVE_SCREEN:
        battleParty->currentState = BattlePartyTask_LearnMoveScreen(battleParty);
        break;
    case TASK_STATE_CONFIRM_LEARN_MOVE_SCREEN:
        battleParty->currentState = BattlePartyTask_ConfirmLearnMoveScreen(battleParty);
        break;
    case TASK_STATE_RESTORE_MOVE_PP_SCREEN:
        battleParty->currentState = BattlePartyTask_RestoreMovePPScreen(battleParty);
        break;
    case TASK_STATE_SCREEN_TRANSITION:
        battleParty->currentState = BattlePartyTask_ScreenTransition(battleParty);
        break;
    case TASK_STATE_USE_RESTORATION_ITEM:
        battleParty->currentState = BattlePartyTask_UseRestorationItem(battleParty);
        break;
    case TASK_STATE_USE_ALL_MOVES_PP_RESTORATION_ITEM:
        battleParty->currentState = BattlePartyTask_UseAllMovePPRestorationItem(battleParty);
        break;
    case TASK_STATE_EXIT:
        battleParty->currentState = BattlePartyTask_Exit(battleParty);
        break;

    case TASK_STATE_FINISH_TASK:
        if (BattlePartyTask_FinishTask(task, battleParty) == TRUE) {
            return;
        }
    }

    BattlePartySprites_TickPartyPokemonSpriteAnimations(battleParty);
    SpriteSystem_DrawSprites(battleParty->spriteManager);
    BattlePartyButtons_Tick(battleParty);
}

u8 BattlePartyTask_Initialize(BattleParty *battleParty)
{
    u8 nextState;

    G2S_BlendNone();

    if (battleParty->context->battlePartyMode == BATTLE_PARTY_MODE_LEARN_MOVE) {
        battleParty->currentScreen = BATTLE_PARTY_SCREEN_LEARN_MOVE;
        nextState = TASK_STATE_LEARN_MOVE_SCREEN;
    } else {
        battleParty->currentScreen = BATTLE_PARTY_SCREEN_POKEMON_PARTY;
        nextState = TASK_STATE_PARTY_POKEMON_SCREEN;
    }

    battleParty->cursor = MakeBattleSubMenuCursor(battleParty->context->heapID);

    InitialisePartyPokemon(battleParty);
    InitializeBackground(battleParty);
    LoadGraphicsData(battleParty);
    InitializeMessageLoader(battleParty);

    Font_InitManager(FONT_SUBSCREEN, battleParty->context->heapID);

    DrawScreenBackground(battleParty, battleParty->currentScreen);
    BattlePartyButtons_InitializeButtons(battleParty, battleParty->currentScreen);
    BattlePartyButtons_LoadScreenPaletteData(battleParty, battleParty->currentScreen);
    BattlePartySprites_InitializeSprites(battleParty);
    BattlePartySprites_SetupScreen(battleParty, battleParty->currentScreen);
    BattlePartyText_InitializeWindows(battleParty);
    BattlePartyText_ChangeScreen(battleParty, battleParty->currentScreen);

    if (battleParty->context->isCursorEnabled != FALSE) {
        SetBattleSubMenuCursorVisibility(battleParty->cursor, TRUE);
    }

    if (battleParty->currentScreen == BATTLE_PARTY_SCREEN_POKEMON_PARTY && BattlePartyTask_CheckIfSwitchingWithPartnersPokemon(battleParty, 0) == TRUE) {
        battleParty->context->selectedPartyIndex = 1;
    }

    BattlePartySprites_SetupCursor(battleParty, battleParty->currentScreen);
    DrawXPBar(battleParty, battleParty->currentScreen);

    PaletteData_StartFade(battleParty->palette, PLTTBUF_SUB_BG_F | PLTTBUF_SUB_OBJ_F, 0xffff, -8, 16, 0, 0);

    return nextState;
}

u8 BattlePartyTask_PartyPokemonScreen(BattleParty *battleParty)
{
    if (PaletteData_GetSelectedBuffersMask(battleParty->palette) != 0) {
        return TASK_STATE_PARTY_POKEMON_SCREEN;
    }

    if (CheckPartyPokemonScreenButtonPressed(battleParty) == TRUE) {
        if (battleParty->context->selectedPartyIndex == NO_SELECTION_PARTY_SLOT) {
            if (battleParty->context->battlePartyMode != BATTLE_PARTY_MODE_SELECT_POKEMON_NO_CANCEL) {
                Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
                BattlePartyButtons_PressButton(battleParty, NO_SELECTION_PARTY_SLOT);
                return TASK_STATE_EXIT;
            }
        } else {
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            BattlePartyButtons_PressButton(battleParty, battleParty->context->selectedPartyIndex);

            if (battleParty->context->battlePartyMode == BATTLE_PARTY_MODE_USE_ITEM) {
                return PartyUseItemScreen(battleParty);
            } else {
                battleParty->queuedState = TASK_STATE_SETUP_SELECT_POKEMON_SCREEN;
            }

            return TASK_STATE_SCREEN_TRANSITION;
        }
    }

    return TASK_STATE_PARTY_POKEMON_SCREEN;
}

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

void InitialisePartyPokemon(BattleParty *battleParty);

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
