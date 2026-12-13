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

#if defined(SDK_PORT) || defined(NONMATCHING)
u32 sContinueOptionStringsIDs[5] __asm__("dp_main_menu_main_menu_continue_sContinueOptionStringsIDs") __attribute__((weak));
#else
static u32 sContinueOptionStringsIDs[5];
#endif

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
BOOL RenderContinueOption(MainMenuAppData *appData, enum MainMenuOption option, MainMenuWindow *window, int yPos)
{
    StringTemplate *strTemplate; // Forward-declaration required to match.

    MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_MAIN_MENU_OPTIONS_DP, HEAP_ID_MAIN_MENU);
    strTemplate = StringTemplate_Default(HEAP_ID_MAIN_MENU);

    TextColor textColor;
    if (TrainerInfo_Gender(appData->trainerInfo) == GENDER_FEMALE) {
        textColor = TEXT_COLOR(3, 4, 15);
    } else {
        textColor = TEXT_COLOR(7, 8, 15);
    }

    MainMenuUtil_ShowWindowAtPos(appData->bgConfig, window, 3, yPos, sOptions[option].textEntryID);

    for (int i = 1; i < NELEMS(sContinueOptionStringsIDs); i++) {
        if ((i == 4) && (appData->pokedexObtained == FALSE)) {
            continue;
        }

        String *string = MessageUtil_ExpandedString(strTemplate, msgLoader, sContinueOptionStringsIDs[i], HEAP_ID_MAIN_MENU);
        Text_AddPrinterWithParamsAndColor(window->window, FONT_SYSTEM, string, CONTINUE_WINDOW_MARGIN, TEXT_LINES(i), TEXT_SPEED_NO_TRANSFER, textColor, NULL);
        String_Free(string);
    }

    StringTemplate_SetPlayerName(strTemplate, 0, appData->trainerInfo);
    PrintRightAlignedWithMargin(window->window, msgLoader, strTemplate, textColor, MainMenuOptions_Text_PlayerName, TEXT_LINES(1));

    SetTemplateNumberCustomFormatting(strTemplate, PlayTime_GetHours(appData->playTime));
    StringTemplate_SetNumber(strTemplate, 1, PlayTime_GetMinutes(appData->playTime), 2, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    PrintRightAlignedWithMargin(window->window, msgLoader, strTemplate, textColor, MainMenuOptions_Text_PlayTime, TEXT_LINES(2));

    StringTemplate_SetNumber(strTemplate, 0, appData->badgeCount, 1, PADDING_MODE_NONE, CHARSET_MODE_EN);
    PrintRightAlignedWithMargin(window->window, msgLoader, strTemplate, textColor, MainMenuOptions_Text_BadgeCount, TEXT_LINES(3));

    if (appData->pokedexObtained) {
        SetTemplateNumberCustomFormatting(strTemplate, Pokedex_CountSeen(appData->pokedex));
        PrintRightAlignedWithMargin(window->window, msgLoader, strTemplate, textColor, MainMenuOptions_Text_SeenSpeciesCount, TEXT_LINES(4));
    }

    Window_DrawStandardFrame(window->window, FALSE, window->frameBaseTile, window->framePltt);

    appData->optionApps[option] = sOptions[option].appToLoad;

    StringTemplate_Free(strTemplate);
    MessageLoader_Free(msgLoader);

    return TRUE;
}
