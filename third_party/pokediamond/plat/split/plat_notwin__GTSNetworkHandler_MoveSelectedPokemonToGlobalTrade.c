/* GTSNetworkHandler_MoveSelectedPokemonToGlobalTrade: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "chatot_cry.h"
#include "constants/heap.h"
#include "generated/species.h"
#include "global_trade.h"
#include "gts_application/gts.h"
#include "heap.h"
#include "party.h"
#include "pc_boxes.h"
#include "pokemon.h"
#include "struct_defs/chatot_cry.h"
#include "struct_defs/pokemon.h"

void GTSNetworkHandler_MoveSelectedPokemonToGlobalTrade(GTSApplicationState *appState, int markAsListed)
{
    if (appState->selectedBoxId != MAX_PC_BOXES) {
        Pokemon *mon = Pokemon_New(HEAP_ID_62);

        Pokemon_FromBoxPokemon(PCBoxes_GetBoxMonAt(appState->playerData->pcBoxes, appState->selectedBoxId, appState->partySlotIndex), mon);
        GlobalTrade_CopyToStoredPokemon(appState->playerData->globalTrade, mon, appState->selectedBoxId);
        PCBoxes_InitBoxMonAt(appState->playerData->pcBoxes, appState->selectedBoxId, appState->partySlotIndex);
        Heap_Free(mon);
    } else {
        Pokemon *mon = Party_GetPokemonBySlotIndex(appState->playerData->party, appState->partySlotIndex);

        Pokemon_ClearBallCapsuleData(mon);
        GlobalTrade_CopyToStoredPokemon(appState->playerData->globalTrade, mon, appState->selectedBoxId);
        Party_RemovePokemonBySlotIndex(appState->playerData->party, appState->partySlotIndex);

        if (Party_HasSpecies(appState->playerData->party, SPECIES_CHATOT) == 0) {
            ChatotCry *chatotCry = SaveData_GetChatotCry(appState->playerData->saveData);
            ChatotCry_ResetStatus(chatotCry);
        }
    }

    if (markAsListed) {
        GlobalTrade_SetPokemonListed(appState->playerData->globalTrade, 1);
    }
}
