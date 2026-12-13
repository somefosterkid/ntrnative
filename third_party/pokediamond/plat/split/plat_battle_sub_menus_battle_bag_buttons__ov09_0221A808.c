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

static void LoadButtonData(u16 *buttonData, u16 *screenData, u8 xOffset, u8 yOffset, u8 width, u8 height);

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

void RetrieveButtonData(BattleBag *battleBag, u16 *buttonData, u8 button, u8 buttonState, u8 screen)
{
    u16 *rawButtonData = RetrieveRawButtonData(battleBag, button, buttonState);
    u16 colorData = GetButtonColor(battleBag, button, buttonState, screen) << 12;

    for (u16 i = 0; i < sButtonDimensions[button].width * sButtonDimensions[button].height; i++) {
        buttonData[i] = colorData | (rawButtonData[i] & 0xfff);
    }

    AddIconDataToButtonData(battleBag, buttonData, button, buttonState);
}

void DrawButton(BattleBag *battleBag, u8 button, u8 buttonState, u8 screen)
{
    u16 *buttonData = Heap_Alloc(battleBag->context->heapID, sButtonDimensions[button].width * sButtonDimensions[button].height * sizeof(u16));

    RetrieveButtonData(battleBag, buttonData, button, buttonState, screen);

    Bg_LoadToTilemapRect(battleBag->background, BG_LAYER_SUB_2, buttonData, sButtonDimensions[button].xCoord, sButtonDimensions[button].yCoord, sButtonDimensions[button].width, sButtonDimensions[button].height);
    Bg_ScheduleTilemapTransfer(battleBag->background, BG_LAYER_SUB_2);
    Heap_Free(buttonData);
}

void UpdateWindowScroll(BattleBag *battleBag, u8 button, enum BattleSubMenuButtonState buttonState);

void UpdateSpritePositions(BattleBag *battleBag, u8 button, enum BattleSubMenuButtonState buttonState);

void BattleBagButtons_PressButton(BattleBag *battleBag, u8 pressedButton, u8 unused);

void BattleBagButtons_Tick(BattleBag *battleBag);

void BattleBagButtons_InitializeButtons(BattleBag *battleBag, u8 screen);
