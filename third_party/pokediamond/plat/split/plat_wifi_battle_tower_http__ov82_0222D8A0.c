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
static int BattleTowerHttp_GetPublicErrorCode(int errorCode);

extern BattleTowerHttpState httpState;

void BattleTowerHttp_Init(s32 profileId, u64 friendKey);

void BattleTowerHttp_Update(void);

BOOL BattleTowerHttp_IsDone(void);

s32 BattleTowerHttp_GetResult(void);

void BattleTowerHttp_RequestRoomCount(s32 rank);

void BattleTowerHttp_RequestDownload(s32 rank, s32 opponentIdx, WifiBattleTowerDownloadBuffer *buffer);

void BattleTowerHttp_RequestUpload(s32 rank, s32 opponentIdx, s32 ratingTier, const WifiPlayerProfile *profile)
{
    HTTP_Init();

    memcpy(&httpState.requestBody[0], profile, sizeof(WifiPlayerProfile));

    httpState.requestBody[sizeof(WifiPlayerProfile)] = (u8)(rank - 1);
    httpState.requestBody[sizeof(WifiPlayerProfile) + 1] = (u8)(opponentIdx - 1);
    httpState.requestBody[sizeof(WifiPlayerProfile) + 2] = (u8)ratingTier;

    memcpy(&httpState.requestBody[sizeof(WifiPlayerProfile) + 3], &httpState.friendKey, sizeof(httpState.friendKey));

    if (BattleTowerNetworking_PrepareRequest((const u8 *)(BT_URL_UPLOAD),
            httpState.requestBody,
            sizeof(WifiPlayerProfile) + 3 + sizeof(httpState.friendKey),
            httpState.responseBuffer,
            2)) {
        httpState.requestState = HTTP_STATE_AWAITING_UPLOAD;
    } else {
        httpState.requestState = 0xa;
        httpState.result = BT_CODE_NETWORK_FAILURE;
        ov56_0221244C();
    }
}

void BattleTowerHttp_RequestInfo(void)
{
    HTTP_Init();

    if (BattleTowerNetworking_PrepareRequest((const u8 *)(BT_URL_INFO),
            httpState.requestBody,
            0,
            httpState.responseBuffer,
            2)) {
        httpState.requestState = HTTP_STATE_AWAITING_INFO;
    } else {
        httpState.requestState = 0xa;
        httpState.result = BT_CODE_NETWORK_FAILURE;
        ov56_0221244C();
    }
}

void WorldExchange_SetProfile(const WorldExchangeTrainer *weTrainer, WorldExchangeTrainerError *errPtr);

BOOL BattleTowerNetworking_PrepareRequest(const u8 *url, const void *data, int dataSize, void *response, int maxResponseLength);

int BattleTowerHttp_GetPublicErrorCode(int errorCode);
