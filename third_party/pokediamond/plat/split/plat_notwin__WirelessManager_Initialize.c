/* WirelessManager_Initialize_DP: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/wireless_manager_dp.h"
#include "applications/easy_chat/defs.h"
#include "nitro/rtc/common/type.h"
#include "nitro/types.h"
#include "nitro/wm/common/wm.h"
#include "wireless_manager.h"

/* the WirelessManager of Platinum's src/wireless_manager.c (private there), shared by the D/P no-twin pieces; D/P holds it at UNK_021C59D8+4 */
#ifndef DP_NOTWIN_WIRELESS_MANAGER_DP_H
#define DP_NOTWIN_WIRELESS_MANAGER_DP_H

#include <nitro/wm.h>

#include "wireless_manager.h"

typedef struct WirelessManager {
    WMpparam parentParam ATTRIBUTE_ALIGN(32);
    u8 nitroManagerBuffer[3840] ATTRIBUTE_ALIGN(32);
    u8 sendBuffer[224] ATTRIBUTE_ALIGN(32);
    u8 recvBuffer[512] ATTRIBUTE_ALIGN(32);
    WMbssDesc bssDesc ATTRIBUTE_ALIGN(32);
    WMscanParam scanParam ATTRIBUTE_ALIGN(32);
    WirelessManagerScanFunc scanCallback;
    s32 sendBufferSize;
    s32 recvBufferSize;
    u16 channel;
    u16 autoConnect;
    int state;
    int connectionType;
    WirelessManagerRecvFunc recvFunc;

    // clang-format off
    BOOL (* unusedCallback_1390)(WMStartParentCallback *);
    // clang-format on

    WirelessManagerGGIDScanFunc ggidScanCallback;
    WirelessManagerConnectFunc disconnectCallback;
    WirelessManagerConnectFunc connectCallback;
    u16 aid; // machine id. 0 for the server, 1~7 for clients
    u16 connectedBitmap; // bitmap of (1 << aid) for connected machines
    int errorCode;
    u8 numConnectionsMax;
    u8 pauseConnectionClient; // if this WirelessManager is a Client that has disconnected
    u32 rand;
    u16 measureChannel;
    u16 measureChannelBusyRatio;
    u16 leastUsedChannelBitmap;
    u8 pauseConnection;
    u8 pauseConnectSystem;
    u8 setEntry;
    u8 sentBeaconCount;
} WirelessManager;

typedef struct WirelessManagerStatics {
    u8 unk_00[4];
    WirelessManager *sWirelessManager;
} WirelessManagerStatics;

extern WirelessManagerStatics UNK_021C59D8;

#endif /* DP_NOTWIN_WIRELESS_MANAGER_DP_H */
BOOL WirelessManager_InitializeWM(void);

BOOL WirelessManager_Initialize_DP(void *heap, BOOL isNotListening)
{
    uintptr_t heapAddress = (uintptr_t)heap;

    if (heapAddress % 32) {
        heapAddress += 32 - (heapAddress % 32);
    }

    UNK_021C59D8.sWirelessManager = (WirelessManager *)heapAddress;
    UNK_021C59D8.sWirelessManager->recvBufferSize = 0;
    UNK_021C59D8.sWirelessManager->sendBufferSize = 0;
    UNK_021C59D8.sWirelessManager->recvFunc = NULL;
    UNK_021C59D8.sWirelessManager->aid = 0;
    UNK_021C59D8.sWirelessManager->connectedBitmap = 1;
    UNK_021C59D8.sWirelessManager->errorCode = WM_ERRCODE_SUCCESS;
    UNK_021C59D8.sWirelessManager->state = WIRELESS_STATE_STOP;
    UNK_021C59D8.sWirelessManager->parentParam.userGameInfo = NULL;
    UNK_021C59D8.sWirelessManager->parentParam.userGameInfoLength = 0;
    UNK_021C59D8.sWirelessManager->unusedCallback_1390 = NULL;
    UNK_021C59D8.sWirelessManager->numConnectionsMax = (7 + 1);
    UNK_021C59D8.sWirelessManager->pauseConnectionClient = FALSE;
    UNK_021C59D8.sWirelessManager->pauseConnection = 0;

    if (!WirelessManager_InitializeWM()) {
        return FALSE;
    }

    return TRUE;
}
