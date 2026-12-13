#include "pch/global_pch.h"
#define sStateFunctions ov82_0222FA18
#include "wifi_battle_tower/screen.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "constants/net.h"

#include "struct_defs/wifi_battle_tower_data.h"
#include "struct_defs/wifi_player_profile.h"

#include "nintendo_wfc/main.h"
#include "wifi_battle_tower/app_state.h"
#include "wifi_battle_tower/application.h"
#include "wifi_battle_tower/http.h"

#include "battle_tower_save.h"
#include "bg_window.h"
#include "comm_manager.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "inlines.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "render_window.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "system_data.h"
#include "text.h"
#include "unk_02030CE8.h"
#include "unk_02073700.h"

#define POPUP_TILEMAP_TOP 13

static void WifiBattleTower_SetupBgLayers(BgConfig *bgConfig);
static void WifiBattleTower_FreeBgLayers(BgConfig *bgConfig);
static void WifiBattleTower_LoadGraphics(WifiBattleTowerAppState *appState);
static void WifiBattleTower_CreateWindows(WifiBattleTowerAppState *appState);
static void WifiBattleTower_RemoveWindows(WifiBattleTowerAppState *appState);
static void WifiBattleTower_InitStrings(WifiBattleTowerAppState *appState);
static void WifiBattleTower_FreeStrings(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_InitialPrompt(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_InitialYesNoMenu(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_ConnectedYesNoMenu(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_InitInet(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_WaitInetConnect(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_InitNasLogin(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_WaitNasLogin(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_InitHttp(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_RequestInfo(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_Idle(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_EndSession(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_DisconnectYesNo(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_WaitText(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_WaitTextYesNo(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_WaitTextTimed(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_ShowError(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_ErrorCleanup(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_WaitInfo(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_ConnectedPrompt(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_ShowDwcError(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_DwcErrorAck(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_SetProfile(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_WaitSetProfile(WifiBattleTowerAppState *appState);
static void WifiBattleTower_DisplayMessage(WifiBattleTowerAppState *appState, MessageLoader *msgLoader, int msgIndex, int textSpeed, u16 unused);
static void WifiBattleTower_DisplayFormattedMessage(WifiBattleTowerAppState *appState, MessageLoader *msgLoader, int msgIndex, int textSpeed, u16 unused);
static void Window_DrawNumber(Window *window, String *string, int num, int maxDigits);
static void WifiBattleTower_ShowPopupMessage(WifiBattleTowerAppState *appState, int msgIndex);
static void WifiBattleTower_ShowDwcErrorPopup(WifiBattleTowerAppState *appState, int errCode, int rawErrorCode);
static int WifiBattleTower_State_RequestRoomCount(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_WaitRoomCount(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_SelectOpponentPrompt(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_DrawOpponentSelect(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_SelectOpponent(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_ExitPrompt(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_ExitYesNo(WifiBattleTowerAppState *appState);
static void WifiBattleTower_SetSelectionArrowsVisible(WifiBattleTowerAppState *appState, int selectionMode, int visible);
static int WifiBattleTower_State_DownloadPrompt(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_RequestDownload(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_WaitDownload(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_DownloadCompletePrompt(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_UploadPrompt(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_RequestUpload(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_WaitUpload(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_UploadCompletePrompt(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_SelectRankPrompt(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_DrawRankSelect(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_SelectRank(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_ExitMatchListPrompt(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_ExitMatchListYesNo(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_AlreadyChallengedPrompt(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_DownloadMatchListPrompt(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_MatchListSelectPrompt(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_DrawMatchListSelect(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_SelectMatchList(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_RequestMatchList(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_WaitMatchList(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_MatchListCompletePrompt(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_DisconnectEntry(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_InitSave(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_WaitSave(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_DisconnectingPrompt(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_CleanupInet(WifiBattleTowerAppState *appState);
static int WifiBattleTower_State_GoodbyePrompt(WifiBattleTowerAppState *appState);
static int Window_CalcAlignedTextX(Window *window, String *string, int xOffset, int alignment, u32 unused, int font);
static void WifiBattleTower_ShowWaitDial(WifiBattleTowerAppState *appState);
static void WifiBattleTower_HideWaitDial(WifiBattleTowerAppState *appState);

// clang-format off
extern int (*sStateFunctions[])(WifiBattleTowerAppState *);
// clang-format on

int WifiBattleTower_ScreenInit(WifiBattleTowerAppState *appState, int unused);

int WifiBattleTower_ScreenMain(WifiBattleTowerAppState *appState, int unused)
{
    NetworkIcon_SetStrength(WifiBattleTower_GetSignalStrength());

    int prevState = appState->state;
    int result = (*sStateFunctions[appState->state])(appState);

    if (prevState != appState->state) {
    }

    inline_ov61_0222C0F8(&appState->unk_FF8);

    return result;
}

int WifiBattleTower_ScreenExit(WifiBattleTowerAppState *appState, int unused);

void WifiBattleTower_SetupBgLayers(BgConfig *bgConfig);

void WifiBattleTower_FreeBgLayers(BgConfig *bgConfig);

void WifiBattleTower_LoadGraphics(WifiBattleTowerAppState *appState);

void WifiBattleTower_CreateWindows(WifiBattleTowerAppState *appState);

void WifiBattleTower_RemoveWindows(WifiBattleTowerAppState *appState);

void WifiBattleTower_InitStrings(WifiBattleTowerAppState *appState);

void WifiBattleTower_FreeStrings(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_InitialPrompt(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_InitialYesNoMenu(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_ConnectedPrompt(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_ConnectedYesNoMenu(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_InitInet(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_WaitInetConnect(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_InitNasLogin(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_WaitNasLogin(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_InitHttp(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_RequestInfo(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_WaitInfo(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_SetProfile(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_WaitSetProfile(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_RequestRoomCount(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_WaitRoomCount(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_SelectOpponentPrompt(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_DrawOpponentSelect(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_SelectOpponent(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_DownloadPrompt(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_AlreadyChallengedPrompt(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_RequestDownload(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_WaitDownload(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_DownloadCompletePrompt(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_UploadPrompt(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_RequestUpload(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_WaitUpload(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_UploadCompletePrompt(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_SelectRankPrompt(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_DrawRankSelect(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_SelectRank(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_MatchListSelectPrompt(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_DrawMatchListSelect(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_SelectMatchList(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_DownloadMatchListPrompt(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_RequestMatchList(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_WaitMatchList(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_MatchListCompletePrompt(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_DisconnectEntry(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_InitSave(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_WaitSave(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_ExitPrompt(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_ExitYesNo(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_ExitMatchListPrompt(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_ExitMatchListYesNo(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_GoodbyePrompt(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_CleanupInet(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_DisconnectingPrompt(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_Idle(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_EndSession(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_DisconnectYesNo(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_ShowError(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_ErrorCleanup(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_WaitText(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_WaitTextTimed(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_WaitTextYesNo(WifiBattleTowerAppState *appState);

void WifiBattleTower_DisplayFormattedMessage(WifiBattleTowerAppState *appState, MessageLoader *msgLoader, int msgIndex, int textSpeed, u16 unused);

int WifiBattleTower_State_ShowDwcError(WifiBattleTowerAppState *appState);

int WifiBattleTower_State_DwcErrorAck(WifiBattleTowerAppState *appState);

void WifiBattleTower_DisplayMessage(WifiBattleTowerAppState *appState, MessageLoader *msgLoader, int msgIndex, int textSpeed, u16 unused);

int Window_CalcAlignedTextX(Window *window, String *string, int xOffset, int alignment, u32 unused, int font);

void Window_DrawTextAligned(Window *window, String *string, int xOffset, int yOffset, int alignment, TextColor textColor);

void Window_DrawSystemTextAligned(Window *window, String *string, int xOffset, int yOffset, int alignment, TextColor textColor);

void Window_DrawNumber(Window *window, String *string, int num, int maxDigits);

void WifiBattleTower_InitNetworkIcon(WifiBattleTowerAppState *unused);

void WifiBattleTower_SetSelectionArrowsVisible(WifiBattleTowerAppState *appState, int selectionMode, int visible);

void WifiBattleTower_ShowWaitDial(WifiBattleTowerAppState *appState);

void WifiBattleTower_HideWaitDial(WifiBattleTowerAppState *appState);

void WifiBattleTower_ShowPopupMessage(WifiBattleTowerAppState *appState, int msgIndex);

void WifiBattleTower_ShowDwcErrorPopup(WifiBattleTowerAppState *appState, int errCode, int rawErrorCode);
