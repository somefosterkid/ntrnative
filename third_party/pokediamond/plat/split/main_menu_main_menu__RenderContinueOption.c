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

#include "../notwin/main_menu_app_dp.h"

BOOL RenderContinueOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *param2, int yPos);
BOOL RenderMysteryGiftOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *param2, int yPos);
BOOL RenderRangerLinkOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *param2, int yPos);
BOOL RenderGBAMigrationOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *param2, int yPos);
BOOL RenderWiiConnectionOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *param2, int yPos);
BOOL RenderWFCSettingsOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *param2, int yPos);
BOOL RenderWiiMsgSettingsOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *param2, int yPos);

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

void DrawWirelessIcon(MainMenuAppData *appData, int column, int row, int type);

void ClearWirelessIcon(MainMenuAppData *appData, int column, int row);

void PrintRightAlignedWithMargin(Window *window, MessageLoader *msgLoader, StringTemplate *strTemplate, TextColor textColor, u32 entryID, u32 yOffset);

void SetTemplateNumberCustomFormatting(StringTemplate *strTemplate, int number);

BOOL RenderGBAMigrationOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos)
{
    if (appData->agbGameType == 0) {
        return FALSE;
    }

    int optionTextID;
    switch (appData->agbGameType - 1) {
    case AGB_TYPE_RUBY:
        optionTextID = MainMenuOptions_Text_MigrateFromRuby;
        break;
    case AGB_TYPE_SAPPHIRE:
        optionTextID = MainMenuOptions_Text_MigrateFromSapphire;
        break;
    case AGB_TYPE_LEAFGREEN:
        optionTextID = MainMenuOptions_Text_MigrateFromLeafgreen;
        break;
    case AGB_TYPE_FIRERED:
        optionTextID = MainMenuOptions_Text_MigrateFromFirered;
        break;
    case AGB_TYPE_EMERALD:
        optionTextID = MainMenuOptions_Text_MigrateFromEmerald;
        break;
    }

    MainMenuUtil_ShowWindowAtPos(appData->bgConfig, window, 3, yPos, optionTextID);
    ClearWirelessIcon(appData, OPTION_WINDOW_WIDTH, yPos);

    appData->optionApps[option] = sOptions[option].appToLoad;

    return TRUE;
}

BOOL RenderMysteryGiftOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos)
{
    if (appData->mysteryGiftUnlocked == FALSE) {
        if (MysteryGift_GetMysteryGiftUnlockedFlag(appData->mysteryGift) == TRUE) {
            appData->mysteryGiftUnlocked = TRUE;
        }

        if (SystemData_IsMysteryGiftUnlocked(SaveData_GetSystemData(appData->saveData)) == TRUE) {
            appData->mysteryGiftUnlocked = TRUE;
        }

        DistributionCartridge_UseHeap(HEAP_ID_MAIN_MENU);

        if (DistributionCartridge_ReadLength()) {
            appData->mysteryGiftUnlocked = TRUE;
            MainMenuUtil_ToggleTerminateOnGBACartRemoved(TRUE);
        }
    }

    if (appData->mysteryGiftUnlocked == TRUE) {
        if (appData->pokedexObtained == FALSE) {
            appData->mysteryGiftUnlocked = FALSE;
        }
    }

    if (appData->mysteryGiftUnlocked == TRUE) {
        MainMenuUtil_ShowWindowAtPos(appData->bgConfig, window, 3, yPos, sOptions[option].textEntryID);
        ClearWirelessIcon(appData, OPTION_WINDOW_WIDTH, yPos);

        appData->optionApps[option] = sOptions[option].appToLoad;
        appData->extraUnlockedOptions |= AV_CONNECT_MYSTERY_GIFT;

        MysteryGift_SetMysteryGiftUnlockedFlag(appData->mysteryGift);
        return TRUE;
    }

    return FALSE;
}

BOOL RenderRangerLinkOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos)
{
    if ((appData->rangerLinkAvailable == TRUE) && (appData->pokedexObtained == TRUE)) {
        MainMenuUtil_ShowWindowAtPos(appData->bgConfig, window, 3, yPos, sOptions[option].textEntryID);
        DrawWirelessIcon(appData, OPTION_WINDOW_WIDTH, yPos, WIRELESS_ICON_LOCAL);

        appData->optionWirelessIconTypes[option] = WIRELESS_ICON_LOCAL;
        appData->optionApps[option] = sOptions[option].appToLoad;
        appData->extraUnlockedOptions |= AV_CONNECT_RANGER_LINK;

        return TRUE;
    }

    return FALSE;
}

BOOL RenderWiiConnectionOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos)
{
    if (appData->wiiConnectionAvailable == TRUE) {
        MainMenuUtil_ShowWindowAtPos(appData->bgConfig, window, 3, yPos, sOptions[option].textEntryID);
        appData->optionWirelessIconTypes[option] = WIRELESS_ICON_LOCAL;

        DrawWirelessIcon(appData, OPTION_WINDOW_WIDTH, yPos, WIRELESS_ICON_LOCAL);
        appData->optionApps[option] = sOptions[option].appToLoad;
        return TRUE;
    }

    return FALSE;
}

BOOL RenderWFCSettingsOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos)
{
    MainMenuUtil_ShowWindowAtPos(appData->bgConfig, window, 3, yPos, sOptions[option].textEntryID);
    appData->optionWirelessIconTypes[option] = WIRELESS_ICON_WIFI;

    DrawWirelessIcon(appData, OPTION_WINDOW_WIDTH, yPos, WIRELESS_ICON_WIFI);
    appData->optionApps[option] = sOptions[option].appToLoad;

    return TRUE;
}

BOOL RenderWiiMsgSettingsOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos);

BOOL RenderOptions(MainMenuAppData *appData)
{
    int i; // Forward declaration required to match.

    int renderedCustomRenderedOption = FALSE;
    int nextOptionY = 1;

    appData->nextOptionBasetile = OPTION_WINDOWS_BASE_TILE_START;

    for (i = 0; i < (sizeof(sOptions) / sizeof(MainMenuOptionTemplate)); i++) {
        MainMenuOptionTemplate *option = &sOptions[i];

        MainMenuWindow window;
        MainMenuUtil_InitWindow(&window, &appData->optionWindows[i], 1, TEXT_BANK_MAIN_MENU_OPTIONS_DP, UNFOCUSED_OPTION_FRAME_BASE_TILE, 2);
        MainMenuWindow_SetDimensionsAndBasetile(&window, OPTION_WINDOW_WIDTH, option->height, appData->nextOptionBasetile);

        if (option->renderFunc) {
            if (appData->optionApps[i]) {
                Window_SetXPos(window.window, 3);
                Window_SetYPos(window.window, nextOptionY);
                Window_DrawStandardFrame(window.window, FALSE, window.frameBaseTile, window.framePltt);

                if (appData->optionWirelessIconTypes[i]) {
                    DrawWirelessIcon(appData, OPTION_WINDOW_WIDTH, nextOptionY, appData->optionWirelessIconTypes[i]);
                } else {
                    ClearWirelessIcon(appData, OPTION_WINDOW_WIDTH, nextOptionY);
                }

                nextOptionY += option->height + 2; // Add 2 to account for the window border
                renderedCustomRenderedOption = TRUE;
            } else if (option->renderFunc(appData, i, &window, nextOptionY) == TRUE) {
                nextOptionY += option->height + 2; // Add 2 to account for the window border
                renderedCustomRenderedOption = TRUE;
            }
        } else {
            MainMenuUtil_ShowWindowAtPos(appData->bgConfig, &window, 3, nextOptionY, option->textEntryID);
            appData->optionApps[i] = option->appToLoad;
            nextOptionY += option->height + 2; // Add 2 to account for the window border
        }

        appData->nextOptionBasetile += OPTION_WINDOW_WIDTH * option->height;
    }

    return renderedCustomRenderedOption;
}

void RenderOptionsFrames(MainMenuAppData *appData, enum MainMenuOption focusedOption)
{
    for (int i = 0; i < sizeof(sOptions) / sizeof(MainMenuOptionTemplate); i++) {
        if (Window_IsInUse(&appData->optionWindows[i]) == FALSE) {
            continue;
        }

        if (i == focusedOption) {
            Window_DrawStandardFrame(&appData->optionWindows[i], TRUE, FOCUSED_OPTION_FRAME_BASE_TILE, 3);
            Bg_ChangeTilemapRectPalette(appData->bgConfig, BG_LAYER_MAIN_0, Window_GetXPos(&appData->optionWindows[i]), Window_GetYPos(&appData->optionWindows[i]), Window_GetWidth(&appData->optionWindows[i]), Window_GetHeight(&appData->optionWindows[i]), 0);
        } else {
            Window_DrawStandardFrame(&appData->optionWindows[i], TRUE, UNFOCUSED_OPTION_FRAME_BASE_TILE, 2);
            Bg_ChangeTilemapRectPalette(appData->bgConfig, BG_LAYER_MAIN_0, Window_GetXPos(&appData->optionWindows[i]), Window_GetYPos(&appData->optionWindows[i]), Window_GetWidth(&appData->optionWindows[i]), Window_GetHeight(&appData->optionWindows[i]), 1);
        }
    }

    Bg_CopyTilemapBufferToVRAM(appData->bgConfig, BG_LAYER_MAIN_0);
}

void FocusNextOption(MainMenuAppData *appData, int direction)
{
    int nextFocused = appData->focusedOption;

    while (TRUE) {
        nextFocused += direction;

        // Top of the list
        if (nextFocused == -1) {
            nextFocused = 0;
        }

        // Bottom of the list
        if (nextFocused == NELEMS(sOptions)) {
            nextFocused = NELEMS(sOptions) - 1;
        }

        // Reached either the top or the bottom of the list
        if (nextFocused == appData->focusedOption) {
            break;
        }

        // Found an available option
        if (appData->optionApps[nextFocused]) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            break;
        }
    }

    appData->focusedOption = nextFocused;
}

void TargetFocusedOptionForScroll(MainMenuAppData *appData)
{
    int targetWindowY = (Window_GetYPos(&appData->optionWindows[appData->focusedOption]) - 1) * TILE_HEIGHT_PIXELS;
    int targetWindowHeight = (Window_GetHeight(&appData->optionWindows[appData->focusedOption]) + 2) * TILE_HEIGHT_PIXELS;
    int scrollTarget = appData->scrollTarget / FX32_ONE;

    if (scrollTarget > targetWindowY) {
        appData->scrollTarget = targetWindowY * FX32_ONE;
    }

    if (scrollTarget + HW_LCD_HEIGHT <= targetWindowY) {
        appData->scrollTarget = ((targetWindowY + targetWindowHeight) - HW_LCD_HEIGHT) * FX32_ONE;
    }
}

void DrawScrollArrows(MainMenuAppData *appData)
{
    BOOL canScrollUp, canScrollDown;
    canScrollUp = canScrollDown = FALSE;

    int scrollTarget = appData->scrollTarget / FX32_ONE;

    for (int i = 0; i < NELEMS(sOptions); i++) {
        if (Window_IsInUse(&appData->optionWindows[i]) == FALSE) {
            continue;
        }

        // -1 and +2 to account for the window frame
        int windowPosition = (Window_GetYPos(&appData->optionWindows[i]) - 1) * TILE_HEIGHT_PIXELS;
        int windowHeight = (Window_GetHeight(&appData->optionWindows[i]) + 2) * TILE_HEIGHT_PIXELS;

        if (scrollTarget > windowPosition) {
            canScrollUp = TRUE;
        }

        if (scrollTarget + HW_LCD_HEIGHT <= windowPosition) {
            canScrollDown = TRUE;
        }
    }

    Sprite_SetDrawFlag(appData->scrollUpArrowSprite, canScrollUp);
    Sprite_SetDrawFlag(appData->scrollDownArrowSprite, canScrollDown);
}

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
