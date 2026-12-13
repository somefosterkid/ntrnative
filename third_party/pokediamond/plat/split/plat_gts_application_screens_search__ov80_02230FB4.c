#include "gts_application/screens/search.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "constants/net.h"
#include "constants/species.h"

#include "gts_application/application.h"
#include "gts_application/avatar.h"
#include "gts_application/gts.h"
#include "gts_application/networking.h"
#include "gts_application/screens/deposit.h"
#include "gts_application/screens/wfc_init.h"

#include "bg_window.h"
#include "comm_manager.h"
#include "font.h"
#include "game_options.h"
#include "global_trade.h"
#include "graphics.h"
#include "heap.h"
#include "inlines.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "pokemon.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_list.h"
#include "system.h"
#include "text.h"

#include "res/text/bank/gts.h"

static void GTSSearch_InitBgLayers(BgConfig *bgConfig);
static void GTSSearch_FreeBgLayers(BgConfig *bgConfig);
static void GTSSearch_LoadGraphics(GTSApplicationState *appState);
static void GTSSearch_InitSprites(GTSApplicationState *appState);
static void GTSSearch_FreeSprites(GTSApplicationState *appState);
static void GTSSearch_InitWindows(GTSApplicationState *appState);
static void GTSSearch_RemoveWindows(GTSApplicationState *appState);
static void GTSSearch_AllocState(GTSApplicationState *appState);
static void GTSSearch_FreeState(GTSApplicationState *appState);
static int GTSSearch_ShowPrompt(GTSApplicationState *appState);
int GTSSearch_HandleInput(GTSApplicationState *appState);
int GTSSearch_SubmitSearch(GTSApplicationState *appState);
int GTSSearch_SendSearchRequest(GTSApplicationState *appState);
int GTSSearch_WaitForSearchResults(GTSApplicationState *appState);
int GTSSearch_ShowResultsMessage(GTSApplicationState *appState);
int GTSSearch_GetRequirementsCursorIndex(GTSApplicationState *appState);
void GTSSearch_HandleRequirementsCursorInput(GTSApplicationState *appState);
static int GTSSearch_FadeAndExit(GTSApplicationState *appState);
static int GTSSearch_ShowSpeciesSearchPrompt(GTSApplicationState *appState);
static int GTSSearch_CreateCharpad(GTSApplicationState *appState);
static int GTSSearch_HandleCharpadInput(GTSApplicationState *appState);
static int GTSSearch_CreateSpeciesMenu(GTSApplicationState *appState);
static int GTSSearch_HandleSpeciesMenuInput(GTSApplicationState *appState);
static int GTSSearch_ShowGenderSearchPrompt(GTSApplicationState *appState);
static int GTSSearch_CreateGenderMenu(GTSApplicationState *appState);
static int GTSSearch_HandleGenderMenuInput(GTSApplicationState *appState);
static int GTSSearch_ShowLevelSearchPrompt(GTSApplicationState *appState);
static int GTSSearch_CreateLevelMenu(GTSApplicationState *appState);
static int GTSSearch_HandleLevelMenuInput(GTSApplicationState *appState);
static int GTSSearch_ShowCountrySearchPrompt(GTSApplicationState *appState);
static int GTSSearch_CreateCountryMenu(GTSApplicationState *appState);
static int GTSSearch_HandleCountryMenuInput(GTSApplicationState *appState);
static int GTSSearch_CreateExitConfirmMenu(GTSApplicationState *appState);
static int GTSSearch_HandleExitConfirm(GTSApplicationState *appState);
static int GTSSearch_Idle(GTSApplicationState *appState);
static int GTSSearch_ShowSearchPromptAgain(GTSApplicationState *appState);
static int GTSSearch_WaitForText(GTSApplicationState *appState);
int GTSSearch_WaitForResultsReveal(GTSApplicationState *appState);
void GTSSearch_ShowMessage(GTSApplicationState *appState, int entryID, int renderDelay, int unused1, u16 unused2);
int GTSSearch_ShowInvalidSearchMessage(GTSApplicationState *appState);
int GTSSearch_ShowServerMaintenanceMessage(GTSApplicationState *appState);
int GTSSearch_DisconnectAndExit(GTSApplicationState *appState);
static void GTSSearch_DrawCriteriaLabels(Window *criteriaWindows, Window *locationWindows, MessageLoader *gtsMessageLoader);
int GTS_IsTradeTimestampRecent(GTSApplicationState *appState, int bySearching);
static int GTSSearch_RequirementsMatch(const GTSPokemonRequirements *requirements, const GTSPokemonRequirements *submittedRequirements, int countryIndex, int submittedCountryIndex);
static int GTSSearch_WaitForTextWithDelay(GTSApplicationState *appState);

extern int (*sGTSSearchStateHandlers[])(GTSApplicationState *);

extern u16 sRequirementsCursorPositions[6][2];

int GTSApplication_Search_Init(GTSApplicationState *appState, int unused);

int GTSApplication_Search_Main(GTSApplicationState *appState, int unused);

int GTSApplication_Search_Exit(GTSApplicationState *appState, int unused);

void GTSSearch_InitBgLayers(BgConfig *bgConfig);

void GTSSearch_FreeBgLayers(BgConfig *bgConfig);

void GTSSearch_LoadGraphics(GTSApplicationState *appState);

void GTSSearch_InitSprites(GTSApplicationState *appState);

void GTSSearch_FreeSprites(GTSApplicationState *appState);

extern const u16 sCriteriaWindowPositions[6][2];

extern const u16 Unk_ov94_02245D84[2][2];

extern const u16 Unk_ov94_02245D8C[2][2];

void GTSSearch_InitWindows(GTSApplicationState *appState);

void GTSSearch_RemoveWindows(GTSApplicationState *appState);

void GTSSearch_AllocState(GTSApplicationState *appState);

void GTSSearch_FreeState(GTSApplicationState *appState);

int GTSSearch_ShowPrompt(GTSApplicationState *appState);

int GTSSearch_HandleInput(GTSApplicationState *appState);

int GTSSearch_SubmitSearch(GTSApplicationState *appState);

int GTS_IsTradeTimestampRecent(GTSApplicationState *appState, int bySearching);

int GTSSearch_SendSearchRequest(GTSApplicationState *appState);

int GTSSearch_WaitForSearchResults(GTSApplicationState *appState);

int GTSSearch_ShowResultsMessage(GTSApplicationState *appState);

int GTSSearch_WaitForResultsReveal(GTSApplicationState *appState);

int GTSSearch_ShowInvalidSearchMessage(GTSApplicationState *appState);

int GTSSearch_ShowServerMaintenanceMessage(GTSApplicationState *appState);

int GTSSearch_DisconnectAndExit(GTSApplicationState *appState)
{
    GTSSearch_ShowMessage(appState, 148, TEXT_SPEED_NORMAL, 0, 0xf0f);
    GTSApplication_SetCurrentAndNextScreenInstruction(appState, 0x15, GTS_SEARCH_FADE_AND_EXIT);
    GTSApplication_SetNextScreenWithArgument(appState, GTS_SCREEN_WFC_INIT, SCREEN_ARGUMENT_NONE);
    Sound_PlayEffect(SEQ_SE_DP_BOX03_sseq);

    return 3;
}

int GTSSearch_GetRequirementsCursorIndex(GTSApplicationState *appState);

void GTSSearch_HandleRequirementsCursorInput(GTSApplicationState *appState);

int GTSSearch_FadeAndExit(GTSApplicationState *appState);

int GTSSearch_ShowSpeciesSearchPrompt(GTSApplicationState *appState);

int GTSSearch_CreateCharpad(GTSApplicationState *appState);

int GTSSearch_HandleCharpadInput(GTSApplicationState *appState);

int GTSSearch_CreateSpeciesMenu(GTSApplicationState *appState);

int GTSSearch_HandleSpeciesMenuInput(GTSApplicationState *appState);

int GTSSearch_ShowGenderSearchPrompt(GTSApplicationState *appState);

int GTSSearch_CreateGenderMenu(GTSApplicationState *appState);

int GTSSearch_HandleGenderMenuInput(GTSApplicationState *appState);

int GTSSearch_ShowLevelSearchPrompt(GTSApplicationState *appState);

int GTSSearch_CreateLevelMenu(GTSApplicationState *appState);

int GTSSearch_HandleLevelMenuInput(GTSApplicationState *appState);

int GTSSearch_ShowCountrySearchPrompt(GTSApplicationState *appState);

int GTSSearch_CreateCountryMenu(GTSApplicationState *appState);

int GTSSearch_HandleCountryMenuInput(GTSApplicationState *appState);

int GTSSearch_CreateExitConfirmMenu(GTSApplicationState *appState);

int GTSSearch_HandleExitConfirm(GTSApplicationState *appState);

int GTSSearch_Idle(GTSApplicationState *appState);

int GTSSearch_ShowSearchPromptAgain(GTSApplicationState *appState);

int GTSSearch_WaitForText(GTSApplicationState *appState);

int GTSSearch_WaitForTextWithDelay(GTSApplicationState *appState);

void GTSSearch_ShowMessage(GTSApplicationState *appState, int entryID, int renderDelay, int unused1, u16 unused2);

void GTSSearch_DrawCriteriaLabels(Window *criteriaWindows, Window *locationWindows, MessageLoader *gtsMessageLoader);

int GTSSearch_RequirementsMatch(const GTSPokemonRequirements *requirements, const GTSPokemonRequirements *submittedRequirements, int countryIndex, int submittedCountryIndex);
