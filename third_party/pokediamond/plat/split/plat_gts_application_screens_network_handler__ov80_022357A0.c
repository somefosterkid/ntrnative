#include "gts_application/screens/network_handler.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "constants/net.h"
#include "constants/savedata/savedata.h"
#include "generated/game_records.h"
#include "generated/species.h"
#include "generated/trainer_score_events.h"

#include "struct_decls/tv_broadcast.h"
#include "struct_defs/chatot_cry.h"
#include "struct_defs/wi_fi_history.h"

#include "gts_application/application.h"
#include "gts_application/avatar.h"
#include "gts_application/gts.h"
#include "gts_application/networking.h"
#include "gts_application/screens/main_menu.h"
#include "gts_application/screens/select_pokemon.h"
#include "gts_application/screens/wfc_init.h"
#include "savedata/save_table.h"

#include "bg_window.h"
#include "chatot_cry.h"
#include "comm_manager.h"
#include "font.h"
#include "game_options.h"
#include "game_records.h"
#include "global_trade.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "inlines.h"
#include "journal.h"
#include "network_icon.h"
#include "party.h"
#include "pc_boxes.h"
#include "pokemon.h"
#include "render_window.h"
#include "save_catchrecords.h"
#include "savedata.h"
#include "screen_fade.h"
#include "string_gf.h"
#include "string_template.h"
#include "system_vars.h"
#include "text.h"
#include "tv_segment.h"
#include "unk_02038F8C.h"
#include "unk_02039814.h"
#include "vars_flags.h"

#include "res/text/bank/gts.h"
#include "res/text/bank/location_names.h"

#define GTS_TIMESTAMPS_TRADE_BY_DEPOSITING 0
#define GTS_TIMESTAMPS_TRADE_BY_SEARCHING  1

static void GTSNetworkHandler_InitBgLayers(BgConfig *bgConfig);
static void GTSNetworkHandler_FreeBgLayers(BgConfig *bgConfig);
static void GTSNetworkHandler_InitGraphics(GTSApplicationState *appState);
static void GTSNetworkHandler_InitWindows(GTSApplicationState *appState);
static void GTSNetworkHandler_RemoveWindows(GTSApplicationState *appState);
static void GTSNetworkHandler_InitStrings(GTSApplicationState *appState);
static void GTSNetworkHandler_CleanupStrings(GTSApplicationState *appState);
void GTSNetworkHandler_LogTradeInJournal(JournalEntry *journalEntry, GTSPokemonListing *listing);
static void GTSNetworkHandler_ReturnToPreviousScreen(GTSApplicationState *appState);
static void GTSNetworkHandler_FlagGeonetCommunicatedWith(WiFiHistory *wiFiHistory, GTSPokemonListing *listing);
static void GTSNetworkHandler_StorePokemonFromSearching(GTSApplicationState *appState, Pokemon *mon, int boxIndex);
static void GTSNetworkHandler_SetTradedTimestamp(GlobalTrade *globalTrade, int type);
int GTSNetworkHandler_HaveSpaceForPokemon(GTSApplicationState *appState, GTSPokemonListing *listing);
static void GTSNetworkHandler_ShowCommsError(GTSApplicationState *appState);
void GTSNetworkHandler_SetSaveInstructions(GTSApplicationState *appState, int duringSaveInstruction, int successfulSaveInstruction);
static int GTSNetworkHandler_ParseScreenArgument(GTSApplicationState *appState);
static int GTSNetworkHandler_BeginPostListing(GTSApplicationState *appState);
static int GTSNetworkHandler_WaitForPostResponse(GTSApplicationState *appState);
static int GTSNetworkHandler_FinishPost(GTSApplicationState *appState);
static int GTSNetworkHandler_PostFinishResponse(GTSApplicationState *appState);
static int GTSNetworkHandler_Idle(GTSApplicationState *appState);
static int GTSNetworkHandler_TradeDeposit(GTSApplicationState *appState);
static int GTSNetworkHandler_TradeTakeBack(GTSApplicationState *appState);
static int GTSNetworkHandler_ShowCommsErrorAndDisconnect(GTSApplicationState *appState);
static int GTSNetworkHandler_ShowCommsErrorAndReturnToMenu(GTSApplicationState *appState);
static int GTSNetworkHandler_FadeAndExit(GTSApplicationState *appState);
static int GTSNetworkHandler_WaitForText(GTSApplicationState *appState);
static int GTSNetworkHandler_GetListedPokemonRequest(GTSApplicationState *appState);
static int GTSNetworkHandler_GetListedPokemonResponse(GTSApplicationState *appState);
static int GTSNetworkHandler_ReturnRequest(GTSApplicationState *appState);
static int GTSNetworkHandler_ReturnResponse(GTSApplicationState *appState);
static int GTSNetworkHandler_ExchangeRequest(GTSApplicationState *appState);
static int GTSNetworkHandler_ExchangeResponse(GTSApplicationState *appState);
static int GTSNetworkHandler_ExchangeFinishRequest(GTSApplicationState *appState);
static int GTSNetworkHandler_ExchangeFinishResponse(GTSApplicationState *appState);
static int GTSNetworkHandler_GoToTradeDeposit(GTSApplicationState *appState);
static int GTSNetworkHandler_ShowAlreadyTradedError(GTSApplicationState *appState);
static void GTSNetworkHandler_MoveSelectedPokemonToGlobalTrade(GTSApplicationState *appState, int markAsListed);
static void GTSNetworkHandler_StorePokemonFromDepositing(GTSApplicationState *appState, Pokemon *mon, int boxIndex, int exchangedFromRemote);
static int GTSNetworkHandler_PrepareFullSave(GTSApplicationState *appState);
static int GTSNetworkHandler_BeginSaveSequence(GTSApplicationState *appState);
static int GTSNetworkHandler_WaitForSaveComplete(GTSApplicationState *appState);
static int GTSNetworkHandler_GetListedPokemonResponse2(GTSApplicationState *appState);
static int GTSNetworkHandler_GetListedPokemonRequest2(GTSApplicationState *appState);
static int GTSNetworkHandler_GetListingStatusResponse(GTSApplicationState *appState);
static int GTSNetworkHandler_GetListingStatusRequest(GTSApplicationState *appState);
static int GTSNetworkHandler_PerformDepositTrade(GTSApplicationState *appState);
static int GTSNetworkHandler_DeleteReceivedPokemonResponse(GTSApplicationState *appState);
static int GTSNetworkHandler_GoToTradeTakeBack(GTSApplicationState *appState);
static int GTSNetworkHandler_WaitForSaveProceed(GTSApplicationState *appState);
static int GTSNetworkHandler_WaitForFrameDelay(GTSApplicationState *appState);
static int GTSNetworkHandler_ReturnToMainMenu(GTSApplicationState *appState);
static int GTSNetworkHandler_FullSave(GTSApplicationState *appState);
static int GTSNetworkHandler_WaitForSuccessfulSave(GTSApplicationState *appState);
static int GTSNetworkHandler_DeleteReceivedPokemonRequest(GTSApplicationState *appState);
static int GTSNetworkHandler_DeleteDesyncedPokemonRequest(GTSApplicationState *appState);
static int GTSNetworkHandler_DeleteDesyncedPokemonResponse(GTSApplicationState *appState);
static BOOL GTSNetworkHandler_IsListingDesynced(GTSApplicationState *appState);

extern int (*sGTSNetworkHandlerScreenStates[])(GTSApplicationState *);

int GTSApplication_NetworkHandler_Init(GTSApplicationState *appState, int unused);

int GTSApplication_NetworkHandler_Main(GTSApplicationState *appState, int unused);

int GTSApplication_NetworkHandler_Exit(GTSApplicationState *appState, int unused);

void GTSNetworkHandler_InitBgLayers(BgConfig *bgConfig);

void GTSNetworkHandler_FreeBgLayers(BgConfig *appState);

void GTSNetworkHandler_InitGraphics(GTSApplicationState *appState);

void GTSNetworkHandler_InitWindows(GTSApplicationState *appState);

void GTSNetworkHandler_RemoveWindows(GTSApplicationState *appState);

void GTSNetworkHandler_InitStrings(GTSApplicationState *appState);

void GTSNetworkHandler_CleanupStrings(GTSApplicationState *appState);

int GTSNetworkHandler_ParseScreenArgument(GTSApplicationState *appState);

int GTSNetworkHandler_BeginPostListing(GTSApplicationState *appState);

int GTSNetworkHandler_WaitForPostResponse(GTSApplicationState *appState);

int GTSNetworkHandler_FinishPost(GTSApplicationState *appState);

int GTSNetworkHandler_PostFinishResponse(GTSApplicationState *appState);

int GTSNetworkHandler_GetListedPokemonRequest(GTSApplicationState *appState);

int GTSNetworkHandler_GetListedPokemonResponse(GTSApplicationState *appState);

int GTSNetworkHandler_ReturnRequest(GTSApplicationState *appState);

int GTSNetworkHandler_ReturnResponse(GTSApplicationState *appState);

int GTSNetworkHandler_ExchangeRequest(GTSApplicationState *appState);

int GTSNetworkHandler_ExchangeResponse(GTSApplicationState *appState);

int GTSNetworkHandler_ExchangeFinishRequest(GTSApplicationState *appState);

int GTSNetworkHandler_ExchangeFinishResponse(GTSApplicationState *appState);

int GTSNetworkHandler_GetListingStatusRequest(GTSApplicationState *appState);

int GTSNetworkHandler_GetListingStatusResponse(GTSApplicationState *appState);

int GTSNetworkHandler_ReturnToMainMenu(GTSApplicationState *appState);

int GTSNetworkHandler_GetListedPokemonRequest2(GTSApplicationState *appState);

int GTSNetworkHandler_GetListedPokemonResponse2(GTSApplicationState *appState);

void GTSNetworkHandler_ReturnToPreviousScreen(GTSApplicationState *appState);

int GTSNetworkHandler_PerformDepositTrade(GTSApplicationState *appState);

int GTSNetworkHandler_DeleteReceivedPokemonRequest(GTSApplicationState *appState);

int GTSNetworkHandler_DeleteReceivedPokemonResponse(GTSApplicationState *appState);

int GTSNetworkHandler_Idle(GTSApplicationState *appState);

int GTSNetworkHandler_TradeDeposit(GTSApplicationState *appState);

int GTSNetworkHandler_TradeTakeBack(GTSApplicationState *appState);

int GTSNetworkHandler_GoToTradeDeposit(GTSApplicationState *appState);

int GTSNetworkHandler_GoToTradeTakeBack(GTSApplicationState *appState);

int GTSNetworkHandler_DeleteDesyncedPokemonRequest(GTSApplicationState *appState);

int GTSNetworkHandler_DeleteDesyncedPokemonResponse(GTSApplicationState *appState);

int GTSNetworkHandler_ShowAlreadyTradedError(GTSApplicationState *appState);

void GTSNetworkHandler_ShowCommsError(GTSApplicationState *appState);

int GTSNetworkHandler_ShowCommsErrorAndDisconnect(GTSApplicationState *appState);

int GTSNetworkHandler_ShowCommsErrorAndReturnToMenu(GTSApplicationState *appState);

int GTSNetworkHandler_BeginSaveSequence(GTSApplicationState *appState);

int GTSNetworkHandler_PrepareFullSave(GTSApplicationState *appState);

int GTSNetworkHandler_WaitForFrameDelay(GTSApplicationState *appState);

int GTSNetworkHandler_WaitForSaveProceed(GTSApplicationState *appState);

int GTSNetworkHandler_WaitForSaveComplete(GTSApplicationState *appState);

int GTSNetworkHandler_FullSave(GTSApplicationState *appState);

int GTSNetworkHandler_WaitForSuccessfulSave(GTSApplicationState *appState);

int GTSNetworkHandler_FadeAndExit(GTSApplicationState *appState);

int GTSNetworkHandler_WaitForText(GTSApplicationState *appState);

void GTSNetworkHandler_MoveSelectedPokemonToGlobalTrade(GTSApplicationState *appState, int markAsListed);

void GTSNetworkHandler_StorePokemonFromDepositing(GTSApplicationState *appState, Pokemon *mon, int boxIndex, int exchangedFromRemote);

void GTSNetworkHandler_StorePokemonFromSearching(GTSApplicationState *appState, Pokemon *mon, int boxIndex);

void GTSNetworkHandler_SetTradedTimestamp(GlobalTrade *globalTrade, int type);

void GTSNetworkHandler_FlagGeonetCommunicatedWith(WiFiHistory *wiFiHistory, GTSPokemonListing *listing);

void GTSNetworkHandler_LogTradeInJournal(JournalEntry *journalEntry, GTSPokemonListing *listing)
{
    void *journalEntryOnlineEvent;
    u16 nickname[MON_NAME_LEN + 1];
    Pokemon *mon = (Pokemon *)listing->pokemon.bytes;

    Pokemon_GetValue(mon, 0x74, nickname);
    journalEntryOnlineEvent = JournalEntry_CreateEventGotPokemonGTS(listing->trainerNames, listing->trainerGender, nickname, Pokemon_GetGender(mon), 62);
    JournalEntry_SaveData(journalEntry, journalEntryOnlineEvent, JOURNAL_ONLINE_EVENT);
}

int GTSNetworkHandler_HaveSpaceForPokemon(GTSApplicationState *appState, GTSPokemonListing *listing);

void GTSNetworkHandler_SetSaveInstructions(GTSApplicationState *appState, int duringSaveInstruction, int successfulSaveInstruction);

BOOL GTSNetworkHandler_IsListingDesynced(GTSApplicationState *appState);
