#include "battle_sub_menus/battle_party_buttons.h"

#include "generated/species.h"

#include "battle_sub_menus/battle_party.h"
#include "battle_sub_menus/battle_party_sprites.h"
#include "battle_sub_menus/battle_party_text.h"
#include "battle_sub_menus/battle_sub_menu_buttons_defs.h"

#include "bg_window.h"
#include "heap.h"
#include "palette.h"
#include "sprite_system.h"

#define ALT_PARTY_POKEMON_BUTTON_DATA_X_OFFSET        16
#define SUMMARY_CHECK_MOVES_BUTTON_DATA_Y_OFFSET      39
#define PREV_POKEMON_BUTTON_DATA_Y_OFFSET             49
#define NEXT_POKEMON_BUTTON_DATA_Y_OFFSET             54
#define CANCEL_BUTTON_DATA_X_OFFSET                   26
#define CANCEL_BUTTON_DATA_Y_OFFSET                   24
#define LEARN_MOVE_CONFIRM_BUTTON_DATA_Y_OFFSET       24
#define CONTEST_STATS_BUTTON_DATA_X_OFFSET            20
#define CONTEST_STATS_BUTTON_DATA_Y_OFFSET            49
#define MOVE_SUMMARY_SCREEN_MOVE_BUTTON_DATA_Y_OFFSET 59
#define MOVE_BUTTON_DATA_Y_OFFSET                     51

#define POKEMON_PARTY_MENU_SPRITE_Y_POSITION_PRESSING -3
#define POKEMON_PARTY_MENU_SPRITE_Y_POSITION_PRESSED  1

#define POKEMON_PARTY_MENU_WINDOW_SCROLL_PRESSING 3
#define POKEMON_PARTY_MENU_WINDOW_SCROLL_PRESSED  1

enum Button {
    BUTTON_POKEMON_PARTY_SCREEN_POKEMON_1 = BATTLE_POKEMON_PARTY_SCREEN_BUTTON_POKEMON_1,
    BUTTON_POKEMON_PARTY_SCREEN_POKEMON_2 = BATTLE_POKEMON_PARTY_SCREEN_BUTTON_POKEMON_2,
    BUTTON_POKEMON_PARTY_SCREEN_POKEMON_3 = BATTLE_POKEMON_PARTY_SCREEN_BUTTON_POKEMON_3,
    BUTTON_POKEMON_PARTY_SCREEN_POKEMON_4 = BATTLE_POKEMON_PARTY_SCREEN_BUTTON_POKEMON_4,
    BUTTON_POKEMON_PARTY_SCREEN_POKEMON_5 = BATTLE_POKEMON_PARTY_SCREEN_BUTTON_POKEMON_5,
    BUTTON_POKEMON_PARTY_SCREEN_POKEMON_6 = BATTLE_POKEMON_PARTY_SCREEN_BUTTON_POKEMON_6,
    BUTTON_CANCEL = BATTLE_PARTY_CANCEL_BUTTON_OFFSET,
    BUTTON_SELECT_POKEMON_SCREEN_SHIFT = BATTLE_SELECT_POKEMON_SCREEN_BUTTON_OFFSET + BATTLE_POKEMON_SELECT_POKEMON_SCREEN_BUTTON_SHIFT,
    BUTTON_SELECT_POKEMON_SCREEN_SUMMARY = BATTLE_PARTY_SUMMARY_BUTTON_OFFSET,
    BUTTON_POKEMON_MOVES_SCREEN_SUMMARY,
    BUTTON_SELECT_POKEMON_SCREEN_CHECK_MOVES = BATTLE_PARTY_CHECK_MOVES_BUTTON_OFFSET,
    BUTTON_POKEMON_SUMMARY_SCREEN_CHECK_MOVES,
    BUTTON_PREV_POKEMON = BATTLE_POKEMON_PREV_NEXT_BUTTON_OFFSET,
    BUTTON_NEXT_POKEMON,
    BUTTON_POKEMON_MOVES_SCREEN_MOVE_1 = BATTLE_POKEMON_MOVES_SCREEN_BUTTON_OFFSET + BATTLE_POKEMON_MOVES_SCREEN_BUTTON_MOVE_1,
    BUTTON_POKEMON_MOVES_SCREEN_MOVE_2 = BATTLE_POKEMON_MOVES_SCREEN_BUTTON_OFFSET + BATTLE_POKEMON_MOVES_SCREEN_BUTTON_MOVE_2,
    BUTTON_POKEMON_MOVES_SCREEN_MOVE_3 = BATTLE_POKEMON_MOVES_SCREEN_BUTTON_OFFSET + BATTLE_POKEMON_MOVES_SCREEN_BUTTON_MOVE_3,
    BUTTON_POKEMON_MOVES_SCREEN_MOVE_4 = BATTLE_POKEMON_MOVES_SCREEN_BUTTON_OFFSET + BATTLE_POKEMON_MOVES_SCREEN_BUTTON_MOVE_4,
    BUTTON_CONTEST_STATS = BATTLE_PARTY_CONTEST_STATS_BUTTON_OFFSET,
    BUTTON_RESTORE_MOVE_PP_SCREEN_MOVE_1 = BATTLE_RESTORE_MOVE_PP_SCREEN_BUTTON_OFFSET + BATTLE_RESTORE_MOVE_PP_SCREEN_BUTTON_MOVE_1,
    BUTTON_RESTORE_MOVE_PP_SCREEN_MOVE_2 = BATTLE_RESTORE_MOVE_PP_SCREEN_BUTTON_OFFSET + BATTLE_RESTORE_MOVE_PP_SCREEN_BUTTON_MOVE_2,
    BUTTON_RESTORE_MOVE_PP_SCREEN_MOVE_3 = BATTLE_RESTORE_MOVE_PP_SCREEN_BUTTON_OFFSET + BATTLE_RESTORE_MOVE_PP_SCREEN_BUTTON_MOVE_3,
    BUTTON_RESTORE_MOVE_PP_SCREEN_MOVE_4 = BATTLE_RESTORE_MOVE_PP_SCREEN_BUTTON_OFFSET + BATTLE_RESTORE_MOVE_PP_SCREEN_BUTTON_MOVE_4,
    BUTTON_LEARN_MOVE_SCREEN_MOVE_1 = BATTLE_LEARN_MOVE_SCREEN_BUTTON_OFFSET + BATTLE_LEARN_MOVE_SCREEN_BUTTON_MOVE_1,
    BUTTON_LEARN_MOVE_SCREEN_MOVE_2 = BATTLE_LEARN_MOVE_SCREEN_BUTTON_OFFSET + BATTLE_LEARN_MOVE_SCREEN_BUTTON_MOVE_2,
    BUTTON_LEARN_MOVE_SCREEN_MOVE_3 = BATTLE_LEARN_MOVE_SCREEN_BUTTON_OFFSET + BATTLE_LEARN_MOVE_SCREEN_BUTTON_MOVE_3,
    BUTTON_LEARN_MOVE_SCREEN_MOVE_4 = BATTLE_LEARN_MOVE_SCREEN_BUTTON_OFFSET + BATTLE_LEARN_MOVE_SCREEN_BUTTON_MOVE_4,
    BUTTON_LEARN_MOVE_SCREEN_MOVE_TO_LEARN = BATTLE_LEARN_MOVE_SCREEN_BUTTON_OFFSET + BATTLE_LEARN_MOVE_SCREEN_BUTTON_MOVE_TO_LEARN,
    BUTTON_CONFIRM_LEARN_MOVE_SCREEN_CONFIRM = BATTLE_CONFIRM_LEARN_MOVE_SCREEN_BUTTON_OFFSET,
    BUTTON_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_CONFIRM,
    BUTTON_MOVE_SUMMARY_SCREEN_MOVE_1 = BATTLE_MOVE_SUMMARY_SCREEN_BUTTON_OFFSET + BATTLE_MOVE_SUMMARY_SCREEN_BUTTON_MOVE_1,
    BUTTON_MOVE_SUMMARY_SCREEN_MOVE_2 = BATTLE_MOVE_SUMMARY_SCREEN_BUTTON_OFFSET + BATTLE_MOVE_SUMMARY_SCREEN_BUTTON_MOVE_2,
    BUTTON_MOVE_SUMMARY_SCREEN_MOVE_3 = BATTLE_MOVE_SUMMARY_SCREEN_BUTTON_OFFSET + BATTLE_MOVE_SUMMARY_SCREEN_BUTTON_MOVE_3,
    BUTTON_MOVE_SUMMARY_SCREEN_MOVE_4 = BATTLE_MOVE_SUMMARY_SCREEN_BUTTON_OFFSET + BATTLE_MOVE_SUMMARY_SCREEN_BUTTON_MOVE_4,
};

void LoadButtonData(u16 *buttonData, u16 *screenData, u8 xOffset, u8 yOffset, u8 width, u8 height);
u8 CheckMultipleSelectablePokemon(BattleParty *battleParty);

extern const BattleSubMenuButtonDimensions sButtonDimensions[];

extern const u8 sPartyPokemon1ButtonWindows[2];

extern const u8 sPartyPokemon2ButtonWindows[2];

extern const u8 sPartyPokemon3ButtonWindows[2];

extern const u8 sPartyPokemon4ButtonWindows[2];

extern const u8 sPartyPokemon5ButtonWindows[2];

extern const u8 sPartyPokemon6ButtonWindows[2];

extern const u8 sShiftPokemonButtonWindows[3];

extern const u8 sSelectPokemonScreenSummaryButtonWindows[2];

extern const u8 sSelectPokemonScreenCheckMovesButtonWindows[2];

extern const u8 sPokemonSummaryScreenCheckMovesButtonWindows[2];

extern const u8 sPokemonMovesScreenSummaryButtonWindows[2];

extern const u8 sPokemonMovesScreenMove1ButtonWindows[3];

extern const u8 sPokemonMovesScreenMove2ButtonWindows[3];

extern const u8 sPokemonMovesScreenMove3ButtonWindows[3];

extern const u8 sPokemonMovesScreenMove4ButtonWindows[3];

extern const u8 sRestoreMovePPScreenMove1ButtonWindows[2];

extern const u8 sRestoreMovePPScreenMove2ButtonWindows[2];

extern const u8 sRestoreMovePPScreenMove3ButtonWindows[2];

extern const u8 sRestoreMovePPScreenMove4ButtonWindows[2];

extern const u8 sLearnMoveScreenMove1ButtonWindows[2];

extern const u8 sLearnMoveScreenMove2ButtonWindows[2];

extern const u8 sLearnMoveScreenMove3ButtonWindows[2];

extern const u8 sLearnMoveScreenMove4ButtonWindows[2];

extern const u8 sLearnMoveScreenMoveToLearnButtonWindows[2];

extern const u8 sLearnMoveConfirmButtonWindows[2];

extern const u8 sLearnMoveContestStatsConfirmButtonWindows[2];

extern const u8 *const sScrollableWindows[];

extern const s16 sPartyPokemonSpriteYPositions[];

extern const s16 sSelectedPokemonSpriteYPositions[];

extern const u8 sPartyPokemonWindowScrollDistances[];

extern const u8 sWindowScrollDistances[];

void BattlePartyButtons_InitializeButtonData(BattleParty *battleParty, u16 *screenData);

void BattlePartyButtons_InitializeAdditionalButtonData(BattleParty *battleParty, u16 *screenData);

void LoadButtonData(u16 *buttonData, u16 *screenData, u8 xOffset, u8 yOffset, u8 width, u8 height);

u16 *RetrieveRawButtonData(BattleParty *battleParty, u8 button, enum BattleSubMenuButtonState buttonState, BOOL isAltButton);

void RetrieveButtonData(BattleParty *battleParty, u16 *buttonData, u8 button, enum BattleSubMenuButtonState buttonState, u8 isAltButton);

void DrawButton(BattleParty *battleParty, u8 button, u8 buttonState, u8 isAltButton);

void UpdateWindowScroll(BattleParty *battleParty, u8 button, enum BattleSubMenuButtonState buttonState)
{
    const u8 *windowsToScroll = sScrollableWindows[button];
    u8 scrollDirection, scrollDistance;

    if (windowsToScroll == NULL) {
        return;
    }

    if (button >= BUTTON_POKEMON_PARTY_SCREEN_POKEMON_1 && button <= BUTTON_POKEMON_PARTY_SCREEN_POKEMON_6) {
        scrollDistance = sPartyPokemonWindowScrollDistances[buttonState];
    } else {
        scrollDistance = sWindowScrollDistances[buttonState];
    }

    switch (buttonState) {
    case BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED:
        scrollDirection = SCROLL_DIRECTION_DOWN;
        break;
    case BATTLE_SUB_MENU_BUTTON_STATE_PRESSING:
        scrollDirection = SCROLL_DIRECTION_UP;
        break;
    case BATTLE_SUB_MENU_BUTTON_STATE_PRESSED:
        scrollDirection = SCROLL_DIRECTION_DOWN;
        break;
    }

    if (button >= BUTTON_POKEMON_MOVES_SCREEN_MOVE_1 && button <= BUTTON_POKEMON_MOVES_SCREEN_MOVE_4) {
        Window_Scroll(&battleParty->windows[windowsToScroll[battleParty->useAltSummaryWindows]], scrollDirection, scrollDistance, 0);
        Window_ScheduleCopyToVRAM(&battleParty->windows[windowsToScroll[battleParty->useAltSummaryWindows]]);
    } else {
        for (u16 i = 0; i < BATTLE_SUB_MENU_MAX_SCROLLABLE_WINDOWS; i++) {
            if (windowsToScroll[i] == BATTLE_SUB_MENU_WINDOWS_ARRAY_TERMINATOR) {
                break;
            }

            Window_Scroll(&battleParty->windows[windowsToScroll[i]], scrollDirection, scrollDistance, 0);
            Window_ScheduleCopyToVRAM(&battleParty->windows[windowsToScroll[i]]);
        }
    }
}

void UpdateSpritePositions(BattleParty *battleParty, enum Button button, enum BattleSubMenuButtonState buttonState)
{
    switch (button) {
    case BUTTON_POKEMON_PARTY_SCREEN_POKEMON_1:
    case BUTTON_POKEMON_PARTY_SCREEN_POKEMON_2:
    case BUTTON_POKEMON_PARTY_SCREEN_POKEMON_3:
    case BUTTON_POKEMON_PARTY_SCREEN_POKEMON_4:
    case BUTTON_POKEMON_PARTY_SCREEN_POKEMON_5:
    case BUTTON_POKEMON_PARTY_SCREEN_POKEMON_6:
        ManagedSprite_OffsetPositionXY(battleParty->sprites[PARTY_POKEMON_SUMMARY_STATUSES_SPRITES_OFFSET + button], 0, sPartyPokemonSpriteYPositions[buttonState]);
        ManagedSprite_OffsetPositionXY(battleParty->sprites[PARTY_POKEMON_HELD_ITEMS_SPRITES_OFFSET + button], 0, sPartyPokemonSpriteYPositions[buttonState]);
        ManagedSprite_OffsetPositionXY(battleParty->sprites[PARTY_POKEMON_SPRITES_OFFSET + button], 0, sPartyPokemonSpriteYPositions[buttonState]);
        break;
    case BUTTON_SELECT_POKEMON_SCREEN_SHIFT:
        ManagedSprite_OffsetPositionXY(battleParty->sprites[PARTY_POKEMON_HELD_ITEMS_SPRITES_OFFSET + battleParty->context->selectedPartyIndex], 0, sSelectedPokemonSpriteYPositions[buttonState]);
        ManagedSprite_OffsetPositionXY(battleParty->sprites[PARTY_POKEMON_SPRITES_OFFSET + battleParty->context->selectedPartyIndex], 0, sSelectedPokemonSpriteYPositions[buttonState]);
        break;
    case BUTTON_POKEMON_MOVES_SCREEN_MOVE_1:
    case BUTTON_POKEMON_MOVES_SCREEN_MOVE_2:
    case BUTTON_POKEMON_MOVES_SCREEN_MOVE_3:
    case BUTTON_POKEMON_MOVES_SCREEN_MOVE_4:
        ManagedSprite_OffsetPositionXY(battleParty->sprites[MOVE_TYPES_SPRITES_OFFSET + (button - BUTTON_POKEMON_MOVES_SCREEN_MOVE_1)], 0, sSelectedPokemonSpriteYPositions[buttonState]);
        break;
    case BUTTON_RESTORE_MOVE_PP_SCREEN_MOVE_1:
    case BUTTON_RESTORE_MOVE_PP_SCREEN_MOVE_2:
    case BUTTON_RESTORE_MOVE_PP_SCREEN_MOVE_3:
    case BUTTON_RESTORE_MOVE_PP_SCREEN_MOVE_4:
        ManagedSprite_OffsetPositionXY(battleParty->sprites[MOVE_TYPES_SPRITES_OFFSET + (button - BUTTON_RESTORE_MOVE_PP_SCREEN_MOVE_1)], 0, sSelectedPokemonSpriteYPositions[buttonState]);
        break;
    case BUTTON_LEARN_MOVE_SCREEN_MOVE_1:
    case BUTTON_LEARN_MOVE_SCREEN_MOVE_2:
    case BUTTON_LEARN_MOVE_SCREEN_MOVE_3:
    case BUTTON_LEARN_MOVE_SCREEN_MOVE_4:
    case BUTTON_LEARN_MOVE_SCREEN_MOVE_TO_LEARN:
        ManagedSprite_OffsetPositionXY(battleParty->sprites[MOVE_TYPES_SPRITES_OFFSET + (button - BUTTON_LEARN_MOVE_SCREEN_MOVE_1)], 0, sSelectedPokemonSpriteYPositions[buttonState]);
        break;
    }
}

void BattlePartyButtons_PressButton(BattleParty *battleParty, u8 button)
{
    battleParty->useAltButtons = FALSE;

    if (button >= BUTTON_POKEMON_PARTY_SCREEN_POKEMON_1 && button <= BUTTON_POKEMON_PARTY_SCREEN_POKEMON_6) {
        if (BattlePartyTask_CheckCanPartySlotBeSelected(battleParty, button) == PARTY_SLOT_SELECTABLE_NOT_IN_BATTLE) {
            battleParty->useAltButtons = TRUE;
        }
    }

    battleParty->pressedButtonState = BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED;
    battleParty->unused1 = 0;
    battleParty->pressedButton = button;
    battleParty->isAButtonPressed = TRUE;
}

void BattlePartyButtons_Tick(BattleParty *battleParty)
{
    if (battleParty->isAButtonPressed == FALSE) {
        return;
    }

    switch (battleParty->pressedButtonState) {
    case BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED:
        DrawButton(battleParty, battleParty->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_PRESSING, battleParty->useAltButtons);
        UpdateWindowScroll(battleParty, battleParty->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_PRESSING);
        UpdateSpritePositions(battleParty, battleParty->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_PRESSING);
        battleParty->unused1 = 0;
        battleParty->pressedButtonState = BATTLE_SUB_MENU_BUTTON_STATE_PRESSING;
        break;
    case BATTLE_SUB_MENU_BUTTON_STATE_PRESSING:
        DrawButton(battleParty, battleParty->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_PRESSED, battleParty->useAltButtons);
        UpdateWindowScroll(battleParty, battleParty->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_PRESSED);
        UpdateSpritePositions(battleParty, battleParty->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_PRESSED);
        battleParty->unused1 = 0;
        battleParty->pressedButtonState = BATTLE_SUB_MENU_BUTTON_STATE_PRESSED;
        break;
    case BATTLE_SUB_MENU_BUTTON_STATE_PRESSED:
        DrawButton(battleParty, battleParty->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, battleParty->useAltButtons);
        UpdateWindowScroll(battleParty, battleParty->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED);
        UpdateSpritePositions(battleParty, battleParty->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED);
        battleParty->unused1 = 0;
        battleParty->isAButtonPressed = FALSE;
        break;
    }
}

void BattlePartyButtons_InitializeButtons(BattleParty *battleParty, enum BattlePartyScreen screen)
{
    switch (screen) {
    case BATTLE_PARTY_SCREEN_POKEMON_PARTY:
        for (u16 i = 0; i < MAX_PARTY_SIZE; i++) {
            u16 partySlotSelectable = BattlePartyTask_CheckCanPartySlotBeSelected(battleParty, i);

            if (partySlotSelectable == FALSE) {
                DrawButton(battleParty, i, BATTLE_SUB_MENU_BUTTON_STATE_DISABLED, TRUE);
            } else if (partySlotSelectable == PARTY_SLOT_SELECTABLE_IN_BATTLE) {
                DrawButton(battleParty, i, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
            } else if (partySlotSelectable == PARTY_SLOT_SELECTABLE_NOT_IN_BATTLE) {
                DrawButton(battleParty, i, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, TRUE);
            }
        }

        if (battleParty->context->battlePartyMode == BATTLE_PARTY_MODE_SELECT_POKEMON_NO_CANCEL) {
            DrawButton(battleParty, BUTTON_CANCEL, BATTLE_SUB_MENU_BUTTON_STATE_DISABLED, FALSE);
        } else {
            DrawButton(battleParty, BUTTON_CANCEL, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        }
        break;
    case BATTLE_PARTY_SCREEN_SELECT_POKEMON:
        DrawButton(battleParty, BUTTON_CANCEL, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        DrawButton(battleParty, BUTTON_SELECT_POKEMON_SCREEN_SHIFT, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);

        if (battleParty->partyPokemon[battleParty->context->selectedPartyIndex].isEgg != FALSE) {
            DrawButton(battleParty, BUTTON_SELECT_POKEMON_SCREEN_SUMMARY, BATTLE_SUB_MENU_BUTTON_STATE_DISABLED, FALSE);
            DrawButton(battleParty, BUTTON_SELECT_POKEMON_SCREEN_CHECK_MOVES, BATTLE_SUB_MENU_BUTTON_STATE_DISABLED, FALSE);
        } else {
            DrawButton(battleParty, BUTTON_SELECT_POKEMON_SCREEN_SUMMARY, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
            DrawButton(battleParty, BUTTON_SELECT_POKEMON_SCREEN_CHECK_MOVES, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        }
        break;
    case BATTLE_PARTY_SCREEN_POKEMON_SUMMARY:
        if (CheckMultipleSelectablePokemon(battleParty) == TRUE) {
            DrawButton(battleParty, BUTTON_PREV_POKEMON, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
            DrawButton(battleParty, BUTTON_NEXT_POKEMON, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        } else {
            DrawButton(battleParty, BUTTON_PREV_POKEMON, BATTLE_SUB_MENU_BUTTON_STATE_DISABLED, FALSE);
            DrawButton(battleParty, BUTTON_NEXT_POKEMON, BATTLE_SUB_MENU_BUTTON_STATE_DISABLED, FALSE);
        }

        DrawButton(battleParty, BUTTON_POKEMON_SUMMARY_SCREEN_CHECK_MOVES, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        DrawButton(battleParty, BUTTON_CANCEL, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        break;
    case BATTLE_PARTY_SCREEN_POKEMON_MOVES:
        if (CheckMultipleSelectablePokemon(battleParty) == TRUE) {
            DrawButton(battleParty, BUTTON_PREV_POKEMON, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
            DrawButton(battleParty, BUTTON_NEXT_POKEMON, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        } else {
            DrawButton(battleParty, BUTTON_PREV_POKEMON, BATTLE_SUB_MENU_BUTTON_STATE_DISABLED, FALSE);
            DrawButton(battleParty, BUTTON_NEXT_POKEMON, BATTLE_SUB_MENU_BUTTON_STATE_DISABLED, FALSE);
        }

        for (u16 i = 0; i < LEARNED_MOVES_MAX; i++) {
            if (battleParty->partyPokemon[battleParty->context->selectedPartyIndex].moves[i].move != MOVE_NONE) {
                DrawButton(battleParty, BUTTON_POKEMON_MOVES_SCREEN_MOVE_1 + i, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
            } else {
                DrawButton(battleParty, BUTTON_POKEMON_MOVES_SCREEN_MOVE_1 + i, BATTLE_SUB_MENU_BUTTON_STATE_DISABLED, FALSE);
            }
        }

        DrawButton(battleParty, BUTTON_POKEMON_MOVES_SCREEN_SUMMARY, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        DrawButton(battleParty, BUTTON_CANCEL, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        break;
    case BATTLE_PARTY_SCREEN_MOVE_SUMMARY:
        DrawButton(battleParty, BUTTON_CANCEL, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);

        for (u16 i = 0; i < LEARNED_MOVES_MAX; i++) {
            if (battleParty->context->selectedMoveSlot == i) {
                DrawButton(battleParty, BUTTON_MOVE_SUMMARY_SCREEN_MOVE_1 + i, BATTLE_SUB_MENU_BUTTON_STATE_PRESSED, FALSE);
            } else {
                DrawButton(battleParty, BUTTON_MOVE_SUMMARY_SCREEN_MOVE_1 + i, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
            }
        }
        break;
    case BATTLE_PARTY_SCREEN_RESTORE_MOVE_PP:
        for (u16 i = 0; i < LEARNED_MOVES_MAX; i++) {
            if (battleParty->partyPokemon[battleParty->context->selectedPartyIndex].moves[i].move != MOVE_NONE) {
                DrawButton(battleParty, BUTTON_RESTORE_MOVE_PP_SCREEN_MOVE_1 + i, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
            } else {
                DrawButton(battleParty, BUTTON_RESTORE_MOVE_PP_SCREEN_MOVE_1 + i, BATTLE_SUB_MENU_BUTTON_STATE_DISABLED, FALSE);
            }
        }

        DrawButton(battleParty, BUTTON_CANCEL, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        break;
    case BATTLE_PARTY_SCREEN_LEARN_MOVE:
    case BATTLE_PARTY_SCREEN_LEARN_MOVE_CONTEST_STATS:
        DrawButton(battleParty, BUTTON_LEARN_MOVE_SCREEN_MOVE_1, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        DrawButton(battleParty, BUTTON_LEARN_MOVE_SCREEN_MOVE_2, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        DrawButton(battleParty, BUTTON_LEARN_MOVE_SCREEN_MOVE_3, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        DrawButton(battleParty, BUTTON_LEARN_MOVE_SCREEN_MOVE_4, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        DrawButton(battleParty, BUTTON_LEARN_MOVE_SCREEN_MOVE_TO_LEARN, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        DrawButton(battleParty, BUTTON_CANCEL, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);

        if (battleParty->hasVisitedContestHall == TRUE) {
            DrawButton(battleParty, BUTTON_CONTEST_STATS, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        }
        break;
    case BATTLE_PARTY_SCREEN_CONFIRM_LEARN_MOVE:
        DrawButton(battleParty, BUTTON_CONFIRM_LEARN_MOVE_SCREEN_CONFIRM, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        DrawButton(battleParty, BUTTON_CANCEL, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);

        if (battleParty->hasVisitedContestHall == TRUE) {
            DrawButton(battleParty, BUTTON_CONTEST_STATS, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        }
        break;
    case BATTLE_PARTY_SCREEN_CONFIRM_LEARN_MOVE_CONTEST_STATS:
        DrawButton(battleParty, BUTTON_CONFIRM_LEARN_MOVE_CONTEST_STATS_SCREEN_CONFIRM, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        DrawButton(battleParty, BUTTON_CANCEL, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);

        if (battleParty->hasVisitedContestHall == TRUE) {
            DrawButton(battleParty, BUTTON_CONTEST_STATS, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
        }
        break;
    }
}

void BattlePartyButtons_LoadScreenPaletteData(BattleParty *battleParty, enum BattlePartyScreen screen)
{
    if (screen == BATTLE_PARTY_SCREEN_POKEMON_MOVES) {
        PaletteData_LoadBuffer(battleParty->palette, &battleParty->screenPaletteData[PALETTE_SIZE], PLTTBUF_SUB_BG, PLTT_DEST(12), PALETTE_SIZE_BYTES);
    } else {
        PaletteData_LoadBuffer(battleParty->palette, &battleParty->screenPaletteData[0], PLTTBUF_SUB_BG, PLTT_DEST(12), PALETTE_SIZE_BYTES);
    }
}

u8 CheckMultipleSelectablePokemon(BattleParty *battleParty)
{
    u16 i, numSelectablePartyPokemon = 0;

    for (i = 0; i < MAX_PARTY_SIZE; i++) {
        if (battleParty->partyPokemon[i].species != SPECIES_NONE && battleParty->partyPokemon[i].isEgg == FALSE) {
            numSelectablePartyPokemon++;
        }
    }

    if (numSelectablePartyPokemon >= 2) {
        return TRUE;
    }

    return FALSE;
}

void BattlePartyButtons_DrawSelectedPartyPokemonButton(BattleParty *battleParty)
{
    if (BattlePartyTask_CheckCanPartySlotBeSelected(battleParty, battleParty->context->selectedPartyIndex) == PARTY_SLOT_SELECTABLE_NOT_IN_BATTLE) {
        DrawButton(battleParty, battleParty->context->selectedPartyIndex, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, TRUE);
    } else {
        DrawButton(battleParty, battleParty->context->selectedPartyIndex, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, FALSE);
    }
}
