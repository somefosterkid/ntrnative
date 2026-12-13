#ifndef POKEDIAMOND_NOTWIN_MAIN_MENU_APP_DATA_H
#define POKEDIAMOND_NOTWIN_MAIN_MENU_APP_DATA_H

// D/P main menu application data (Diamond/Pearl layout: no WII_MSG_SETTINGS option), shared by the main_menu__ pieces.
// Platinum keeps this block local to main_menu.c (plat_main_menu_main_menu__ pieces); D/P has one option fewer.

#include <nitro.h>

#include "generated/text_banks.h"

#include "main_menu/main_menu_util.h"

#include "bg_window.h"
#include "pokedex.h"
#include "mystery_gift.h"
#include "play_time.h"
#include "render_window.h"
#include "savedata.h"
#include "sprite.h"
#include "trainer_info.h"

#define BACKGROUND_COLOR          GX_RGB(12, 12, 31)
#define UNFOCUSED_OPTION_BG_COLOR GX_RGB(26, 26, 26)

#define COLORS_LIST_END 0

#define UNFOCUSED_OPTION_FRAME_BASE_TILE 1
#define FOCUSED_OPTION_FRAME_BASE_TILE   (UNFOCUSED_OPTION_FRAME_BASE_TILE + STANDARD_WINDOW_TILE_COUNT)
#define OPTION_WINDOWS_BASE_TILE_START   (FOCUSED_OPTION_FRAME_BASE_TILE + STANDARD_WINDOW_TILE_COUNT)
#define ALERT_WINDOW_FRAME_BASE_TILE     1
#define ALERT_WINDOW_CONTENT_BASE_TILE   (ALERT_WINDOW_FRAME_BASE_TILE + 2 * STANDARD_WINDOW_TILE_COUNT)

#define WIRELESS_ICONS_TILES_OFFS     0x380
#define WIRELESS_ICONS_TILES_ID_START ((4 << 12) + WIRELESS_ICONS_TILES_OFFS)
#define WIRELESS_ICONS_TILESET_HEIGHT 8
#define WIRELESS_ICONS_TILESET_WIDTH  8
#define WIRELESS_ISONS_TILESET_SIZE   (WIRELESS_ICONS_TILESET_HEIGHT * WIRELESS_ICONS_TILESET_WIDTH)

#define CONTINUE_WINDOW_MARGIN 32

#define SCROLL_ARROWS_OFFSET 8

#define OPTION_WINDOW_WIDTH 26

#define MAX_SCROLL_SPEED (12 * FX32_ONE)

#define DIRECTION_UP   (-1)
#define DIRECTION_DOWN 1

#define NEW_GAME_WARN 0b10000000

enum MainMenuNextApp {
    NEXT_APP_TITLE_SCREEN = 0,
    NEXT_APP_LOAD_SAVE,
    NEXT_APP_GAME_INTRO,
    NEXT_APP_MYSTERY_GIFT,
    NEXT_APP_RANGER_LINK,
    NEXT_APP_GBA_MIGRATION,
    NEXT_APP_WII_CONNECTION,
    NEXT_APP_WFC_SETTINGS,
    NEXT_APP_WII_MSG_SETTINGS
};

#define TEXT_BANK_MAIN_MENU_OPTIONS_DP 494 // D/P msg bank narc_0494 (Platinum TEXT_BANK_MAIN_MENU_OPTIONS)
#define TEXT_BANK_MAIN_MENU_ALERTS_DP 12 // D/P msg bank narc_0012 (Platinum TEXT_BANK_MAIN_MENU_ALERTS)

enum MainMenuOption {
    MAIN_MENU_OPTION_CONTINUE = 0,
    MAIN_MENU_OPTION_NEW_GAME,
    MAIN_MENU_OPTION_MYSTERY_GIFT,
    MAIN_MENU_OPTION_RANGER_LINK,
    MAIN_MENU_OPTION_GBA_MIGRATION,
    MAIN_MENU_OPTION_CONNECT_TO_WII,
    MAIN_MENU_OPTION_WFC_SETTINGS,
    NUM_MAIN_MENU_OPTIONS,
};

enum MainMenuAppState {
    MAIN_MENU_STATE_INIT_GRAPHICS = 0,
    MAIN_MENU_STATE_CHECK_WFC_USER_INFO,
    MAIN_MENU_STATE_WARM_WFC_USER_INFO_ERASED,
    MAIN_MENU_STATE_CHECK_NEW_GAME_AND_GBA,
    MAIN_MENU_STATE_LOAD_GRAPHICS,
    MAIN_MENU_STATE_SELECT_OPTION,
    MAIN_MENU_STATE_CONFIRM_NEW_GAME,
    MAIN_MENU_STATE_EXIT,
    MAIN_MENU_STATE_WAIT_SCREEN_TRANSITION,
    MAIN_MENU_STATE_UNUSED_9,
};

enum MainMenuWirelessCheckState {
    MAIN_MENU_WIRELESS_CHECK_START = 10,
    MAIN_MENU_WIRELESS_CHECK_INIT_WIRELESS,
    MAIN_MENU_WIRELESS_CHECK_IDLE,
    MAIN_MENU_WIRELESS_CHECK_CHECK_RESULT,
    MAIN_MENU_WIRELESS_CHECK_STOP,
};

enum MainMenuAlertsState {
    MAIN_MENU_ALERTS_STATE_WAIT = 15,
    MAIN_MENU_ALERTS_STATE_LOAD_GRAPHICS,
    MAIN_MENU_ALERTS_STATE_SHOW_NEXT_ALERT,
    MAIN_MENU_ALERTS_STATE_WAIT_DISMISS,
    MAIN_MENU_ALERTS_STATE_HIDE_ALERT,
};

enum MainMenuAlertType {
    MAIN_MENU_ALERT_MYSTERY_GIFT_OK = 0,
    MAIN_MENU_ALERT_MYSTERY_GIFT_NO_DEX,
    MAIN_MENU_ALERT_RANGER_MSG_OK,
    MAIN_MENU_ALERT_RANGER_MSG_NO_DEX,
    MAIN_MENU_ALERT_NEW_GAME,
};

enum WirelessIconType {
    WIRELESS_ICON_NONE = 0,
    WIRELESS_ICON_LOCAL,
    WIRELESS_ICON_WIFI
};

typedef void (*UnusedFuncPtr)(void *);
typedef struct WFCUserInfoErasedAlertTemplate {
    int x;
    int y;
    int width;
    int height;
    enum TextBank bankID;
    u32 entryID;
    UnusedFuncPtr unused_18;
} WFCUserInfoErasedAlertTemplate;

typedef struct MainMenuAlertWindowTemplate {
    int x;
    int y;
    int width;
    int height;
    int textEntryID;
} MainMenuAlertTemplate;

typedef struct MainMenuAppData {
    BgConfig *bgConfig;
    SaveData *saveData;
    Pokedex *pokedex;
    TrainerInfo *trainerInfo;
    PlayTime *playTime;
    MysteryGift *mysteryGift;
    int framesCounter;
    int unused_1C;
    int nextOptionBasetile;
    int agbGameType; // Adds + 1, to track unset value
    int unused_28;
    BOOL rangerLinkAvailable;
    BOOL wiiConnectionAvailable;
    BOOL mysteryGiftUnlocked;
    int extraUnlockedOptions;
    int unused_3C;
    int pendingAlerts;
    int shownAlerts;
    BOOL shouldUpdateOptions;
    BOOL pokedexObtained;
    int badgeCount;
    enum MainMenuOption focusedOption;
    enum MainMenuNextApp nextApplication;
    Window optionWindows[NUM_MAIN_MENU_OPTIONS];
    enum MainMenuNextApp optionApps[NUM_MAIN_MENU_OPTIONS];
    enum WirelessIconType optionWirelessIconTypes[NUM_MAIN_MENU_OPTIONS];
    fx32 scrollPos;
    fx32 scrollTarget;
    int wirelessCheckState;
    int wirelessCheckTimeout;
    enum MainMenuAlertsState alertsState;
    BOOL alertsPending;
    int alertsDelay;
    int alertDismissKeys;
    Window alertWindow;
    BOOL isNewGame;
    BOOL newAlerts;
    BOOL wfcUserInfoErasedMsgPending[1];
    Window wfcUserInfoErasedWindow;
    Sprite *scrollUpArrowSprite;
    Sprite *scrollDownArrowSprite;
    int focusedBorderCycleIndex;
} MainMenuAppData;

/*
 * Responsible for deciding whether the option should be shown and rendering
 * the inside (not the border) of the option's window.
 *
 * Must set appData->optionApps[option] to the option's appToLoad and render
 * the window if the option is available.
 *
 * Must not set appData->optionApps[option] nor render the option and return
 * FALSE if it's not available.
 */
typedef BOOL (*MainMenuOptionRenderFuncPtr)(MainMenuAppData *appData, enum MainMenuOption optionIdx, MainMenuWindow *, int yPos);

typedef struct MainMenuOptionTemplate {
    enum MainMenuNextApp appToLoad;
    int height;
    int textEntryID;
    MainMenuOptionRenderFuncPtr renderFunc; // If NULL, the option is always always available and simply shows the string indicated by textEntryID in the main menu text bank.
} MainMenuOptionTemplate;

#endif
