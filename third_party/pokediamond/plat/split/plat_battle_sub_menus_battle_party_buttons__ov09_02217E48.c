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

static void LoadButtonData(u16 *buttonData, u16 *screenData, u8 xOffset, u8 yOffset, u8 width, u8 height);
static u8 CheckMultipleSelectablePokemon(BattleParty *battleParty);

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

void RetrieveButtonData(BattleParty *battleParty, u16 *buttonData, u8 button, enum BattleSubMenuButtonState buttonState, u8 isAltButton)
{
    u16 *rawButtonData = RetrieveRawButtonData(battleParty, button, buttonState, isAltButton);
    u8 width = sButtonDimensions[button].width;
    u8 height = sButtonDimensions[button].height;

    memcpy(buttonData, rawButtonData, width * height * 2);

    switch (button) {
    case BUTTON_POKEMON_PARTY_SCREEN_POKEMON_1:
    case BUTTON_POKEMON_PARTY_SCREEN_POKEMON_2:
    case BUTTON_POKEMON_PARTY_SCREEN_POKEMON_3:
    case BUTTON_POKEMON_PARTY_SCREEN_POKEMON_4:
    case BUTTON_POKEMON_PARTY_SCREEN_POKEMON_5:
    case BUTTON_POKEMON_PARTY_SCREEN_POKEMON_6:
        if (battleParty->partyPokemon[button].species == SPECIES_NONE) {
            break;
        }

        if (battleParty->partyPokemon[button].isEgg != FALSE) {
            u16 replacementButtonData[2];

            replacementButtonData[0] = buttonData[2 * width + 5];
            replacementButtonData[1] = buttonData[3 * width + 5];

            for (u8 i = 0; i < 2; i++) {
                for (u8 l = 0; l < 9; l++) {
                    buttonData[(2 + i) * width + 6 + l] = replacementButtonData[i];
                }
            }
        } else {
            if (battleParty->partyPokemon[button].curHP == 0) {
                for (u8 i = 0; i < width * height; i++) {
                    buttonData[i] = (buttonData[i] & 0xfff) | (2 << 12);
                }
            } else if (BattlePartyTask_CheckIfSwitchingWithPartnersPokemon(battleParty, button - 0) == TRUE) {
                for (u8 i = 0; i < width * height; i++) {
                    buttonData[i] = (buttonData[i] & 0xfff) | (1 << 12);
                }
            }
        }
        break;
    case BUTTON_LEARN_MOVE_SCREEN_MOVE_TO_LEARN:
        for (u8 i = 0; i < width * height; i++) {
            buttonData[i] = (buttonData[i] & 0xfff) | (10 << 12);
        }
        break;
    }
}

void DrawButton(BattleParty *battleParty, u8 button, u8 buttonState, u8 isAltButton)
{
    u16 *buttonData = Heap_Alloc(battleParty->context->heapID, sButtonDimensions[button].width * sButtonDimensions[button].height * sizeof(u16));

    RetrieveButtonData(battleParty, buttonData, button, buttonState, isAltButton);

    Bg_LoadToTilemapRect(battleParty->background, BG_LAYER_SUB_2, buttonData, sButtonDimensions[button].xCoord, sButtonDimensions[button].yCoord, sButtonDimensions[button].width, sButtonDimensions[button].height);
    Bg_ScheduleTilemapTransfer(battleParty->background, BG_LAYER_SUB_2);
    Heap_Free(buttonData);
}

void UpdateWindowScroll(BattleParty *battleParty, u8 button, enum BattleSubMenuButtonState buttonState);

void UpdateSpritePositions(BattleParty *battleParty, enum Button button, enum BattleSubMenuButtonState buttonState);

void BattlePartyButtons_PressButton(BattleParty *battleParty, u8 button);

void BattlePartyButtons_Tick(BattleParty *battleParty);

void BattlePartyButtons_InitializeButtons(BattleParty *battleParty, enum BattlePartyScreen screen);

void BattlePartyButtons_LoadScreenPaletteData(BattleParty *battleParty, enum BattlePartyScreen screen);

u8 CheckMultipleSelectablePokemon(BattleParty *battleParty);

void BattlePartyButtons_DrawSelectedPartyPokemonButton(BattleParty *battleParty);
