/* WirelessManager_ConnectServer: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/wireless_manager_dp.h"
#include "nitro/math/math.h"
#include "nitro/wm/ARM9/wm_api.h"
#include "wireless_manager.h"

extern WirelessManagerStatics UNK_021C59D8;
void WirelessManager_SetState(int state);
BOOL WirelessManager_SetParentParameter(void);

BOOL WirelessManager_ConnectServer(int connectionType, u16 tgid, u16 channel, u16 maxEntry, u16 beaconPeriod, BOOL entryFlag)
{
    UNK_021C59D8.sWirelessManager->recvBufferSize = MATH_MAX(WM_SIZE_MP_PARENT_RECEIVE_BUFFER(12, 7, 0), MATH_MAX(WM_SIZE_MP_PARENT_RECEIVE_BUFFER(12, 7, 0), WM_SIZE_MP_PARENT_RECEIVE_BUFFER(38, (5 - 1), 0)));
    UNK_021C59D8.sWirelessManager->sendBufferSize = WM_SIZE_MP_PARENT_SEND_BUFFER(MATH_MAX((12 * (1 + 7) + 4), 192), 0);

    UNK_021C59D8.sWirelessManager->connectionType = connectionType;
    WirelessManager_SetState(WIRELESS_STATE_BUSY);

    UNK_021C59D8.sWirelessManager->parentParam.tgid = tgid;
    UNK_021C59D8.sWirelessManager->parentParam.channel = channel;
    UNK_021C59D8.sWirelessManager->parentParam.beaconPeriod = beaconPeriod;

    switch (connectionType) {
    case WIRELESS_CONNECTION_MP_SERVER:
        UNK_021C59D8.sWirelessManager->parentParam.parentMaxSize = 192;

        if (maxEntry >= 5) {
            UNK_021C59D8.sWirelessManager->parentParam.childMaxSize = 12;
        } else {
            UNK_021C59D8.sWirelessManager->parentParam.childMaxSize = 38;
        }

        break;
    case WIRELESS_CONNECTION_TRANSMIT_DATA_SERVER:
        UNK_021C59D8.sWirelessManager->parentParam.parentMaxSize = (12 * (1 + 7) + 4);
        UNK_021C59D8.sWirelessManager->parentParam.childMaxSize = 12;
        break;
    }

    UNK_021C59D8.sWirelessManager->parentParam.maxEntry = maxEntry;
    UNK_021C59D8.sWirelessManager->parentParam.CS_Flag = 0;
    UNK_021C59D8.sWirelessManager->parentParam.multiBootFlag = 0;
    UNK_021C59D8.sWirelessManager->parentParam.entryFlag = entryFlag;
    UNK_021C59D8.sWirelessManager->parentParam.KS_Flag = (u16)((connectionType == WIRELESS_CONNECTION_TRANSMIT_KEY_SERVER) ? 1 : 0);

    switch (connectionType) {
    case WIRELESS_CONNECTION_MP_SERVER:
    case WIRELESS_CONNECTION_TRANSMIT_KEY_SERVER:
    case WIRELESS_CONNECTION_TRANSMIT_DATA_SERVER:
        return WirelessManager_SetParentParameter();
    default:
        break;
    }

    return FALSE;
}
