/* WirelessManager_ConnectClient: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/wireless_manager_dp.h"
#include "nitro/math/math.h"
#include "nitro/mi/memory.h"
#include "nitro/os/ARM9/cache.h"
#include "nitro/wm/ARM9/wm_api.h"
#include "nitro/wm/common/wm.h"
#include "wireless_manager.h"

extern WirelessManagerStatics UNK_021C59D8;
void WirelessManager_SetState(int state);
BOOL WirelessManager_StartClient(void);

BOOL WirelessManager_ConnectClient(int connectionType, WMBssDesc *bssDesc)
{
    UNK_021C59D8.sWirelessManager->recvBufferSize = WM_SIZE_MP_CHILD_RECEIVE_BUFFER(MATH_MAX((12 * (1 + 7) + 4), 192), 0);
    UNK_021C59D8.sWirelessManager->sendBufferSize = MATH_MAX(WM_SIZE_MP_CHILD_SEND_BUFFER(12, 0), MATH_MAX(WM_SIZE_MP_CHILD_SEND_BUFFER(12, 0), WM_SIZE_MP_CHILD_SEND_BUFFER(38, 0)));

    UNK_021C59D8.sWirelessManager->connectionType = connectionType;
    WirelessManager_SetState(WIRELESS_STATE_BUSY);

    switch (connectionType) {
    case WIRELESS_CONNECTION_MP_CLIENT:
    case WIRELESS_CONNECTION_TRANSMIT_KEY_CLIENT:
    case WIRELESS_CONNECTION_TRANSMIT_DATA_CLIENT:
        MI_CpuCopy8(bssDesc, &UNK_021C59D8.sWirelessManager->bssDesc, sizeof(UNK_021C59D8.sWirelessManager->bssDesc));
        DC_FlushRange(&UNK_021C59D8.sWirelessManager->bssDesc, sizeof(UNK_021C59D8.sWirelessManager->bssDesc));
        DC_WaitWriteBufferEmpty();
        return WirelessManager_StartClient();
    default:
        break;
    }

    return FALSE;
}
