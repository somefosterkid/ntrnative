#include "gts_application/screens/trade.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "cutscenes/trade_sequence/main.h"
#include "gts_application/application.h"
#include "gts_application/gts.h"

#include "evolution.h"
#include "global_trade.h"
#include "heap.h"
#include "overlay_manager.h"
#include "party.h"
#include "pc_boxes.h"
#include "pokemon.h"
#include "poketch.h"
#include "trainer_info.h"

FS_EXTERN_OVERLAY(trade_sequence);

TrainerInfo *GTSPokemonListing_GetTrainerInfo(GTSPokemonListing *listing);
Pokemon *GTSApplication_Trade_GetTradedPokemon(GTSApplicationState *appState, enum ScreenArgument screenArgument);
void GTSApplication_Trade_StoreTradedPokemon(GTSApplicationState *appState);

extern const ApplicationManagerTemplate sTradeSequenceConfig;

int GTSApplication_Trade_Init(GTSApplicationState *appState, int unused);

int GTSApplication_Trade_Main(GTSApplicationState *appState, int unused);

int GTSApplication_Trade_Exit(GTSApplicationState *appState, int unused);

TrainerInfo *GTSPokemonListing_GetTrainerInfo(GTSPokemonListing *listing)
{
    TrainerInfo *trainerInfo = TrainerInfo_New(HEAP_ID_62);

    TrainerInfo_Init(trainerInfo);
    TrainerInfo_SetName(trainerInfo, listing->trainerNames);
    TrainerInfo_SetGameCode(trainerInfo, listing->gameVersion);
    TrainerInfo_SetLanguage(trainerInfo, listing->trainerLanguage);

    return trainerInfo;
}

Pokemon *GTSApplication_Trade_GetTradedPokemon(GTSApplicationState *appState, enum ScreenArgument screenArgument);

void GTSApplication_Trade_StoreTradedPokemon(GTSApplicationState *appState);
