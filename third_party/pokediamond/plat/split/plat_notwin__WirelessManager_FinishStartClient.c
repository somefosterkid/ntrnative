/* WirelessManager_FinishStartClient: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/wireless_manager_dp.h"
#include "nitro/wm/common/wm.h"
#include "wireless_manager.h"

extern WirelessManagerStatics UNK_021C59D8;
void WirelessManager_SetState(int state);
void WirelessManager_SetErrorCode(int errorCode);
BOOL WirelessManager_StartMPClient(void);

void WirelessManager_FinishStartClient(void *wm_connectcallback)
{
    WMStartConnectCallback *callback = (WMStartConnectCallback *)wm_connectcallback;

    if (callback->errcode != WM_ERRCODE_SUCCESS) {
        WirelessManager_SetErrorCode(callback->errcode);

        if (callback->errcode == WM_ERRCODE_OVER_MAX_ENTRY) {
            WirelessManager_SetState(WIRELESS_STATE_ERROR);
            return;
        } else if (callback->errcode == WM_ERRCODE_NO_ENTRY) {
            WirelessManager_SetState(WIRELESS_STATE_ERROR);
            return;
        } else if (callback->errcode == WM_ERRCODE_FAILED) {
            WirelessManager_SetState(WIRELESS_STATE_BAD_CONNECTION);
            return;
        } else {
            WirelessManager_SetState(WIRELESS_STATE_ERROR);
        }

        return;
    }

    if (callback->state == WM_STATECODE_BEACON_LOST) {
        return;
    }

    if (callback->state == WM_STATECODE_CONNECTED) {
        if (UNK_021C59D8.sWirelessManager->pauseConnectionClient) {
            WirelessManager_SetErrorCode(WM_ERRCODE_DISCONNECTED);
            WirelessManager_SetState(WIRELESS_STATE_ERROR);
            return;
        } else {
            WirelessManager_SetState(WIRELESS_STATE_CONNECTED);

            if (!WirelessManager_StartMPClient()) {
                WirelessManager_SetState(WIRELESS_STATE_BUSY);
                return;
            }

            UNK_021C59D8.sWirelessManager->aid = callback->aid;
            return;
        }
    } else if (callback->state == WM_STATECODE_CONNECT_START) {
        return;
    } else if (callback->state == WM_STATECODE_DISCONNECTED) {
        WirelessManager_SetErrorCode(WM_ERRCODE_DISCONNECTED);
        WirelessManager_SetState(WIRELESS_STATE_ERROR);
        return;
    } else if (callback->state == WM_STATECODE_DISCONNECTED_FROM_MYSELF) {
        return;
    }

    WirelessManager_SetState(WIRELESS_STATE_ERROR);
}
