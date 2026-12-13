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
void DetectWirelessConnections(MainMenuAppData *appData)
{
    switch (appData->wirelessCheckState) {
    case MAIN_MENU_WIRELESS_CHECK_IDLE:
        break;
    case MAIN_MENU_WIRELESS_CHECK_START:
        appData->wirelessCheckState = MAIN_MENU_WIRELESS_CHECK_INIT_WIRELESS;
        break;
    case MAIN_MENU_WIRELESS_CHECK_INIT_WIRELESS:
        CommManager_InitializeSearchParty(appData->saveData);

        appData->wirelessCheckTimeout = 120;
        appData->wirelessCheckState = MAIN_MENU_WIRELESS_CHECK_CHECK_RESULT;
        appData->pendingAlerts = 0;

        if (MysteryGift_GetMysteryGiftUnlockedFlag(appData->mysteryGift) == TRUE) {
            appData->pendingAlerts |= AV_CONNECT_MYSTERY_GIFT;
            appData->shownAlerts |= AV_CONNECT_MYSTERY_GIFT;
        }
        break;
    case MAIN_MENU_WIRELESS_CHECK_CHECK_RESULT:
        if (appData->alertsPending) {
            break;
        }

        int availableConnections = CommManager_GetAvailableConnections();
        availableConnections = ~appData->pendingAlerts & availableConnections;

        if (availableConnections && (appData->alertsState == MAIN_MENU_ALERTS_STATE_WAIT) && (appData->alertsPending == FALSE) && (appData->pendingAlerts != availableConnections)) {
            appData->shouldUpdateOptions = TRUE;

            if (availableConnections & AV_CONNECT_MYSTERY_GIFT) {
                appData->mysteryGiftUnlocked = TRUE, availableConnections = AV_CONNECT_MYSTERY_GIFT;
            }

            if (availableConnections & AV_CONNECT_RANGER_LINK) {
                appData->rangerLinkAvailable = TRUE, availableConnections = AV_CONNECT_RANGER_LINK;
            }

            if (availableConnections & AV_CONNECT_WII) {
                appData->wiiConnectionAvailable = TRUE, availableConnections = AV_CONNECT_WII;
            }

            if (availableConnections & (AV_CONNECT_MYSTERY_GIFT | AV_CONNECT_RANGER_LINK)) {
                appData->newAlerts = TRUE;
            }

            appData->pendingAlerts |= availableConnections;
        }

        if (--appData->wirelessCheckTimeout == 0) {
            CommManager_EndSearchParty();
            appData->wirelessCheckState = MAIN_MENU_WIRELESS_CHECK_IDLE;
        }
        break;
    case MAIN_MENU_WIRELESS_CHECK_STOP:
        CommManager_EndSearchParty();
        appData->wirelessCheckState = MAIN_MENU_WIRELESS_CHECK_IDLE;
        break;
    }
}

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

BOOL RenderContinueOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos);

BOOL RenderGBAMigrationOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos);

BOOL RenderMysteryGiftOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos);

BOOL RenderRangerLinkOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos);

BOOL RenderWiiConnectionOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos);

BOOL RenderWFCSettingsOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos);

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
