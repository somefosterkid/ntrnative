#include "wifi_battle_tower/http.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "struct_defs/wifi_battle_tower_data.h"
#include "struct_defs/wifi_player_profile.h"
#include "struct_defs/world_exchange.h"

#include "http/http.h"
#include "wifi_battle_tower/screen.h"

#include "enums.h"

enum BattleTowerHttpRequestState {
    HTTP_STATE_INACTIVE,
    HTTP_STATE_IDLE,
    HTTP_STATE_AWAITING_ROOMNUM,
    HTTP_STATE_ERROR_ROOMNUM,
    HTTP_STATE_AWAITING_DOWNLOAD,
    HTTP_STATE_ERROR_DOWNLOAD,
    HTTP_STATE_AWAITING_UPLOAD,
    HTTP_STATE_ERROR_UPLOAD,
    HTTP_STATE_AWAITING_INFO,
    HTTP_STATE_ERROR_INFO,
    HTTP_STATE_AWAITING_SET_PROFILE,
    HTTP_STATE_ERROR_SET_PROFILE,
    HTTP_STATE_COMPLETE,
};

typedef struct BattleTowerHttpState {
    enum BattleTowerHttpRequestState requestState;
    s32 result;
    s32 profileId;
    u64 friendKey;
    u8 requestBody[239];
    u8 responseBuffer[2];
    u8 *responsePtr;
} BattleTowerHttpState;

BOOL BattleTowerNetworking_PrepareRequest(const u8 *url, const void *data, int dataSize, void *response, int maxResponseLength);
int BattleTowerHttp_GetPublicErrorCode(int errorCode);

extern BattleTowerHttpState httpState;

void BattleTowerHttp_Init(s32 profileId, u64 friendKey);

void BattleTowerHttp_Update(void);

BOOL BattleTowerHttp_IsDone(void);

s32 BattleTowerHttp_GetResult(void);

void BattleTowerHttp_RequestRoomCount(s32 rank);

void BattleTowerHttp_RequestDownload(s32 rank, s32 opponentIdx, WifiBattleTowerDownloadBuffer *buffer);

void BattleTowerHttp_RequestUpload(s32 rank, s32 opponentIdx, s32 ratingTier, const WifiPlayerProfile *profile);

void BattleTowerHttp_RequestInfo(void);

void WorldExchange_SetProfile(const WorldExchangeTrainer *weTrainer, WorldExchangeTrainerError *errPtr);

BOOL BattleTowerNetworking_PrepareRequest(const u8 *url, const void *data, int dataSize, void *response, int maxResponseLength)
{
    switch (HTTP_PrepareRequest(url, httpState.profileId, data, dataSize, (u8 *)response, maxResponseLength)) {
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

int BattleTowerHttp_GetPublicErrorCode(int errorCode)
{
    int result;

    switch (errorCode) {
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
        result = BT_CODE_NETWORK_FAILURE;
        break;
    case DWC_ERROR_GHTTP_INSUFFICIENT_MEMORY:
    case DWC_ERROR_GHTTP_OUT_OF_MEMORY:
    case DWC_ERROR_GHTTP_MEMORY_ERROR:
        result = BT_CODE_NETWORK_FAILURE;
        break;
    case DWC_ERROR_GHTTP_HOST_LOOKUP_FAILED:
        result = BT_CODE_CONNECTION_FAILED;
        break;
    case DWC_ERROR_GHTTP_SOCKET_FAILED:
    case DWC_ERROR_GHTTP_CONNECT_FAILED:
        result = BT_CODE_CONNECTION_FAILED;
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
        result = BT_CODE_SERVER_MAINTENANCE;
        break;
    case DWC_ERROR_GHTTP_REQUEST_REJECTED:
    case DWC_ERROR_GHTTP_30:
        result = BT_CODE_SERVER_MAINTENANCE;
        break;
    default:
        result = BT_CODE_NETWORK_FAILURE;
        break;
    }

    if (result != BT_CODE_NETWORK_FAILURE) {
        if (WCM_GetPhase() != WCM_PHASE_DCF) {
            result = BT_CODE_NOT_IN_DCF_PHASE;
        }
        DWC_ClearError();
    }

    return result;
}
