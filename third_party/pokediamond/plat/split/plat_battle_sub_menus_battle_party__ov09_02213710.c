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

void InitialisePartyPokemon(BattleParty *battleParty);

BOOL CheckPartyPokemonScreenButtonPressed(BattleParty *battleParty);

enum BattleSelectPokemonScreenButton CheckSelectPokemonScreenButtonsPressed(BattleParty *battleParty);

enum BattlePokemonSummaryScreenButton CheckPokemonSummaryScreenButtonsPressed(BattleParty *battleParty);

enum BattlePokemonMovesScreenButton CheckPokemonMovesScreenButtonsPressed(BattleParty *battleParty);

enum BattleMoveSummaryScreenButton CheckMoveSummaryScreenButtonsPressed(BattleParty *battleParty);

int CheckTouchRectIsPressed(BattleParty *battleParty, const TouchScreenRect *rect);

u8 BattlePartyTask_CheckCanPartySlotBeSelected(BattleParty *battleParty, s32 partySlot);

u8 UpdateSelectedPartyIndex(BattleParty *battleParty, s32 selectedPartyIndex, s32 indexChange);

void DrawXPBar(BattleParty *battleParty, enum BattlePartyScreen screen)
{
    BattlePartyPokemon *pokemon;
    u32 expFromCurrentToNextLevel;
    u32 expTowardsNextLevel;
    u16 fillVal;
    u8 expBarFilledPixels;
    u8 i;

    if (screen != BATTLE_PARTY_SCREEN_POKEMON_SUMMARY) {
        return;
    }

    pokemon = &battleParty->partyPokemon[battleParty->context->selectedPartyIndex];

    if (pokemon->level < MAX_POKEMON_LEVEL) {
        expFromCurrentToNextLevel = pokemon->nextLevelExp - pokemon->currentLevelBaseExp;
        expTowardsNextLevel = pokemon->exp - pokemon->currentLevelBaseExp;
    } else {
        expFromCurrentToNextLevel = 0;
        expTowardsNextLevel = 0;
    }

    expBarFilledPixels = App_PixelCount(expTowardsNextLevel, expFromCurrentToNextLevel, EXP_BAR_MAX_PIXELS);

    for (i = 0; i < EXP_BAR_NUM_SEGMENTS; i++) {
        if (expBarFilledPixels >= EXP_BAR_SEGMENT_PIXELS) {
            fillVal = 22 + EXP_BAR_SEGMENT_PIXELS;
        } else {
            fillVal = 22 + expBarFilledPixels;
        }

        DrawXPBarSegment(battleParty, fillVal, 10 + i, 8);

        if (expBarFilledPixels < EXP_BAR_SEGMENT_PIXELS) {
            expBarFilledPixels = 0;
        } else {
            expBarFilledPixels -= EXP_BAR_SEGMENT_PIXELS;
        }
    }

    Bg_ScheduleTilemapTransfer(battleParty->background, BG_LAYER_SUB_3);
}

void DrawXPBarSegment(BattleParty *battleParty, u16 fillVal, u16 x, u16 y)
{
    Bg_FillTilemapRect(battleParty->background, BG_LAYER_SUB_3, fillVal, x, y, 1, 1, TILEMAP_FILL_VAL_KEEP_PALETTE);
}

void DrawAppealPt(BattleParty *battleParty, u16 fillVal, u8 pointSlot)
{
    Bg_FillTilemapRect(battleParty->background, BG_LAYER_SUB_3, fillVal, 2 + pointSlot * 2, 14, 1, 1, TILEMAP_FILL_VAL_KEEP_PALETTE);
    Bg_FillTilemapRect(battleParty->background, BG_LAYER_SUB_3, fillVal + 1, 3 + pointSlot * 2, 14, 1, 1, TILEMAP_FILL_VAL_KEEP_PALETTE);
    Bg_FillTilemapRect(battleParty->background, BG_LAYER_SUB_3, fillVal + TILE_SIZE_4BPP, 2 + pointSlot * 2, 15, 1, 1, TILEMAP_FILL_VAL_KEEP_PALETTE);
    Bg_FillTilemapRect(battleParty->background, BG_LAYER_SUB_3, fillVal + TILE_SIZE_4BPP + 1, 3 + pointSlot * 2, 15, 1, 1, TILEMAP_FILL_VAL_KEEP_PALETTE);
}

void DrawEmptyAppealPts(BattleParty *battleParty)
{
    for (u16 i = 0; i < MAX_APPEAL_HEARTS; i++) {
        DrawAppealPt(battleParty, 293, i);
    }
}

void DrawMoveContestStats(BattleParty *battleParty, enum BattlePartyScreen screen)
{
    enum MoveContestEffect contestEffect;
    u16 selectedMove;
    s8 appealPts;

    if (screen != BATTLE_PARTY_SCREEN_CONFIRM_LEARN_MOVE_CONTEST_STATS) {
        return;
    }

    DrawEmptyAppealPts(battleParty);

    if (battleParty->context->selectedMoveSlot < MOVE_TO_LEARN_SLOT) {
        BattlePartyPokemonMove *move = &battleParty->partyPokemon[battleParty->context->selectedPartyIndex].moves[battleParty->context->selectedMoveSlot];

        selectedMove = move->move;
    } else {
        selectedMove = battleParty->context->moveToLearn;
    }

    contestEffect = MoveTable_LoadParam(selectedMove, MOVEATTRIBUTE_CONTEST_EFFECT);
    appealPts = sub_02095734(contestEffect) / POINTS_PER_APPEAL_HEART;

    for (u16 i = 0; i < appealPts; i++) {
        DrawAppealPt(battleParty, 320, i);
    }

    Bg_ScheduleTilemapTransfer(battleParty->background, BG_LAYER_SUB_3);
}

void ChangeBattlePartyScreen(BattleParty *battleParty, enum BattlePartyScreen screen)
{
    DrawScreenBackground(battleParty, screen);

    Bg_ScheduleFillTilemap(battleParty->background, BG_LAYER_SUB_0, 0);
    Bg_ScheduleFillTilemap(battleParty->background, BG_LAYER_SUB_1, 0);

    BattlePartySprites_SetupScreen(battleParty, screen);
    BattlePartyText_ClearScreenWindows(battleParty);
    BattlePartyText_InitializeScreenWindows(battleParty, screen);
    BattlePartyText_ChangeScreen(battleParty, screen);
    DrawXPBar(battleParty, screen);
    DrawMoveContestStats(battleParty, screen);
    BattlePartySprites_SetupCursor(battleParty, screen);
    BattlePartyButtons_InitializeButtons(battleParty, screen);
    BattlePartyButtons_LoadScreenPaletteData(battleParty, screen);

    battleParty->currentScreen = screen;
}

extern const u32 ScreenBackgroundDataMemberIndexes[][2];

void DrawScreenBackground(BattleParty *battleParty, enum BattlePartyScreen screen)
{
    for (u32 i = 0; i < 2; i++) {
        void *buffer = NARC_AllocAndReadWholeMemberByIndexPair(NARC_INDEX_BATTLE__GRAPHIC__PL_B_PLIST_GRA, ScreenBackgroundDataMemberIndexes[screen][i], battleParty->context->heapID);
        NNSG2dScreenData *screenData;
        NNS_G2dGetUnpackedScreenData(buffer, &screenData);
        Bg_LoadToTilemapRect(battleParty->background, BG_LAYER_SUB_2 + i, (u16 *)screenData->rawData, 0, 0, 32, 24);
        Bg_ScheduleTilemapTransfer(battleParty->background, BG_LAYER_SUB_2 + i);
        Heap_Free(buffer);
    }
}

BOOL CheckCanSwitchPokemon(BattleParty *battleParty)
{
    BattlePartyPokemon *pokemon = &battleParty->partyPokemon[battleParty->context->selectedPartyIndex];

    if (BattlePartyTask_CheckIfSwitchingWithPartnersPokemon(battleParty, battleParty->context->selectedPartyIndex) == TRUE) {
        String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_CantSwitchWithPartnersPokemon);

        int trainerSlot = BattleSystem_GetPartner(battleParty->context->battleSys, battleParty->context->battler);
        StringTemplate_SetTrainerNameBattle(battleParty->stringTemplate, 0, BattleSystem_GetTrainer(battleParty->context->battleSys, trainerSlot));
        StringTemplate_Format(battleParty->stringTemplate, battleParty->string, string);
        String_Free(string);
        return FALSE;
    }

    if (pokemon->curHP == 0) {
        String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_CantSwitchWithFaintedPokemon);
        StringTemplate_SetNickname(battleParty->stringTemplate, 0, Pokemon_GetBoxPokemon(pokemon->mon));
        StringTemplate_Format(battleParty->stringTemplate, battleParty->string, string);
        String_Free(string);
        return FALSE;
    }

    if (battleParty->context->pokemonPartySlots[battleParty->context->selectedPartyIndex] == battleParty->context->playerPokemonPartySlot || battleParty->context->pokemonPartySlots[battleParty->context->selectedPartyIndex] == battleParty->context->partnerPokemonPartySlot) {
        String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_CantSwitchWithPokemonAlreadyInBattle);
        StringTemplate_SetNickname(battleParty->stringTemplate, 0, Pokemon_GetBoxPokemon(pokemon->mon));
        StringTemplate_Format(battleParty->stringTemplate, battleParty->string, string);
        String_Free(string);
        return FALSE;
    }

    if (CheckSelectedPokemonIsEgg(battleParty) == TRUE) {
        MessageLoader_GetString(battleParty->messageLoader, BattleParty_Text_CantSwitchWithEgg, battleParty->string);
        return FALSE;
    }

    if (battleParty->context->doubleBattleFirstSelectedPartySlot != NO_SELECTION_PARTY_SLOT && battleParty->context->pokemonPartySlots[battleParty->context->selectedPartyIndex] == battleParty->context->doubleBattleFirstSelectedPartySlot) {
        pokemon = &battleParty->partyPokemon[battleParty->context->selectedPartyIndex];
        String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_CantSwitchWithAlreadySelectedPokemon);

        StringTemplate_SetNickname(battleParty->stringTemplate, 0, Pokemon_GetBoxPokemon(pokemon->mon));
        StringTemplate_Format(battleParty->stringTemplate, battleParty->string, string);
        String_Free(string);
        return FALSE;
    }

    if (battleParty->context->moveToLearn != MOVE_NONE) {
        pokemon = &battleParty->partyPokemon[battleParty->partySlotLearningMove];
        String *string = MessageLoader_GetNewString(battleParty->messageLoader, BattleParty_Text_CantSwitchPokemon);

        StringTemplate_SetNickname(battleParty->stringTemplate, 0, Pokemon_GetBoxPokemon(pokemon->mon));
        StringTemplate_Format(battleParty->stringTemplate, battleParty->string, string);
        String_Free(string);
        return FALSE;
    }

    return TRUE;
}

u8 CheckSelectedPokemonIsEgg(BattleParty *battleParty)
{
    return battleParty->partyPokemon[battleParty->context->selectedPartyIndex].isEgg != FALSE;
}

BOOL BattlePartyTask_CheckIfPartnerBattle(BattleParty *battleParty)
{
    u32 battleType = BattleSystem_GetBattleType(battleParty->context->battleSys);

    if (battleType != BATTLE_TYPE_AI_PARTNER
        && battleType != (BATTLE_TYPE_TRAINER_DOUBLES | BATTLE_TYPE_2vs2 | BATTLE_TYPE_AI)
        && battleType & (BATTLE_TYPE_DOUBLES | BATTLE_TYPE_TAG)) {
        return TRUE;
    }

    return FALSE;
}

BOOL BattlePartyTask_CheckIf2V2Battle(BattleParty *battleParty)
{
    u32 battleType = BattleSystem_GetBattleType(battleParty->context->battleSys);

    if (battleType != BATTLE_TYPE_AI_PARTNER
        && battleType != (BATTLE_TYPE_TRAINER_DOUBLES | BATTLE_TYPE_2vs2 | BATTLE_TYPE_AI)
        && battleType & BATTLE_TYPE_2vs2) {
        return TRUE;
    }

    return FALSE;
}

BOOL BattlePartyTask_CheckIfSwitchingWithPartnersPokemon(BattleParty *battleParty, u8 partySlot)
{
    if (BattlePartyTask_CheckIf2V2Battle(battleParty) == TRUE) {
        if (battleParty->battlerSlot == BATTLER_TYPE_PLAYER_SIDE_SLOT_1) {
            if ((partySlot & 1) != 0) {
                return TRUE;
            }
        } else {
            if ((partySlot & 1) == 0) {
                return TRUE;
            }
        }
    }

    return FALSE;
}

BOOL CheckSelectedMoveIsHM(BattleParty *battleParty)
{
    u16 move;

    if (battleParty->context->selectedMoveSlot == MOVE_TO_LEARN_SLOT) {
        move = battleParty->context->moveToLearn;
    } else {
        move = battleParty->partyPokemon[battleParty->context->selectedPartyIndex].moves[battleParty->context->selectedMoveSlot].move;
    }

    return Item_IsHMMove(move);
}

void ClearMoveStats(BattleParty *battleParty)
{
    ManagedSprite_SetDrawFlag(battleParty->sprites[26], FALSE);
    Window_ClearAndScheduleCopyToVRAM(&battleParty->windows[10]);
    Window_ClearAndScheduleCopyToVRAM(&battleParty->windows[6]);
    Window_ClearAndScheduleCopyToVRAM(&battleParty->windows[7]);
}

void ClearMoveContestStats(BattleParty *battleParty)
{
    DrawEmptyAppealPts(battleParty);
    Bg_ScheduleTilemapTransfer(battleParty->background, BG_LAYER_SUB_3);
}

void UseBagItem(BattleSystem *battleSys, u16 item, u16 category, enum HeapID heapID)
{
    if (item != ITEM_BLUE_FLUTE && item != ITEM_RED_FLUTE && item != ITEM_YELLOW_FLUTE) {
        Bag_TryRemoveItem(BattleSystem_GetBag(battleSys), item, 1, heapID);
    }

    Bag_SetLastBattleItemUsed(BattleSystem_GetBagCursor(battleSys), item, category);
}
