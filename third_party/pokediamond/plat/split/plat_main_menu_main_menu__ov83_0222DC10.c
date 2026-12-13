#include <nitro.h>
#include <string.h>

#include "constants/communication/comm_available_connections.h"
#include "constants/graphics.h"
#include "constants/narc.h"
#include "constants/string.h"
#include "generated/genders.h"
#include "generated/text_banks.h"

#include "applications/title_screen.h"
#include "main_menu/application_template.h"
#include "main_menu/distribution_cartridge.h"
#include "main_menu/main_menu_util.h"
#include "main_menu/ov97_02235D18.h"
#include "main_menu/ranger_link.h"
#include "savedata/save_table.h"

#include "bg_window.h"
#include "boot.h"
#include "comm_manager.h"
#include "font.h"
#include "game_start.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "main.h"
#include "message.h"
#include "message_util.h"
#include "mystery_gift.h"
#include "overlay_manager.h"
#include "palette.h"
#include "play_time.h"
#include "pokedex.h"
#include "render_oam.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "system_data.h"
#include "text.h"
#include "trainer_info.h"
#include "unk_0209A74C.h"
#include "vram_transfer.h"

#include "res/graphics/main_menu/main_menu_graphics.naix"
#include "res/text/bank/main_menu_alerts.h"
#include "res/text/bank/main_menu_options.h"
#include "res/text/bank/unk_0695.h"

FS_EXTERN_OVERLAY(game_start);
FS_EXTERN_OVERLAY(game_opening);
FS_EXTERN_OVERLAY(main_menu);
FS_EXTERN_OVERLAY(overlay98);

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

enum MainMenuOption {
    MAIN_MENU_OPTION_CONTINUE = 0,
    MAIN_MENU_OPTION_NEW_GAME,
    MAIN_MENU_OPTION_MYSTERY_GIFT,
    MAIN_MENU_OPTION_RANGER_LINK,
    MAIN_MENU_OPTION_GBA_MIGRATION,
    MAIN_MENU_OPTION_CONNECT_TO_WII,
    MAIN_MENU_OPTION_WFC_SETTINGS,
    MAIN_MENU_OPTION_WII_MSG_SETTINGS,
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

BOOL RenderContinueOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *param2, int yPos);
BOOL RenderMysteryGiftOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *param2, int yPos);
BOOL RenderRangerLinkOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *param2, int yPos);
BOOL RenderGBAMigrationOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *param2, int yPos);
BOOL RenderWiiConnectionOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *param2, int yPos);
BOOL RenderWFCSettingsOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *param2, int yPos);
static BOOL RenderWiiMsgSettingsOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *param2, int yPos);

extern WFCUserInfoErasedAlertTemplate sWFCUserInfoErasedMsgWindowTemplate[1];

extern MainMenuOptionTemplate sOptions[NUM_MAIN_MENU_OPTIONS];

extern u32 sContinueOptionStringsIDs[5];

// clang-format off
// Some of these have some extra seemingly random padding, might be an artifact from localization.
extern MainMenuAlertTemplate sMainMenuAlerts[];
// clang-format on

BOOL CheckWFCUserInfoErased(MainMenuAppData *appData);

BOOL ShowWFCUserInfoErasedMsg(MainMenuAppData *appData);

void DetectGBAGame(MainMenuAppData *appData);

/*
 * Detects if wireless connection to a Ranger game, a Wii
 * or a Mystery gift distribution is possible.
 */
void DetectWirelessConnections(MainMenuAppData *appData);

BOOL ShowAlerts(MainMenuAppData *appData);

// Absolute value macro for 2's-complement 32-bit integers/fixed-point.
// No idea why the original developer didn't use the SDK's MATH_ABS
#define ABS_S32(x) (((x) ^ ((x) >> 31)) - ((x) >> 31))
void DoScrollStep(MainMenuAppData *appData);

void InitMainMenuGraphics(MainMenuAppData *appData);

void LoadScrollArrowsSprites(MainMenuAppData *appData);

void LoadWirelessIconsGraphics(MainMenuAppData *appData);

void DrawWirelessIcon(MainMenuAppData *appData, int column, int row, int type)
{
    u16 *tilemapBuffer = (u16 *)Bg_GetTilemapBuffer(appData->bgConfig, BG_LAYER_MAIN_2);
    // Local wireless icon
    int tilesIDStart = WIRELESS_ICONS_TILES_ID_START;

    if (type == WIRELESS_ICON_WIFI) {
        // Wi-Fi icon
        tilesIDStart = WIRELESS_ICONS_TILES_ID_START + 2;
    }

    // Top half
    tilemapBuffer[row * (HW_LCD_WIDTH / TILE_WIDTH_PIXELS) + column + 0] = tilesIDStart + 0;
    tilemapBuffer[row * (HW_LCD_WIDTH / TILE_WIDTH_PIXELS) + column + 1] = tilesIDStart + 1;

    row++;

    // Bottom half
    tilemapBuffer[row * (HW_LCD_WIDTH / TILE_WIDTH_PIXELS) + column + 0] = tilesIDStart + 8;
    tilemapBuffer[row * (HW_LCD_WIDTH / TILE_WIDTH_PIXELS) + column + 1] = tilesIDStart + 9;

    Bg_CopyTilemapBufferToVRAM(appData->bgConfig, BG_LAYER_MAIN_2);
}

void ClearWirelessIcon(MainMenuAppData *appData, int column, int row)
{
    u16 *tilemapBuffer = (u16 *)Bg_GetTilemapBuffer(appData->bgConfig, BG_LAYER_MAIN_2);

    // Empty tile
    int tileID = WIRELESS_ICONS_TILES_ID_START + 4;

    tilemapBuffer[row * (HW_LCD_WIDTH / TILE_WIDTH_PIXELS) + column + 0] = tileID;
    tilemapBuffer[row * (HW_LCD_WIDTH / TILE_WIDTH_PIXELS) + column + 1] = tileID;

    row++;

    tilemapBuffer[row * (HW_LCD_WIDTH / TILE_WIDTH_PIXELS) + column + 0] = tileID;
    tilemapBuffer[row * (HW_LCD_WIDTH / TILE_WIDTH_PIXELS) + column + 1] = tileID;

    Bg_CopyTilemapBufferToVRAM(appData->bgConfig, BG_LAYER_MAIN_2);
}

void PrintRightAlignedWithMargin(Window *window, MessageLoader *msgLoader, StringTemplate *strTemplate, TextColor textColor, u32 entryID, u32 yOffset)
{
    String *string = MessageUtil_ExpandedString(strTemplate, msgLoader, entryID, HEAP_ID_MAIN_MENU);
    u32 textWidth = Font_CalcStringWidth(FONT_SYSTEM, string, Font_GetAttribute(FONT_SYSTEM, FONTATTR_LETTER_SPACING));
    u32 xOffset = Window_GetWidth(window) * TILE_WIDTH_PIXELS - (textWidth + CONTINUE_WINDOW_MARGIN);

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, xOffset, yOffset, TEXT_SPEED_NO_TRANSFER, textColor, NULL);
    String_Free(string);
}

void SetTemplateNumberCustomFormatting(StringTemplate *strTemplate, int number)
{
    int maxDigits;
    enum PaddingMode paddingMode;

    if (number >= 100) {
        maxDigits = 3;
        paddingMode = PADDING_MODE_NONE;
    } else if (number >= 10) {
        maxDigits = 3;
        paddingMode = PADDING_MODE_SPACES;
    } else {
        maxDigits = 2;
        paddingMode = PADDING_MODE_SPACES;
    }

    StringTemplate_SetNumber(strTemplate, 0, number, maxDigits, paddingMode, CHARSET_MODE_EN);
}

BOOL RenderContinueOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos);

BOOL RenderGBAMigrationOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos);

BOOL RenderMysteryGiftOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos);

BOOL RenderRangerLinkOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos);

BOOL RenderWiiConnectionOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos);

BOOL RenderWFCSettingsOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos);

BOOL RenderWiiMsgSettingsOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos);

BOOL RenderOptions(MainMenuAppData *appData);

void RenderOptionsFrames(MainMenuAppData *appData, enum MainMenuOption focusedOption);

void FocusNextOption(MainMenuAppData *appData, int direction);

void TargetFocusedOptionForScroll(MainMenuAppData *appData);

void DrawScrollArrows(MainMenuAppData *appData);

void FreeApplicationResources(ApplicationManager *appMan);

// clang-format off
extern GXRgb sFocusedOptionBorderColors[31];
// clang-format on

void DoColorCycleStep(MainMenuAppData *appData);

void MainMenuVBlankCallback(void *data);

BOOL MainMenu_Init(ApplicationManager *appMan, int *unused);

BOOL MainMenu_Main(ApplicationManager *appMan, int *state);

extern const ApplicationManagerTemplate gMysteryGiftAppTemplate;
extern const ApplicationManagerTemplate gGBAMigratorAppTemplate;
extern const ApplicationManagerTemplate gRebootIntoWFCSettingsAppTemplate;
extern const ApplicationManagerTemplate gWiiMessageAppTemplate;

void EnqueueNextApplication(MainMenuAppData *appData);

BOOL MainMenu_Exit(ApplicationManager *appMan, int *unused);

extern const ApplicationManagerTemplate gMainMenuAppTemplate;
