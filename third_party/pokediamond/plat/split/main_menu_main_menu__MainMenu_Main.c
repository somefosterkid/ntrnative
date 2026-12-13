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

BOOL MainMenu_Main(ApplicationManager *appMan, int *state)
{
    MainMenuAppData *appData = ApplicationManager_Data(appMan);

    appData->framesCounter++;
    CTRDG_IsExisting();

    if (ShowAlerts(appData) == TRUE) {
        DetectWirelessConnections(appData);
        DoScrollStep(appData);
        return FALSE;
    }

    DoColorCycleStep(appData);

    switch (*state) {
    case MAIN_MENU_STATE_INIT_GRAPHICS:
        InitMainMenuGraphics(appData);
        *state = MAIN_MENU_STATE_CHECK_WFC_USER_INFO;
        break;
    case MAIN_MENU_STATE_CHECK_WFC_USER_INFO:
        if (CheckWFCUserInfoErased(appData) == FALSE) {
            *state = MAIN_MENU_STATE_CHECK_NEW_GAME_AND_GBA;
        } else {
            MainMenuUtil_StartScreenFadeToState(FADE_TYPE_BRIGHTNESS_IN, MAIN_MENU_STATE_WARM_WFC_USER_INFO_ERASED, state, MAIN_MENU_STATE_WAIT_SCREEN_TRANSITION);
            *HW_BG_A_PLTT_COLOR(0, 0) = BACKGROUND_COLOR;
        }
        break;
    case MAIN_MENU_STATE_WARM_WFC_USER_INFO_ERASED:
        if (ShowWFCUserInfoErasedMsg(appData) == FALSE) {
            MainMenuUtil_StartScreenFadeToState(FADE_TYPE_BRIGHTNESS_OUT, MAIN_MENU_STATE_CHECK_NEW_GAME_AND_GBA, state, MAIN_MENU_STATE_WAIT_SCREEN_TRANSITION);
        }
        break;
    case MAIN_MENU_STATE_CHECK_NEW_GAME_AND_GBA:
        appData->wirelessCheckState = MAIN_MENU_WIRELESS_CHECK_IDLE;

        if (appData->isNewGame == TRUE) {
            appData->nextApplication = NEXT_APP_GAME_INTRO;
            MainMenuUtil_StartScreenFadeToState(FADE_TYPE_BRIGHTNESS_OUT, MAIN_MENU_STATE_EXIT, state, MAIN_MENU_STATE_WAIT_SCREEN_TRANSITION);
        } else {
            DetectGBAGame(appData);
            *state = MAIN_MENU_STATE_LOAD_GRAPHICS;
        }
        break;
    case MAIN_MENU_STATE_LOAD_GRAPHICS:
        LoadScrollArrowsSprites(appData);
        LoadWirelessIconsGraphics(appData);

        SetVBlankCallback(MainMenuVBlankCallback, appData->bgConfig);

        RenderOptions(appData);
        RenderOptionsFrames(appData, appData->focusedOption);
        MainMenuUtil_StartScreenFadeToState(FADE_TYPE_BRIGHTNESS_IN, MAIN_MENU_STATE_SELECT_OPTION, state, MAIN_MENU_STATE_WAIT_SCREEN_TRANSITION);

        *HW_BG_A_PLTT_COLOR(0, 0) = BACKGROUND_COLOR;
        appData->wirelessCheckState = MAIN_MENU_WIRELESS_CHECK_START;
        break;
    case MAIN_MENU_STATE_SELECT_OPTION:
        if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
            if (JOY_NEW(PAD_BUTTON_A)) {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                appData->nextApplication = appData->optionApps[appData->focusedOption];

                if (appData->nextApplication == NEXT_APP_GBA_MIGRATION) {
                    if (CTRDG_IsPulledOut() == TRUE) {
                        if (appData->wirelessCheckState != MAIN_MENU_WIRELESS_CHECK_IDLE) {
                            CommManager_EndSearchParty();
                        }

                        sub_0209A8E0(HEAP_ID_MAIN_MENU);
                    }
                }
            } else {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                appData->nextApplication = NEXT_APP_TITLE_SCREEN;
                MainMenuUtil_SetFadeToWhite(TRUE);
            }

            if (appData->nextApplication == NEXT_APP_GAME_INTRO) {
                appData->pendingAlerts |= NEW_GAME_WARN;
                appData->alertsPending = TRUE;
                *state = MAIN_MENU_STATE_CONFIRM_NEW_GAME;
            } else {
                if (appData->nextApplication == NEXT_APP_WII_CONNECTION) { // D/P: WFC settings does not fade to white
                    MainMenuUtil_SetFadeToWhite(TRUE);
                }

                MainMenuUtil_StartScreenFadeToState(FADE_TYPE_BRIGHTNESS_OUT, MAIN_MENU_STATE_EXIT, state, MAIN_MENU_STATE_WAIT_SCREEN_TRANSITION);
            }

            if (appData->wirelessCheckState == MAIN_MENU_WIRELESS_CHECK_CHECK_RESULT) {
                appData->wirelessCheckState = MAIN_MENU_WIRELESS_CHECK_STOP;
            }
            break;
        }

        if (appData->shouldUpdateOptions == TRUE) {
            RenderOptions(appData);
            appData->shouldUpdateOptions = FALSE;
            break;
        }

        if (JOY_NEW(PAD_KEY_UP)) {
            FocusNextOption(appData, DIRECTION_UP);
        }

        if (JOY_NEW(PAD_KEY_DOWN)) {
            FocusNextOption(appData, DIRECTION_DOWN);
        }

        RenderOptionsFrames(appData, appData->focusedOption);
        TargetFocusedOptionForScroll(appData);
        DrawScrollArrows(appData);

        if (*state == MAIN_MENU_STATE_SELECT_OPTION && appData->newAlerts == TRUE) {
            appData->newAlerts = FALSE;
            appData->alertsPending = TRUE;
        }
        break;
    case MAIN_MENU_STATE_CONFIRM_NEW_GAME:
        if (appData->alertsState == MAIN_MENU_ALERTS_STATE_WAIT) {
            if (appData->alertDismissKeys & PAD_BUTTON_B) {
                *state = MAIN_MENU_STATE_SELECT_OPTION;
            } else {
                MainMenuUtil_StartScreenFadeToState(FADE_TYPE_BRIGHTNESS_OUT, MAIN_MENU_STATE_EXIT, state, MAIN_MENU_STATE_WAIT_SCREEN_TRANSITION);
            }
        }
        break;
    case MAIN_MENU_STATE_EXIT:
        FreeApplicationResources(appMan);
        return TRUE;
        break;
    case MAIN_MENU_STATE_WAIT_SCREEN_TRANSITION:
        MainMenuUtil_CheckScreenFadeDone(state);
        break;
    case MAIN_MENU_STATE_UNUSED_9:
        return TRUE;
        break;
    }

    DetectWirelessConnections(appData);
    DoScrollStep(appData);
    MainMenuUtil_UpdateSprites();

    return FALSE;
}

extern const ApplicationManagerTemplate gMysteryGiftAppTemplate;
extern const ApplicationManagerTemplate gGBAMigratorAppTemplate;
extern const ApplicationManagerTemplate gRebootIntoWFCSettingsAppTemplate;
extern const ApplicationManagerTemplate gWiiMessageAppTemplate;

void EnqueueNextApplication(MainMenuAppData *appData);

BOOL MainMenu_Exit(ApplicationManager *appMan, int *unused);

extern const ApplicationManagerTemplate gMainMenuAppTemplate;
