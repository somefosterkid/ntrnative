#include "battle_sub_menus/battle_bag_buttons.h"

#include "battle_sub_menus/battle_bag.h"
#include "battle_sub_menus/battle_bag_text.h"
#include "battle_sub_menus/battle_bag_utils.h"
#include "battle_sub_menus/battle_sub_menu_buttons_defs.h"

#include "bg_window.h"
#include "heap.h"
#include "sprite_system.h"

#define BATTLE_BAG_POCKET_MENU_SCREEN_ALT_BUTTON_OFFSET 17

#define USE_ITEM_BUTTON_DATA_Y_OFFSET              27
#define CANCEL_BUTTON_DATA_Y_OFFSET                57
#define POCKET_ITEM_BUTTON_DATA_X_OFFSET           16
#define POCKET_MENU_PREV_PAGE_BUTTON_DATA_Y_OFFSET 47
#define POCKET_MENU_NEXT_PAGE_BUTTON_DATA_Y_OFFSET 52
#define MENU_POCKET_ICON_DATA_X_OFFSET             20
#define MENU_POCKET_ICON_DATA_Y_OFFSET             47

enum Button {
    BUTTON_MENU_SCREEN_RECOVER_HP_POCKET = BATTLE_BAG_MENU_SCREEN_BUTTON_RECOVER_HP_POCKET,
    BUTTON_MENU_SCREEN_RECOVER_STATUS_POCKET = BATTLE_BAG_MENU_SCREEN_BUTTON_RECOVER_STATUS_POCKET,
    BUTTON_MENU_SCREEN_POKE_BALLS_POCKET = BATTLE_BAG_MENU_SCREEN_BUTTON_POKE_BALLS_POCKET,
    BUTTON_MENU_SCREEN_BATTLE_ITEMS_POCKET = BATTLE_BAG_MENU_SCREEN_BUTTON_BATTLE_ITEMS_POCKET,
    BUTTON_MENU_SCREEN_LAST_USED_ITEM = BATTLE_BAG_MENU_SCREEN_BUTTON_LAST_USED_ITEM,
    BUTTON_MENU_SCREEN_CANCEL = BATTLE_BAG_MENU_SCREEN_BUTTON_CANCEL,
    BUTTON_POCKET_MENU_SCREEN_ITEM_1 = BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_1,
    BUTTON_POCKET_MENU_SCREEN_ITEM_2 = BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_2,
    BUTTON_POCKET_MENU_SCREEN_ITEM_3 = BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_3,
    BUTTON_POCKET_MENU_SCREEN_ITEM_4 = BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_4,
    BUTTON_POCKET_MENU_SCREEN_ITEM_5 = BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_5,
    BUTTON_POCKET_MENU_SCREEN_ITEM_6 = BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_6,
    BUTTON_POCKET_MENU_SCREEN_PREV_PAGE = BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_PREV_PAGE,
    BUTTON_POCKET_MENU_SCREEN_NEXT_PAGE = BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_NEXT_PAGE,
    BUTTON_POCKET_MENU_SCREEN_CANCEL = BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_CANCEL,
    BUTTON_USE_ITEM_SCREEN_USE = BATTLE_BAG_USE_ITEM_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_USE_ITEM_SCREEN_BUTTON_USE,
    BUTTON_USE_ITEM_SCREEN_CANCEL = BATTLE_BAG_USE_ITEM_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_USE_ITEM_SCREEN_BUTTON_CANCEL,
    BUTTON_POCKET_MENU_SCREEN_ALT_ITEM_1 = BATTLE_BAG_POCKET_MENU_SCREEN_ALT_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_1,
    BUTTON_POCKET_MENU_SCREEN_ALT_ITEM_2 = BATTLE_BAG_POCKET_MENU_SCREEN_ALT_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_2,
    BUTTON_POCKET_MENU_SCREEN_ALT_ITEM_3 = BATTLE_BAG_POCKET_MENU_SCREEN_ALT_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_3,
    BUTTON_POCKET_MENU_SCREEN_ALT_ITEM_4 = BATTLE_BAG_POCKET_MENU_SCREEN_ALT_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_4,
    BUTTON_POCKET_MENU_SCREEN_ALT_ITEM_5 = BATTLE_BAG_POCKET_MENU_SCREEN_ALT_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_5,
    BUTTON_POCKET_MENU_SCREEN_ALT_ITEM_6 = BATTLE_BAG_POCKET_MENU_SCREEN_ALT_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_6,
};

void LoadButtonData(u16 *buttonData, u16 *screenData, u8 xOffset, u8 yOffset, u8 width, u8 height);

extern const BattleSubMenuButtonDimensions sButtonDimensions[];

extern const u8 sMenuRecoverHPPocketButtonWindows[2];

extern const u8 sMenuRecoverStatusPocketButtonWindows[2];

extern const u8 sMenuPokeBallsPocketButtonWindows[2];

extern const u8 sMenuBattleItemsPocketButtonWindows[2];

extern const u8 sMenuLastUsedItemButtonWindows[2];

extern const u8 sPocketMenuScreenItem1ButtonWindows[3];

extern const u8 sPocketMenuScreenItem2ButtonWindows[3];

extern const u8 sPocketMenuScreenItem3ButtonWindows[3];

extern const u8 sPocketMenuScreenItem4ButtonWindows[3];

extern const u8 sPocketMenuScreenItem5ButtonWindows[3];

extern const u8 sPocketMenuScreenItem6ButtonWindows[3];

extern const u8 sPocketMenuScreenAltItem1ButtonWindows[3];

extern const u8 sPocketMenuScreenAltItem2ButtonWindows[3];

extern const u8 sPocketMenuScreenAltItem3ButtonWindows[3];

extern const u8 sPocketMenuScreenAltItem4ButtonWindows[3];

extern const u8 sPocketMenuScreenAltItem5ButtonWindows[3];

extern const u8 sPocketMenuScreenAltItem6ButtonWindows[3];

extern const u8 sUseItemScreenUseButtonWindows[2];

extern const u8 *const sScrollableWindows[];

void BattleBagButtons_InitializeButtonData(BattleBag *battleBag, u16 *screenData);

void LoadButtonData(u16 *buttonData, u16 *screenData, u8 xOffset, u8 yOffset, u8 width, u8 height);

u16 *RetrieveRawButtonData(BattleBag *battleBag, enum Button button, enum BattleSubMenuButtonState buttonState);

u16 GetButtonColor(BattleBag *battleBag, enum Button button, enum BattleSubMenuButtonState buttonState, enum BattleBagScreen screen);

void AddIconDataToButtonData(BattleBag *battleBag, u16 *buttonData, enum Button button, enum BattleSubMenuButtonState buttonState);

void RetrieveButtonData(BattleBag *battleBag, u16 *buttonData, u8 button, u8 buttonState, u8 screen);

void DrawButton(BattleBag *battleBag, u8 button, u8 buttonState, u8 screen);

void UpdateWindowScroll(BattleBag *battleBag, u8 button, enum BattleSubMenuButtonState buttonState)
{
    const u8 *windowsToScroll;
    u8 scrollDirection, scrollDistance;

    if (button >= BUTTON_POCKET_MENU_SCREEN_ITEM_1 && button <= BUTTON_POCKET_MENU_SCREEN_ITEM_6 && battleBag->useAltPocketMenuWindows == FALSE) {
        windowsToScroll = sScrollableWindows[BATTLE_BAG_POCKET_MENU_SCREEN_ALT_BUTTON_OFFSET + button - BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET];
    } else {
        windowsToScroll = sScrollableWindows[button];
    }

    if (windowsToScroll == NULL) {
        return;
    }

    switch (buttonState) {
    case BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED:
    case BATTLE_SUB_MENU_BUTTON_STATE_PRESSED:
        scrollDirection = SCROLL_DIRECTION_DOWN;
        scrollDistance = BATTLE_SUB_MENU_WINDOW_SCROLL_DEFAULT;
        break;
    case BATTLE_SUB_MENU_BUTTON_STATE_PRESSING:
        scrollDirection = SCROLL_DIRECTION_UP;
        scrollDistance = BATTLE_SUB_MENU_WINDOW_SCROLL_PRESSING;
        break;
    }

    for (u16 i = 0; i < BATTLE_SUB_MENU_MAX_SCROLLABLE_WINDOWS; i++) {
        if (windowsToScroll[i] == BATTLE_SUB_MENU_WINDOWS_ARRAY_TERMINATOR) {
            break;
        }

        Window_Scroll(&battleBag->windows[windowsToScroll[i]], scrollDirection, scrollDistance, 0);
        Window_ScheduleCopyToVRAM(&battleBag->windows[windowsToScroll[i]]);
    }
}

void UpdateSpritePositions(BattleBag *battleBag, u8 button, enum BattleSubMenuButtonState buttonState)
{
    ManagedSprite *sprite;

    if (button >= BUTTON_POCKET_MENU_SCREEN_ITEM_1 && button <= BUTTON_POCKET_MENU_SCREEN_ITEM_6) {
        sprite = battleBag->sprites[button - BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET];
    } else if (button == BUTTON_MENU_SCREEN_LAST_USED_ITEM) {
        for (u8 i = 0; i < BATTLE_POCKET_ITEMS_PER_PAGE; i++) {
            sprite = battleBag->sprites[i];

            if (ManagedSprite_GetDrawFlag(sprite) != FALSE) {
                break;
            }
        }
    } else {
        return;
    }

    switch (buttonState) {
    case BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED:
    case BATTLE_SUB_MENU_BUTTON_STATE_PRESSED:
        ManagedSprite_OffsetPositionXY(sprite, 0, BATTLE_SUB_MENU_SPRITE_Y_POSITION_DEFAULT);
        break;
    case BATTLE_SUB_MENU_BUTTON_STATE_PRESSING:
        ManagedSprite_OffsetPositionXY(sprite, 0, BATTLE_SUB_MENU_SPRITE_Y_POSITION_PRESSING);
        break;
    }
}

void BattleBagButtons_PressButton(BattleBag *battleBag, u8 pressedButton, u8 unused)
{
    battleBag->pressedButtonState = BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED;
    battleBag->unused2 = 0;
    battleBag->pressedButton = pressedButton;
    battleBag->unused3 = unused;
    battleBag->isAButtonPressed = TRUE;
}

void BattleBagButtons_Tick(BattleBag *battleBag)
{
    if (battleBag->isAButtonPressed == FALSE) {
        return;
    }

    switch (battleBag->pressedButtonState) {
    case BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED:
        DrawButton(battleBag, battleBag->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_PRESSING, battleBag->currentScreen);
        UpdateWindowScroll(battleBag, battleBag->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_PRESSING);
        UpdateSpritePositions(battleBag, battleBag->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_PRESSING);
        battleBag->unused2 = 0;
        battleBag->pressedButtonState = BATTLE_SUB_MENU_BUTTON_STATE_PRESSING;
        break;
    case BATTLE_SUB_MENU_BUTTON_STATE_PRESSING:
        DrawButton(battleBag, battleBag->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_PRESSED, battleBag->currentScreen);
        UpdateWindowScroll(battleBag, battleBag->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_PRESSED);
        UpdateSpritePositions(battleBag, battleBag->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_PRESSED);
        battleBag->unused2 = 0;
        battleBag->pressedButtonState = BATTLE_SUB_MENU_BUTTON_STATE_PRESSED;
        break;
    case BATTLE_SUB_MENU_BUTTON_STATE_PRESSED:
        DrawButton(battleBag, battleBag->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, battleBag->currentScreen);
        UpdateWindowScroll(battleBag, battleBag->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED);
        UpdateSpritePositions(battleBag, battleBag->pressedButton, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED);
        battleBag->unused2 = 0;
        battleBag->pressedButtonState = BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED;
        battleBag->isAButtonPressed = FALSE;
        break;
    }
}

void BattleBagButtons_InitializeButtons(BattleBag *battleBag, u8 screen)
{
    switch (screen) {
    case BATTLE_BAG_SCREEN_MENU:
        DrawButton(battleBag, BUTTON_MENU_SCREEN_RECOVER_HP_POCKET, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, screen);
        DrawButton(battleBag, BUTTON_MENU_SCREEN_RECOVER_STATUS_POCKET, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, screen);
        DrawButton(battleBag, BUTTON_MENU_SCREEN_POKE_BALLS_POCKET, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, screen);
        DrawButton(battleBag, BUTTON_MENU_SCREEN_BATTLE_ITEMS_POCKET, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, screen);

        if (battleBag->context->lastUsedItem == ITEM_NONE) {
            DrawButton(battleBag, BUTTON_MENU_SCREEN_LAST_USED_ITEM, BATTLE_SUB_MENU_BUTTON_STATE_DISABLED, screen);
        } else {
            DrawButton(battleBag, BUTTON_MENU_SCREEN_LAST_USED_ITEM, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, screen);
        }

        DrawButton(battleBag, BUTTON_MENU_SCREEN_CANCEL, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, screen);
        break;
    case BATTLE_BAG_SCREEN_POCKET_MENU: {
        for (u32 i = 0; i < BATTLE_POCKET_ITEMS_PER_PAGE; i++) {
            if (BattleBag_GetItem(battleBag, i) == ITEM_NONE) {
                DrawButton(battleBag, BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET + i, BATTLE_SUB_MENU_BUTTON_STATE_DISABLED, screen);
            } else {
                DrawButton(battleBag, BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET + i, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, screen);
            }
        }
    }

        if (battleBag->numBattlePocketPages[battleBag->currentBattlePocket] == 0) {
            DrawButton(battleBag, BUTTON_POCKET_MENU_SCREEN_PREV_PAGE, BATTLE_SUB_MENU_BUTTON_STATE_DISABLED, screen);
            DrawButton(battleBag, BUTTON_POCKET_MENU_SCREEN_NEXT_PAGE, BATTLE_SUB_MENU_BUTTON_STATE_DISABLED, screen);
        } else {
            DrawButton(battleBag, BUTTON_POCKET_MENU_SCREEN_PREV_PAGE, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, screen);
            DrawButton(battleBag, BUTTON_POCKET_MENU_SCREEN_NEXT_PAGE, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, screen);
        }

        DrawButton(battleBag, BUTTON_POCKET_MENU_SCREEN_CANCEL, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, screen);
        break;
    case BATTLE_BAG_SCREEN_USE_ITEM:
        DrawButton(battleBag, BUTTON_USE_ITEM_SCREEN_USE, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, screen);
        DrawButton(battleBag, BUTTON_USE_ITEM_SCREEN_CANCEL, BATTLE_SUB_MENU_BUTTON_STATE_UNPRESSED, screen);
    }
}
