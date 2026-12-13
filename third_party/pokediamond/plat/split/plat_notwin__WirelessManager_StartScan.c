/* WirelessManager_StartScan: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/wireless_manager_dp.h"
#include "comm_manager.h"
#include "nitro/wm/ARM9/wm_api.h"
#include "nitro/wm/common/wm.h"
#include "wireless_manager.h"

extern WirelessManagerStatics UNK_021C59D8;
void WirelessManager_SetErrorCode(int errorCode);
void WirelessManager_FinishStartScan(void *callback);

BOOL WirelessManager_StartScan(void)
{
    u16 channel = WM_GetAllowedChannel();

    if (channel == 0x8000) {
        WirelessManager_SetErrorCode(WM_ERRCODE_ILLEGAL_STATE);
        CommManager_SetCommError(1);
        return FALSE;
    }

    if (channel == 0) {
        WirelessManager_SetErrorCode(WM_ERRCODE_DISCONNECTED_SERVER);
        CommManager_SetCommError(1);
        return FALSE;
    }

    if (UNK_021C59D8.sWirelessManager->channel == 0) {
        while (TRUE) {
            UNK_021C59D8.sWirelessManager->scanParam.channel++;

            if (UNK_021C59D8.sWirelessManager->scanParam.channel > 16) {
                UNK_021C59D8.sWirelessManager->scanParam.channel = 1;
            }

            if (channel & (0x1 << (UNK_021C59D8.sWirelessManager->scanParam.channel - 1))) {
                break;
            }
        }
    } else {
        UNK_021C59D8.sWirelessManager->scanParam.channel = (u16)UNK_021C59D8.sWirelessManager->channel;
    }

    UNK_021C59D8.sWirelessManager->scanParam.maxChannelTime = WM_GetDispersionScanPeriod();
    UNK_021C59D8.sWirelessManager->scanParam.scanBuf = &UNK_021C59D8.sWirelessManager->bssDesc;

    WMErrCode errorCode = WM_StartScan(WirelessManager_FinishStartScan, &UNK_021C59D8.sWirelessManager->scanParam);

    if (errorCode != WM_ERRCODE_OPERATING) {
        WirelessManager_SetErrorCode(errorCode);
        return FALSE;
    }

    return TRUE;
}
