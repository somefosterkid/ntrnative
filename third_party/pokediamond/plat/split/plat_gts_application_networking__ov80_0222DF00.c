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

BOOL GTSNetworking_PrepareRequest(const u8 *url, const void *data, int dataSize, void *response, int maxResponseLength);
int GTSNetworking_GetPublicErrorCode(int errCode);

extern GTSNetworkingState sGTSNetworkingState;

void GTSNetworking_InitCredentials(s32 dwcProfileId, u64 friendKey);

void GTSNetworking_ProcessCurrentRequest(void);

void GTSNetworking_Reset(void);

BOOL GTSNetworking_RequestComplete(void);

s32 GTSNetworking_GetErrorCode(void);

void GTSNetworking_Post(const GTSPokemonListing *listing);

void GTSNetworking_PostFinish(void);

void GTSNetworking_GetListedPokemon(GTSPokemonListing *listing);

void GTSNetworking_GetListingStatus(GTSPokemonListing *listing);

void GTSNetworking_Delete(void);

void GTSNetworking_Return(void);

void GTSNetworking_SearchGlobal(const GTSPokemonRequirements *requirements, s32 maxResults, GTSPokemonListing *listing);

void GTSNetworking_SearchByCountry(const GTSCountrySearchRequest *req, GTSPokemonListing *listing);

void GTSNetworking_Exchange(s32 listingId, const GTSPokemonListing *listing1, GTSPokemonListing *listing2);

void GTSNetworking_ExchangeFinish(void);

void GTSNetworking_InitConnection(void);

void GTSNetworking_SetProfile(const WorldExchangeTrainer *trainer, WorldExchangeTrainerError *err);

BOOL GTSNetworking_PrepareRequest(const u8 *url, const void *data, int dataSize, void *response, int maxResponseLength)
{
    switch (HTTP_PrepareRequest(url, sGTSNetworkingState.dwcProfileId, data, dataSize, (u8 *)response, maxResponseLength)) {
    case HTTP_PREPARE_STATUS_SUCCESS:
        return TRUE;
        break;
    case HTTP_PREPARE_STATUS_NOT_READY:
        break;
    case HTTP_PREPARE_STATUS_ALLOC_FAILED:
        break;
    }

    return FALSE;
}

int GTSNetworking_GetPublicErrorCode(int errCode)
{
    int result;

    switch (errCode) {
    case DWC_ERROR_GHTTP_IN_ERROR:
    case DWC_ERROR_GHTTP_INVALID_POST:
    case DWC_ERROR_GHTTP_INVALID_FILE_NAME:
    case DWC_ERROR_GHTTP_INVALID_BUFFER_SIZE:
    case DWC_ERROR_GHTTP_INVALID_URL:
    case DWC_ERROR_GHTTP_UNSPECIFIED_ERROR:
    case DWC_ERROR_GHTTP_BUFFER_OVERFLOW:
    case DWC_ERROR_GHTTP_PARSE_URL_FAILED:
    case DWC_ERROR_GHTTP_FILE_TOO_BIG:
    case DWC_ERROR_GHTTP_FILE_INCOMPLETE:
    case DWC_ERROR_GHTTP_20:
    case DWC_ERROR_GHTTP_21:
    case DWC_ERROR_GHTTP_BAD_RESPONSE:
    case DWC_ERROR_GHTTP_32:
        result = GTS_RESULT_ERROR;
        break;
    case DWC_ERROR_GHTTP_INSUFFICIENT_MEMORY:
    case DWC_ERROR_GHTTP_OUT_OF_MEMORY:
    case DWC_ERROR_GHTTP_MEMORY_ERROR:
        result = GTS_RESULT_ERROR;
        break;
    case DWC_ERROR_GHTTP_HOST_LOOKUP_FAILED:
        result = GTS_RESULT_CONNECTION_FAILED;
        break;
    case DWC_ERROR_GHTTP_SOCKET_FAILED:
    case DWC_ERROR_GHTTP_CONNECT_FAILED:
        result = GTS_RESULT_CONNECTION_FAILED;
        break;
    case DWC_ERROR_GHTTP_UNAUTHORIZED:
    case DWC_ERROR_GHTTP_FORBIDDEN:
    case DWC_ERROR_GHTTP_FILE_NOT_FOUND:
    case DWC_ERROR_GHTTP_SERVER_ERROR:
    case DWC_ERROR_GHTTP_26:
    case DWC_ERROR_GHTTP_27:
    case DWC_ERROR_GHTTP_28:
    case DWC_ERROR_GHTTP_29:
    case DWC_ERROR_GHTTP_31:
        result = GTS_RESULT_SERVER_MAINTENANCE;
        break;
    case DWC_ERROR_GHTTP_REQUEST_REJECTED:
    case DWC_ERROR_GHTTP_30:
        result = GTS_RESULT_SERVER_MAINTENANCE;
        break;
    default:
        result = GTS_RESULT_ERROR;
        break;
    }

    if (result != GTS_RESULT_ERROR) {
        if (WCM_GetPhase() != WCM_PHASE_DCF) {
            result = GTS_RESULT_NOT_IN_DCF_PHASE;
        }

        DWC_ClearError();
    }

    return result;
}
