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

u8 BattlePartyTask_SelectPokemonScreen(BattleParty *battleParty)
{
    enum BattleSelectPokemonScreenButton selectPokemonScreenButtonPressed = CheckSelectPokemonScreenButtonsPressed(battleParty);

    switch (selectPokemonScreenButtonPressed) {
    case BATTLE_POKEMON_SELECT_POKEMON_SCREEN_BUTTON_SHIFT:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_SELECT_POKEMON_SCREEN_BUTTON_OFFSET + BATTLE_POKEMON_SELECT_POKEMON_SCREEN_BUTTON_SHIFT);

        if (CheckCanSwitchPokemon(battleParty) == TRUE) {
            return TASK_STATE_EXIT;
        }

        battleParty->queuedState = TASK_STATE_DISPLAY_CANT_SWITCH_POKEMON_MESSAGE;
        return TASK_STATE_SCREEN_TRANSITION;
    case BATTLE_POKEMON_SELECT_POKEMON_SCREEN_BUTTON_SUMMARY:
        if (CheckSelectedPokemonIsEgg(battleParty) == TRUE) {
            break;
        }

        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_SELECT_POKEMON_SCREEN_BUTTON_OFFSET + BATTLE_POKEMON_SELECT_POKEMON_SCREEN_BUTTON_SUMMARY);
        battleParty->queuedState = TASK_STATE_SETUP_POKEMON_SUMMARY_SCREEN;
        return TASK_STATE_SCREEN_TRANSITION;
    case BATTLE_POKEMON_SELECT_POKEMON_SCREEN_BUTTON_CHECK_MOVES:
        if (CheckSelectedPokemonIsEgg(battleParty) == TRUE) {
            break;
        }

        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_PARTY_CHECK_MOVES_BUTTON_OFFSET);
        battleParty->queuedState = TASK_STATE_SETUP_POKEMON_MOVES_SCREEN;
        return TASK_STATE_SCREEN_TRANSITION;
    case BATTLE_POKEMON_SELECT_POKEMON_SCREEN_BUTTON_CANCEL:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_PARTY_CANCEL_BUTTON_OFFSET);
        battleParty->queuedState = TASK_STATE_SETUP_PARTY_POKEMON_SCREEN;
        return TASK_STATE_SCREEN_TRANSITION;
    }

    return TASK_STATE_SELECT_POKEMON_SCREEN;
}

u8 BattlePartyTask_PokemonSummaryScreen(BattleParty *battleParty)
{
    enum BattlePokemonSummaryScreenButton pokemonSummaryScreenButtonPressed = CheckPokemonSummaryScreenButtonsPressed(battleParty);

    switch (pokemonSummaryScreenButtonPressed) {
    case BATTLE_POKEMON_SUMMARY_SCREEN_BUTTON_PREV_POKEMON: {
        u8 newPartyIndex = UpdateSelectedPartyIndex(battleParty, battleParty->context->selectedPartyIndex, PARTY_PREV_POKEMON);

        if (newPartyIndex == NO_PARTY_INDEX_CHANGE) {
            break;
        }

        battleParty->context->selectedPartyIndex = newPartyIndex;
    }
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_POKEMON_PREV_NEXT_BUTTON_OFFSET);
        battleParty->queuedState = TASK_STATE_REFRESH_POKEMON_DETAILS_SCREENS;
        return TASK_STATE_SCREEN_TRANSITION;
    case BATTLE_POKEMON_SUMMARY_SCREEN_BUTTON_NEXT_POKEMON: {
        u8 newPartyIndex = UpdateSelectedPartyIndex(battleParty, battleParty->context->selectedPartyIndex, PARTY_NEXT_POKEMON);

        if (newPartyIndex == NO_PARTY_INDEX_CHANGE) {
            break;
        }

        battleParty->context->selectedPartyIndex = newPartyIndex;
    }
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_POKEMON_PREV_NEXT_BUTTON_OFFSET + 1);
        battleParty->queuedState = TASK_STATE_REFRESH_POKEMON_DETAILS_SCREENS;
        return TASK_STATE_SCREEN_TRANSITION;
    case BATTLE_POKEMON_SUMMARY_SCREEN_BUTTON_CHECK_MOVES:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_PARTY_CHECK_MOVES_BUTTON_OFFSET + 1);
        battleParty->queuedState = TASK_STATE_SETUP_POKEMON_MOVES_SCREEN;
        return TASK_STATE_SCREEN_TRANSITION;
    case BATTLE_POKEMON_SUMMARY_SCREEN_BUTTON_CANCEL:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_PARTY_CANCEL_BUTTON_OFFSET);
        battleParty->selectPokemonPreviousScreenButton = BATTLE_POKEMON_SELECT_POKEMON_SCREEN_BUTTON_SUMMARY;
        battleParty->queuedState = TASK_STATE_SETUP_SELECT_POKEMON_SCREEN;
        return TASK_STATE_SCREEN_TRANSITION;
    }

    return TASK_STATE_POKEMON_SUMMARY_SCREEN;
}

u8 BattlePartyTask_PokemonMovesScreen(BattleParty *battleParty)
{
    enum BattlePokemonMovesScreenButton pokemonMovesScreenButtonPressed = CheckPokemonMovesScreenButtonsPressed(battleParty);

    switch (pokemonMovesScreenButtonPressed) {
    case BATTLE_POKEMON_MOVES_SCREEN_BUTTON_MOVE_1:
    case BATTLE_POKEMON_MOVES_SCREEN_BUTTON_MOVE_2:
    case BATTLE_POKEMON_MOVES_SCREEN_BUTTON_MOVE_3:
    case BATTLE_POKEMON_MOVES_SCREEN_BUTTON_MOVE_4:
        if (battleParty->partyPokemon[battleParty->context->selectedPartyIndex].moves[pokemonMovesScreenButtonPressed].move == MOVE_NONE) {
            break;
        }

        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_POKEMON_MOVES_SCREEN_BUTTON_OFFSET + pokemonMovesScreenButtonPressed);
        battleParty->context->selectedMoveSlot = pokemonMovesScreenButtonPressed;
        battleParty->queuedState = TASK_STATE_SETUP_MOVE_SUMMARY_SCREEN;
        return TASK_STATE_SCREEN_TRANSITION;
    case BATTLE_POKEMON_MOVES_SCREEN_BUTTON_PREV_POKEMON: {
        u8 newPartyIndex = UpdateSelectedPartyIndex(battleParty, battleParty->context->selectedPartyIndex, PARTY_PREV_POKEMON);

        if (newPartyIndex == NO_PARTY_INDEX_CHANGE) {
            break;
        }

        battleParty->context->selectedPartyIndex = newPartyIndex;
    }
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_POKEMON_PREV_NEXT_BUTTON_OFFSET);
        battleParty->queuedState = TASK_STATE_REFRESH_POKEMON_DETAILS_SCREENS;
        return TASK_STATE_SCREEN_TRANSITION;

    case BATTLE_POKEMON_MOVES_SCREEN_BUTTON_NEXT_POKEMON: {
        u8 newPartyIndex = UpdateSelectedPartyIndex(battleParty, battleParty->context->selectedPartyIndex, PARTY_NEXT_POKEMON);

        if (newPartyIndex == NO_PARTY_INDEX_CHANGE) {
            break;
        }

        battleParty->context->selectedPartyIndex = newPartyIndex;
    }
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_POKEMON_PREV_NEXT_BUTTON_OFFSET + 1);
        battleParty->queuedState = TASK_STATE_REFRESH_POKEMON_DETAILS_SCREENS;
        return TASK_STATE_SCREEN_TRANSITION;
    case BATTLE_POKEMON_MOVES_SCREEN_BUTTON_SUMMARY:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_PARTY_SUMMARY_BUTTON_OFFSET + 1);
        battleParty->queuedState = TASK_STATE_SETUP_POKEMON_SUMMARY_SCREEN;
        return TASK_STATE_SCREEN_TRANSITION;
    case BATTLE_POKEMON_MOVES_SCREEN_BUTTON_CANCEL:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_PARTY_CANCEL_BUTTON_OFFSET);
        battleParty->selectPokemonPreviousScreenButton = BATTLE_POKEMON_SELECT_POKEMON_SCREEN_BUTTON_CHECK_MOVES;
        battleParty->queuedState = TASK_STATE_SETUP_SELECT_POKEMON_SCREEN;
        return TASK_STATE_SCREEN_TRANSITION;
    }

    return TASK_STATE_POKEMON_MOVES_SCREEN;
}

u8 BattlePartyTask_MoveSummaryScreen(BattleParty *battleParty)
{
    enum BattleMoveSummaryScreenButton moveSummaryScreenButtonPressed = CheckMoveSummaryScreenButtonsPressed(battleParty);

    switch (moveSummaryScreenButtonPressed) {
    case BATTLE_MOVE_SUMMARY_SCREEN_BUTTON_MOVE_1:
    case BATTLE_MOVE_SUMMARY_SCREEN_BUTTON_MOVE_2:
    case BATTLE_MOVE_SUMMARY_SCREEN_BUTTON_MOVE_3:
    case BATTLE_MOVE_SUMMARY_SCREEN_BUTTON_MOVE_4:
        if (battleParty->context->selectedMoveSlot != moveSummaryScreenButtonPressed && battleParty->partyPokemon[battleParty->context->selectedPartyIndex].moves[moveSummaryScreenButtonPressed].move == MOVE_NONE) {
            break;
        }

        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        battleParty->context->selectedMoveSlot = moveSummaryScreenButtonPressed;
        return TASK_STATE_SETUP_MOVE_SUMMARY_SCREEN;
    case BATTLE_MOVE_SUMMARY_SCREEN_BUTTON_CANCEL:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_PARTY_CANCEL_BUTTON_OFFSET);
        battleParty->queuedState = TASK_STATE_SETUP_POKEMON_MOVES_SCREEN;
        return TASK_STATE_SCREEN_TRANSITION;
    }

    return TASK_STATE_MOVE_SUMMARY_SCREEN;
}

u8 BattlePartyTask_LearnMoveScreen(BattleParty *battleParty)
{
    int learnMoveScreenButtonPressed = CheckTouchRectIsPressed(battleParty, sLearnMoveScreenTouchRects);

    if (learnMoveScreenButtonPressed == TOUCHSCREEN_INPUT_NONE) {
        learnMoveScreenButtonPressed = BattleSubMenuCursorTick(battleParty->cursor);

        if (learnMoveScreenButtonPressed == BATTLE_SUB_MENU_CURSOR_BACK_INDEX) {
            learnMoveScreenButtonPressed = BATTLE_LEARN_MOVE_SCREEN_BUTTON_CANCEL;
        }
    } else {
        BattlePartySprites_DisableCursor(battleParty);
    }

    switch (learnMoveScreenButtonPressed) {
    case BATTLE_LEARN_MOVE_SCREEN_BUTTON_MOVE_1:
    case BATTLE_LEARN_MOVE_SCREEN_BUTTON_MOVE_2:
    case BATTLE_LEARN_MOVE_SCREEN_BUTTON_MOVE_3:
    case BATTLE_LEARN_MOVE_SCREEN_BUTTON_MOVE_4:
    case BATTLE_LEARN_MOVE_SCREEN_BUTTON_MOVE_TO_LEARN:
        battleParty->context->selectedMoveSlot = (u8)learnMoveScreenButtonPressed;
        battleParty->learnMovePreviousScreenButton = (u8)learnMoveScreenButtonPressed;
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_LEARN_MOVE_SCREEN_BUTTON_OFFSET + learnMoveScreenButtonPressed);
        battleParty->queuedState = TASK_STATE_SETUP_CONFIRM_LEARN_MOVE_SCREEN;
        return TASK_STATE_SCREEN_TRANSITION;
    case BATTLE_LEARN_MOVE_SCREEN_BUTTON_CONTEST_STATS:
        if (battleParty->hasVisitedContestHall == FALSE) {
            break;
        }

        battleParty->displayingContestStats ^= TRUE;
        battleParty->learnMovePreviousScreenButton = (u8)learnMoveScreenButtonPressed;
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_PARTY_CONTEST_STATS_BUTTON_OFFSET);
        battleParty->queuedState = TASK_STATE_SETUP_LEARN_MOVE_SCREEN;
        return TASK_STATE_SCREEN_TRANSITION;
    case BATTLE_LEARN_MOVE_SCREEN_BUTTON_CANCEL:
        battleParty->context->selectedMoveSlot = MOVE_TO_LEARN_SLOT;
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_PARTY_CANCEL_BUTTON_OFFSET);
        battleParty->queuedState = TASK_STATE_EXIT;
        return TASK_STATE_SCREEN_TRANSITION;
    }

    return TASK_STATE_LEARN_MOVE_SCREEN;
}

u8 BattlePartyTask_ConfirmLearnMoveScreen(BattleParty *battleParty)
{
    int confirmLearnMovesScreenButtonPressed = CheckTouchRectIsPressed(battleParty, sConfirmLearnMoveScreenTouchRects);

    if (confirmLearnMovesScreenButtonPressed == TOUCHSCREEN_INPUT_NONE) {
        confirmLearnMovesScreenButtonPressed = BattleSubMenuCursorTick(battleParty->cursor);

        if (confirmLearnMovesScreenButtonPressed == BATTLE_SUB_MENU_CURSOR_BACK_INDEX) {
            confirmLearnMovesScreenButtonPressed = BATTLE_CONFIRM_LEARN_MOVE_SCREEN_BUTTON_CANCEL;
        }
    } else {
        BattlePartySprites_DisableCursor(battleParty);
    }

    switch (confirmLearnMovesScreenButtonPressed) {
    case BATTLE_CONFIRM_LEARN_MOVE_SCREEN_BUTTON_CONFIRM:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);

        if (battleParty->displayingContestStats == FALSE) {
            BattlePartyButtons_PressButton(battleParty, BATTLE_CONFIRM_LEARN_MOVE_SCREEN_BUTTON_OFFSET);
        } else {
            BattlePartyButtons_PressButton(battleParty, BATTLE_CONFIRM_LEARN_MOVE_SCREEN_BUTTON_OFFSET + 1);
        }

        if (CheckSelectedMoveIsHM(battleParty) == TRUE) {
            BattlePartyText_PrintHMMovesCantBeForgottenText(battleParty);

            if (battleParty->displayingContestStats == FALSE) {
                ClearMoveStats(battleParty);
            } else {
                ClearMoveContestStats(battleParty);
            }

            battleParty->queuedState = TASK_STATE_CONFIRM_LEARN_MOVE_SCREEN;
        } else {
            battleParty->queuedState = TASK_STATE_EXIT;
        }

        return TASK_STATE_SCREEN_TRANSITION;
    case BATTLE_CONFIRM_LEARN_MOVE_SCREEN_BUTTON_CONTEST_STATS:
        if (battleParty->hasVisitedContestHall == FALSE) {
            break;
        }

        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_PARTY_CONTEST_STATS_BUTTON_OFFSET);
        battleParty->displayingContestStats ^= TRUE;
        battleParty->confirmLearnMovePreviousScreenButton = (u8)confirmLearnMovesScreenButtonPressed;
        battleParty->queuedState = TASK_STATE_SETUP_CONFIRM_LEARN_MOVE_SCREEN;
        return TASK_STATE_SCREEN_TRANSITION;
    case BATTLE_CONFIRM_LEARN_MOVE_SCREEN_BUTTON_CANCEL:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_PARTY_CANCEL_BUTTON_OFFSET);
        battleParty->confirmLearnMovePreviousScreenButton = 0;
        battleParty->queuedState = TASK_STATE_SETUP_LEARN_MOVE_SCREEN;
        return TASK_STATE_SCREEN_TRANSITION;
    }

    return TASK_STATE_CONFIRM_LEARN_MOVE_SCREEN;
}

u8 BattlePartyTask_RestoreMovePPScreen(BattleParty *battleParty)
{
    BattlePartyContext *context = battleParty->context;
    int restoreMovePPScreenButtonPressed = CheckTouchRectIsPressed(battleParty, sRestoreMovePPScreenTouchRects);

    if (restoreMovePPScreenButtonPressed == TOUCHSCREEN_INPUT_NONE) {
        restoreMovePPScreenButtonPressed = BattleSubMenuCursorTick(battleParty->cursor);

        if (restoreMovePPScreenButtonPressed == BATTLE_SUB_MENU_CURSOR_BACK_INDEX) {
            restoreMovePPScreenButtonPressed = BATTLE_RESTORE_MOVE_PP_SCREEN_BUTTON_CANCEL;
        }
    } else {
        BattlePartySprites_DisableCursor(battleParty);
    }

    switch (restoreMovePPScreenButtonPressed) {
    case BATTLE_RESTORE_MOVE_PP_SCREEN_BUTTON_MOVE_1:
    case BATTLE_RESTORE_MOVE_PP_SCREEN_BUTTON_MOVE_2:
    case BATTLE_RESTORE_MOVE_PP_SCREEN_BUTTON_MOVE_3:
    case BATTLE_RESTORE_MOVE_PP_SCREEN_BUTTON_MOVE_4:
        if (battleParty->partyPokemon[context->selectedPartyIndex].moves[restoreMovePPScreenButtonPressed].move == MOVE_NONE) {
            break;
        }

        battleParty->context->selectedMoveSlot = (u8)restoreMovePPScreenButtonPressed;
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_RESTORE_MOVE_PP_SCREEN_BUTTON_OFFSET + restoreMovePPScreenButtonPressed);

        if (BattleSystem_UseBagItem(context->battleSys, context->battler, context->pokemonPartySlots[context->selectedPartyIndex], restoreMovePPScreenButtonPressed, context->selectedBattleBagItem) == TRUE) {
            battleParty->useItemState = BATTLE_PARTY_USE_ALL_MOVE_PP_RESTORATION_ITEM_STATE_INTIALISING;
            battleParty->queuedState = TASK_STATE_USE_RESTORATION_ITEM;
            return TASK_STATE_SCREEN_TRANSITION;
        } else {
            MessageLoader_GetString(battleParty->messageLoader, BattleParty_Text_ItemWontHaveAnyEffect, battleParty->string);
            BattlePartyText_DisplayErrorMessage(battleParty);
            battleParty->context->selectedPartyIndex = NO_SELECTION_PARTY_SLOT;
            battleParty->queuedState = TASK_STATE_EXIT;
            return TASK_STATE_AWAITING_TEXT_FINISH;
        }
        break;
    case BATTLE_RESTORE_MOVE_PP_SCREEN_BUTTON_CANCEL:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BattlePartyButtons_PressButton(battleParty, BATTLE_PARTY_CANCEL_BUTTON_OFFSET);
        battleParty->queuedState = TASK_STATE_SETUP_PARTY_POKEMON_SCREEN;
        return TASK_STATE_SCREEN_TRANSITION;
    }

    return TASK_STATE_RESTORE_MOVE_PP_SCREEN;
}

u8 BattlePartyTask_SetupPartyPokemonScreen(BattleParty *battleParty)
{
    ChangeBattlePartyScreen(battleParty, BATTLE_PARTY_SCREEN_POKEMON_PARTY);
    return TASK_STATE_PARTY_POKEMON_SCREEN;
}

u8 BattlePartyTask_SetupSelectPokemonScreen(BattleParty *battleParty)
{
    ChangeBattlePartyScreen(battleParty, BATTLE_PARTY_SCREEN_SELECT_POKEMON);
    return TASK_STATE_SELECT_POKEMON_SCREEN;
}

u8 BattlePartyTask_SetupPokemonSummaryScreen(BattleParty *battleParty)
{
    ChangeBattlePartyScreen(battleParty, BATTLE_PARTY_SCREEN_POKEMON_SUMMARY);
    return TASK_STATE_POKEMON_SUMMARY_SCREEN;
}

u8 BattlePartyTask_SetupPokemonMovesScreen(BattleParty *battleParty)
{
    ChangeBattlePartyScreen(battleParty, BATTLE_PARTY_SCREEN_POKEMON_MOVES);
    return TASK_STATE_POKEMON_MOVES_SCREEN;
}

u8 BattlePartyTask_SetupMoveSummaryScreen(BattleParty *battleParty)
{
    ChangeBattlePartyScreen(battleParty, BATTLE_PARTY_SCREEN_MOVE_SUMMARY);
    return TASK_STATE_MOVE_SUMMARY_SCREEN;
}

u8 BattlePartyTask_SetupLearnMoveScreen(BattleParty *battleParty)
{
    if (battleParty->displayingContestStats == FALSE) {
        ChangeBattlePartyScreen(battleParty, BATTLE_PARTY_SCREEN_LEARN_MOVE);
    } else {
        ChangeBattlePartyScreen(battleParty, BATTLE_PARTY_SCREEN_LEARN_MOVE_CONTEST_STATS);
    }

    return TASK_STATE_LEARN_MOVE_SCREEN;
}

u8 BattlePartyTask_SetupConfirmLearnMoveScreen(BattleParty *battleParty)
{
    BattlePartySprites_DrawMovesSprites(battleParty);

    if (battleParty->displayingContestStats == FALSE) {
        ChangeBattlePartyScreen(battleParty, BATTLE_PARTY_SCREEN_CONFIRM_LEARN_MOVE);
    } else {
        ChangeBattlePartyScreen(battleParty, BATTLE_PARTY_SCREEN_CONFIRM_LEARN_MOVE_CONTEST_STATS);
    }

    return TASK_STATE_CONFIRM_LEARN_MOVE_SCREEN;
}

u8 BattlePartyTask_SetupRestoreMovePPScreen(BattleParty *battleParty)
{
    ChangeBattlePartyScreen(battleParty, BATTLE_PARTY_SCREEN_RESTORE_MOVE_PP);

    if (Item_LoadParam(battleParty->context->selectedBattleBagItem, ITEM_PARAM_PP_RESTORE_ALL, battleParty->context->heapID) != FALSE) {
        return TASK_STATE_USE_ALL_MOVES_PP_RESTORATION_ITEM;
    }

    return TASK_STATE_RESTORE_MOVE_PP_SCREEN;
}

u8 BattlePartyTask_RefreshPokemonDetailsScreens(BattleParty *battleParty)
{
    BattlePartySprites_SetupScreen(battleParty, battleParty->currentScreen);
    BattlePartyText_ChangeScreen(battleParty, battleParty->currentScreen);
    BattlePartyButtons_InitializeButtons(battleParty, battleParty->currentScreen);
    DrawXPBar(battleParty, battleParty->currentScreen);

    if (battleParty->currentScreen == BATTLE_PARTY_SCREEN_POKEMON_SUMMARY) {
        return TASK_STATE_POKEMON_SUMMARY_SCREEN;
    }

    return TASK_STATE_POKEMON_MOVES_SCREEN;
}

u8 BattlePartyTask_DisplayCantSwitchMessage(BattleParty *battleParty)
{
    BattlePartyText_DisplayErrorMessage(battleParty);
    battleParty->queuedState = TASK_STATE_CLEAR_ERROR_MESSAGE;
    return TASK_STATE_AWAITING_TEXT_FINISH;
}

u8 BattlePartyTask_ClearErrorMessage(BattleParty *battleParty)
{
    Window_EraseMessageBox(&battleParty->messageBoxWindows[1], FALSE);
    return TASK_STATE_SELECT_POKEMON_SCREEN;
}

u8 BattlePartyTask_AwaitingTextFinish(BattleParty *battleParty)
{
    if (Text_IsPrinterActive(battleParty->textPrinterID) == FALSE) {
        return TASK_STATE_AWAITING_INPUT;
    }

    return TASK_STATE_AWAITING_TEXT_FINISH;
}

u8 BattlePartyTask_AwaitingInput(BattleParty *battleParty)
{
    if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B) || TouchScreen_Tapped() == TRUE) {
        return battleParty->queuedState;
    }

    return TASK_STATE_AWAITING_INPUT;
}

u8 BattlePartyTask_ScreenTransition(BattleParty *battleParty)
{
    if (battleParty->isAButtonPressed == FALSE) {
        return battleParty->queuedState;
    }

    return TASK_STATE_SCREEN_TRANSITION;
}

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
