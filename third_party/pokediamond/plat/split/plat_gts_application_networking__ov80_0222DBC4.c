#include "gts_application/networking.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "struct_defs/world_exchange.h"

#include "gts_application/gts.h"
#include "http/http.h"

#include "enums.h"

typedef enum GTSNetworkStatus {
    NETWORK_STATUS_INACTIVE,
    NETWORK_STATUS_IDLE,
    NETWORK_STATUS_POST_PENDING,
    NETWORK_STATUS_POST_PENDING_ABORTED,
    NETWORK_STATUS_POST_FINISH_PENDING,
    NETWORK_STATUS_POST_FINISH_PENDING_ABORTED,
    NETWORK_STATUS_GET_LISTED_POKEMON_PENDING,
    NETWORK_STATUS_GET_LISTED_POKEMON_PENDING_ABORTED,
    NETWORK_STATUS_GET_LISTING_STATUS_PENDING,
    NETWORK_STATUS_GET_LISTING_STATUS_PENDING_ABORTED,
    NETWORK_STATUS_DELETE_PENDING,
    NETWORK_STATUS_DELETE_PENDING_ABORTED,
    NETWORK_STATUS_RETURN_PENDING,
    NETWORK_STATUS_RETURN_PENDING_ABORTED,
    NETWORK_STATUS_SEARCH_PENDING,
    NETWORK_STATUS_SEARCH_PENDING_ABORTED,
    NETWORK_STATUS_EXCHANGE_PENDING,
    NETWORK_STATUS_EXCHANGE_PENDING_ABORTED,
    NETWORK_STATUS_EXCHANGE_FINISH_PENDING,
    NETWORK_STATUS_EXCHANGE_FINISH_PENDING_ABORTED,
    NETWORK_STATUS_INIT_PENDING,
    NETWORK_STATUS_INIT_PENDING_ABORTED,
    NETWORK_STATUS_SET_PROFILE_PENDING,
    NETWORK_STATUS_SET_PROFILE_PENDING_ABORTED,
    NETWORK_STATUS_COMPLETE
} GTSNetworkStatus;

typedef struct GTSNetworkingState {
    GTSNetworkStatus status;
    s32 result;
    s32 dwcProfileId;
    u64 friendKey;
    u8 requestData[296];
    u8 responseStatus[4];
    u8 *responseData;
} GTSNetworkingState;

static BOOL GTSNetworking_PrepareRequest(const u8 *url, const void *data, int dataSize, void *response, int maxResponseLength);
static int GTSNetworking_GetPublicErrorCode(int errCode);

extern GTSNetworkingState sGTSNetworkingState;

void GTSNetworking_InitCredentials(s32 dwcProfileId, u64 friendKey);

void GTSNetworking_ProcessCurrentRequest(void);

void GTSNetworking_Reset(void);

BOOL GTSNetworking_RequestComplete(void);

s32 GTSNetworking_GetErrorCode(void);

void GTSNetworking_Post(const GTSPokemonListing *listing)
{
    memcpy(&sGTSNetworkingState.requestData[0], listing, sizeof(GTSPokemonListing));

    HTTP_Init();

    if (BattleTowerNetworking_PrepareRequest((const u8 *)GTS_URL_WE_POST, sGTSNetworkingState.requestData, sizeof(GTSPokemonListing), sGTSNetworkingState.responseStatus, 2)) {
        sGTSNetworkingState.status = NETWORK_STATUS_POST_PENDING;
    } else {
        sGTSNetworkingState.status = 0x16;
        sGTSNetworkingState.result = GTS_RESULT_ERROR;
        ov56_0221244C();
    }
}

void GTSNetworking_PostFinish(void)
{
    memcpy(&sGTSNetworkingState.requestData[0], &sGTSNetworkingState.friendKey, sizeof(sGTSNetworkingState.friendKey));

    HTTP_Init();

    if (BattleTowerNetworking_PrepareRequest((const u8 *)GTS_URL_WE_POST_FINISH, sGTSNetworkingState.requestData, 8, sGTSNetworkingState.responseStatus, 2)) {
        sGTSNetworkingState.status = NETWORK_STATUS_POST_FINISH_PENDING;
    } else {
        sGTSNetworkingState.status = 0x16;
        sGTSNetworkingState.result = GTS_RESULT_ERROR;
        ov56_0221244C();
    }
}

void GTSNetworking_GetListedPokemon(GTSPokemonListing *listing)
{
    sGTSNetworkingState.responseData = (u8 *)listing;

    HTTP_Init();

    if (BattleTowerNetworking_PrepareRequest((const u8 *)GTS_URL_WE_GET, sGTSNetworkingState.requestData, 0, listing, sizeof(GTSPokemonListing))) {
        sGTSNetworkingState.status = NETWORK_STATUS_GET_LISTED_POKEMON_PENDING;
    } else {
        sGTSNetworkingState.status = 0x16;
        sGTSNetworkingState.result = GTS_RESULT_ERROR;
        ov56_0221244C();
    }
}

void GTSNetworking_GetListingStatus(GTSPokemonListing *listing)
{
    sGTSNetworkingState.responseData = (u8 *)listing;

    HTTP_Init();

    if (BattleTowerNetworking_PrepareRequest((const u8 *)GTS_URL_WE_RESULT, sGTSNetworkingState.requestData, 0, listing, sizeof(GTSPokemonListing))) {
        sGTSNetworkingState.status = NETWORK_STATUS_GET_LISTING_STATUS_PENDING;
    } else {
        sGTSNetworkingState.status = 0x16;
        sGTSNetworkingState.result = GTS_RESULT_ERROR;
        ov56_0221244C();
    }
}

void GTSNetworking_Delete(void);

void GTSNetworking_Return(void);

void GTSNetworking_SearchGlobal(const GTSPokemonRequirements *requirements, s32 maxResults, GTSPokemonListing *listing);

void GTSNetworking_SearchByCountry(const GTSCountrySearchRequest *req, GTSPokemonListing *listing);

void GTSNetworking_Exchange(s32 listingId, const GTSPokemonListing *listing1, GTSPokemonListing *listing2);

void GTSNetworking_ExchangeFinish(void);

void GTSNetworking_InitConnection(void);

void GTSNetworking_SetProfile(const WorldExchangeTrainer *trainer, WorldExchangeTrainerError *err);

BOOL GTSNetworking_PrepareRequest(const u8 *url, const void *data, int dataSize, void *response, int maxResponseLength);

int GTSNetworking_GetPublicErrorCode(int errCode);
