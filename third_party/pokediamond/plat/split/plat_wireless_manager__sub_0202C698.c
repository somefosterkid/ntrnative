#include "wireless_manager.h"

#include <nitro.h>
#include <nitro/cht.h>
#include <nitro/wm.h>
#include <string.h>

#include "constants/communication/comm_error.h"

#include "struct_defs/struct_0203330C.h"

#include "comm_manager.h"
#include "unk_0203266C.h"

/**
 * @struct WirelessManager
 * @brief Wrapper struct for NitroSDK's wm.c
 *
 * WirelessManager is treated as a static class and
 * serves as a wrapper for the NitroSDK's wireless manager
 * (shortened to wm.c).
 */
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

void include_unk_021C07A8(void);
static void WirelessManager_InidcateCallback(void *callback);
static BOOL WirelessManager_InitializeWM(BOOL isNotListening);
static void WirelessManager_FinishInitializeWM(void *callback);
static u16 WirelessManager_MeasureChannel(u16 chanel);
static void WirelessManager_FinishMeasureChannel(void *callback);
static WMErrCode WirelessManager_MeasureChannelInternal(WMCallbackFunc callback, u16 port);
static s16 WirelessManager_GetRandomChannel(u16 bitmap);
static BOOL WirelessManager_SetParentParameter(void);
static void WirelessManager_FinishSetParentParameter(void *callback);
static BOOL WirelessManager_StartServer(void);
static void WirelessManager_FinishStartServer(void *callback);
static BOOL WirelessManager_StartMPServer(void);
static void WirelessManager_FinishStartMPServer(void *callback);
BOOL WirelessManager_StartScan(void);
void WirelessManager_FinishStartScan(void *callback);
BOOL WirelessManager_EndScan(void);
static void WirelessManager_FinishEndScan(void *callback);
static BOOL WirelessManager_StartClient(void);
static void WirelessManager_FinishStartClient(void *callback);
static BOOL WirelessManager_StartMPClient(void);
static void WirelessManager_FinishStartMPClient(void *callback);
static BOOL WirelessManager_SendMPMessage(void *message, u16 size, int port, WirelessManagerSendFunc callback);
static void WirelessManager_FinishSendMPMessage(void *callback);
static void WirelessManager_RecvMessageCallback(void *callback);
static BOOL WirelessManager_EndMPServer(void);
static void WirelessManager_FinishEndMPServer(void *callback);
static BOOL WirelessManager_EndServer(void);
static void WirelessManager_FinishEndServer(void *callback);
static BOOL WirelessManager_EndMPClient(void);
static void WirelessManager_FinishEndMPClient(void *callback);
static BOOL WirelessManager_DisconnectClient(void);
static void WirelessManager_FinishDisconnectClient(void *callback);
static void WirelessManager_FinishEnd(void *callback);
static BOOL WirelessManager_ResetInternal(void);
static void WirelessManager_FinishResetInternal(void *callback);
static u16 WirelessManager_GetNumConnected(void);

/* dp81: D/P keeps this TU's statics in one .bss block at UNK_021C59D8 (the unk_ gaps are other statics of D/P's TU) */
extern struct DPStatics_UNK_021C59D8 {
    unsigned char unk_00[4];
    WirelessManager *sWirelessManager;
} UNK_021C59D8;

static void (*Unk_021C07A8)(const char *, ...) = NULL;

void include_unk_021C07A8(void);

/**
 * @param Sets WirelessManager's state to the given WirelessManagerState
 *
 * @param state
 */
void WirelessManager_SetState(int state);

/**
 * @brief Sets WirelessManager's errorCode to the given NitroSDK WMErrCode or Pokeplatinum ExtendedWMErrCode enum
 *
 * @param errorCode
 */
void WirelessManager_SetErrorCode(int errorCode);

/**
 * @brief Sets the internal WM parent parameter before WirelessManager gets started as a server.
 *
 * @return TRUE if there is no error while setting the parent parameter
 */
BOOL WirelessManager_SetParentParameter(void);

/**
 * @brief Callback used when the WM_SetParentParameter asynchronous process completes
 *
 * @param wm_callback
 */
void WirelessManager_FinishSetParentParameter(void *wm_callback);

/**
 * @brief Starts the internal WM process as a parent/server
 *
 * @return TRUE if there is no issue starting the server
 */
BOOL WirelessManager_StartServer(void);

/**
 * @brief Callback used when the WM_StartParent asynchronous process completes.
 *
 * @param wm_startparentcallback
 */
void WirelessManager_FinishStartServer(void *wm_startparentcallback);

/**
 * @brief Starts the internal MP_PARENT process
 *
 * @return TRUE if there is no error while starting the MP
 */
BOOL WirelessManager_StartMPServer(void);

/**
 * @brief Callback used when the server's WM_StartMP asynchronous process completes.
 *
 * @param wm_startmpcallback
 */
void WirelessManager_FinishStartMPServer(void *wm_startmpcallback);

/**
 * @brief Ends the internal MP_PARENT process
 *
 * @return TRUE if there is no error ending the MP
 */
BOOL WirelessManager_EndMPServer(void);

/**
 * @brief Callback used when the server's WM_EndMP asynchronous process completes.
 *
 * @param wm_callback
 */
void WirelessManager_FinishEndMPServer(void *wm_callback);

/**
 * @brief Ends the internal WM parent process
 *
 * @return TRUE if there is no error while ending the server
 */
BOOL WirelessManager_EndServer(void);

/**
 * @brief Callback used when the WM_EndParent asynchronous process completes.
 *
 * @param wm_callback
 */
void WirelessManager_FinishEndServer(void *wm_callback);

/**
 * @brief Initializes the Wireless Manager as a client and starts the scan process. Automatically connects to a Server when found.
 *
 * @param connectionType
 * @param macAddress
 * @param channel
 *
 * @return TRUE if there is no error while starting the scan
 */
BOOL WirelessManager_ConnectClientAuto(int connectionType, const u8 *macAddress, u16 channel);

/**
 * @brief Initializes the Wireless Manager as a client and starts the scan process with a given callback.
 *
 * @param scanCallback
 * @param macAddress
 * @param channel
 *
 * @return TRUE if there is no error while starting the scan
 */
BOOL WirelessManager_ConnectClientScanCallback(WirelessManagerScanFunc scanCallback, const u8 *macAddress, u16 channel);

/**
 * @brief Starts the internal WM scan process
 *
 * @return TRUE if there is no error while starting the scan
 */
BOOL WirelessManager_StartScan(void);

/**
 * @brief Callback used when the WM_StartScan asynchronous process completes. Restarts the scan if necessary.
 */
void WirelessManager_FinishStartScan(void *wm_startscancallback)
{
    WMstartScanCallback *callback = (WMstartScanCallback *)wm_startscancallback;

    if (callback->errcode != WM_ERRCODE_SUCCESS) {
        WirelessManager_SetErrorCode(callback->errcode);
        WirelessManager_SetState(WIRELESS_STATE_ERROR);
        return;
    }

    if (UNK_021C59D8.sWirelessManager->state != WIRELESS_STATE_SCAN) {
        UNK_021C59D8.sWirelessManager->autoConnect = FALSE;

        if (!WirelessManager_EndScan()) {
            WirelessManager_SetState(WIRELESS_STATE_ERROR);
        }

        return;
    }

    switch (callback->state) {
    case WM_STATECODE_SCAN_START:
        return;
    case WM_STATECODE_PARENT_NOT_FOUND:
        break;
    case WM_STATECODE_PARENT_FOUND:

        DC_InvalidateRange(&UNK_021C59D8.sWirelessManager->bssDesc, sizeof(WMbssDesc));

        if ((UNK_021C59D8.sWirelessManager->ggidScanCallback != NULL) && (callback->gameInfoLength >= 8)) {
            UnkStruct_0203330C *v1 = (UnkStruct_0203330C *)callback->gameInfo.userGameInfo;

            UNK_021C59D8.sWirelessManager->ggidScanCallback(callback->gameInfo.ggid, v1->unk_04);
        }

        if ((callback->gameInfoLength < 8) || (callback->gameInfo.ggid != UNK_021C59D8.sWirelessManager->parentParam.ggid)) {
            break;
        }

        if ((callback->gameInfo.gameNameCount_attribute & (WM_ATTR_FLAG_ENTRY | WM_ATTR_FLAG_MB)) != WM_ATTR_FLAG_ENTRY) {
            break;
        }

        if (UNK_021C59D8.sWirelessManager->scanCallback != NULL) {
            UNK_021C59D8.sWirelessManager->scanCallback(&UNK_021C59D8.sWirelessManager->bssDesc);
        }

        if (UNK_021C59D8.sWirelessManager->autoConnect) {
            if (!WirelessManager_EndScan()) {
                WirelessManager_SetState(WIRELESS_STATE_ERROR);
            }

            return;
        }
        break;
    }

    if (!WirelessManager_StartScan()) {
        WirelessManager_SetState(WIRELESS_STATE_ERROR);
    }
}

/**
 * @brief Changes the WirelessManager state to stop scanning.
 *
 * @return TRUE if the WirelessManager was in WIRELESS_STATE_SCAN, FALSE otherwise.
 */
BOOL WirelessManager_StopScan(void)
{
    if (UNK_021C59D8.sWirelessManager->state != WIRELESS_STATE_SCAN) {
        return FALSE;
    }

    WirelessManager_SetState(WIRELESS_STATE_BUSY);
    return TRUE;
}

/**
 * @brief Ends the internal WM scan process.
 *
 * @return TRUE if there was no error while ending the scan
 */
BOOL WirelessManager_EndScan(void);

/**
 * @brief Callback used when the WM_EndScan asynchronous process completes.
 *
 * @param wm_callback
 */
void WirelessManager_FinishEndScan(void *wm_callback);

/**
 * @brief Starts the internal WM as a client/child
 *
 * @return TRUE if there was no issue starting the connection process or if the client is already connected
 */
BOOL WirelessManager_StartClient(void);

/**
 * @brief Callback used when the Client's WM_StartConnectEx asynchronous process completes.
 */
void WirelessManager_FinishStartClient(void *wm_connectcallback);

/**
 * @brief Starts the internal MP_CHILD process.
 *
 * @return TRUE if there was no error while starting the MP_CHILD process.
 */
BOOL WirelessManager_StartMPClient(void);

/**
 * @brief Callback used when the Client's WM_StartMP asynchronous process completes.
 *
 * @param wm_startmpcallback
 */
void WirelessManager_FinishStartMPClient(void *wm_startmpcallback);

/**
 * @brief Ends the internal MP_CHILD process
 *
 * @return TRUE if there is no error while ending the MP
 */
BOOL WirelessManager_EndMPClient(void);

/**
 * @brief Callback used when the Client's WM_EndMP asynchronous process completes.
 *
 * @param wm_callback
 */
void WirelessManager_FinishEndMPClient(void *wm_callback);

/**
 * @brief Disconnects the internal wm client.
 *
 * @return TRUE if there was no error while disconnecting
 */
BOOL WirelessManager_DisconnectClient(void);

/**
 * @brief Callback used when the Client's WM_Disconnect asynchronous process completes.
 *
 * @param wm_callback
 */
void WirelessManager_FinishDisconnectClient(void *wm_callback);

/**
 * @brief Resets the internal WM
 *
 * @return TRUE if there were no errors while reseting.
 */
BOOL WirelessManager_ResetInternal(void);

/**
 * @brief Callback used when the WM_Reset asynchronous process completes.
 *
 * @param wm_callback
 */
void WirelessManager_FinishResetInternal(void *wm_callback);

/**
 * @brief Send a message to a given port with a send callback functions
 *
 * @return TRUE if there was no error while sending the message
 */
BOOL WirelessManager_SendMPMessage(void *message, u16 size, int port, WirelessManagerSendFunc sendCallback);

/**
 * @brief Callback used when the WM_SetMPDataToPortEx asynchronous process completes.
 *
 * @param wm_portsendcallback
 */
void WirelessManager_FinishSendMPMessage(void *wm_portsendcallback);

/**
 * @brief Callback set with WM_SetPortCallback to receive messages
 *
 * @param wm_portrecvcallback
 */
void WirelessManager_RecvMessageCallback(void *wm_portrecvcallback);

/**
 * @brief Callback used when the WM_End asynchronous process completes
 *
 * @param wm_callback
 */
void WirelessManager_FinishEnd(void *wm_callback);

/**
 * @brief Sets the WirelessManager's parentParam.ggid
 */
void WirelessManager_SetParentParamGGID(u32 ggid);

/**
 * @brief Sets the WirelessManager's parentParam userGameInfo and userGameInfoLength
 *
 * @param userGameInfo
 * @param size
 */
void WirelessManager_SetParentParamGameInfoAndLength(u16 *userGameInfo, u16 size);

/**
 * @brief Gets the connectedBitmap
 *
 * @return sWirelessManager->connectedBitmap
 */
u16 WirelessManager_GetConnectedBitmap(void);

/**
 * @brief Gets the number of connected machines
 *
 * @return Number of 1s in sWirelessManager->connectedBitmap
 */
u16 WirelessManager_GetNumConnected(void);

/**
 * @brief Gets the current WirelessManagerState
 *
 * @return sWirelessManager->state, using the enum WirelessManagerState
 */
int WirelessManager_GetState(void);

/**
 * @brief Gets the current error code
 *
 * @return sWirelessManager->errorCode, using either the enum WMErrCode or ExtendedWMErrCode
 */
int WirelessManager_GetErrorCode(void);

/**
 * @brief Starts the internal process to measure the signal strength of each channel, starting a channel 1
 *
 * @return TRUE if there were no issues while measuring the channels
 */
BOOL WirelessManager_StartMeasureChannel(void);

/**
 * @brief Measures the signal strength of the given channel
 *
 * @return errorCode as returned by WM_MeasureChannel
 */
u16 WirelessManager_MeasureChannel(u16 channel);

/**
 * @brief Callbacked used when the WM_MeasureChannel asynchronous process completes
 *
 * @param wm_measurechannelcallback
 */
void WirelessManager_FinishMeasureChannel(void *wm_measurechannelcallback);

/**
 * @brief Wrapper for WM_MeasureChannel
 *
 * @param wm_callback
 * @param channel
 *
 * @return WMErrCode as returned by WM_MeasureChannel
 */
WMErrCode WirelessManager_MeasureChannelInternal(WMCallbackFunc callback, u16 channel);
/**
 * @brief Sets the measured channel to a least utilized channel and returns the value
 *
 * @return sWirelessManager->measureChannel, after settting it
 */
u16 WirelessManager_GetMeasureChannel(void);

/**
 * @brief Gets a random channel from among channels in the bitmap
 *
 * @return A random channel in the bitmap. 0 if none is found.
 */
s16 WirelessManager_GetRandomChannel(u16 bitmap);

/**
 * @brief Initializes sWirelessManager with default params
 *
 * @param heap
 * @param isNotListening
 *
 * @return TRUE if initialization is successful
 */
BOOL WirelessManager_Initialize(void *heap, BOOL isNotListening);

/**
 * @brief Gets allocated heap size for sWirelessManager
 *
 * @return sizeof(WirelessManager) + 32
 */
int WirelessManager_GetHeapSize(void);

/**
 * @brief WM indicator callback for WM_SetIndCallback
 *
 * @param wm_callback
 */
void WirelessManager_InidcateCallback(void *wm_callback);

/**
 * @brief Initializes the internal WM (for listening if isNotListening is FALSE)
 *
 * @param isNotListening
 *
 * @return TRUE if there was no error while running WM_Initialize or WM_InitializeForListening
 */
BOOL WirelessManager_InitializeWM(BOOL isNotListening);

/**
 * @brief Callback used when the WM_Initialize(ForListening) asynchronous process completes.
 *
 * @param wm_callback
 */
void WirelessManager_FinishInitializeWM(void *wm_callback);

/**
 * @brief Deadstripped. Callback used when the WM_SetLifeTime asynchronous process completes.
 *
 * @param wm_callback
 */
void WirelessManager_FinishSetLifeTime(void *wm_callback);

/**
 * @brief Initializes the WirelessManager as a server and broadcasts a beacon for clients to connect to.
 *
 * @param connectionType
 * @param tgid
 * @param channel
 * @param maxEntry
 * @param beaconPeriod
 * @param entryFlag
 *
 * @return TRUE if the initialization process begins without error
 */
BOOL WirelessManager_ConnectServer(int connectionType, u16 tgid, u16 channel, u16 maxEntry, u16 beaconPeriod, BOOL entryFlag);

/**
 * @brief Initializes the WirelessManager as a client and begins scanning for servers using the data in bssDesc as a parameter.
 *
 * @param connectionType
 * @param bssDesc
 *
 * @return TRUE if the initialization process begins without error
 */
BOOL WirelessManager_ConnectClient(int connectionType, WMBssDesc *bssDesc);

/**
 * @brief Sets the receive function on a given port
 *
 * @param recvFunction
 * @param port
 */
void WirelessManager_SetRecvFunction(WirelessManagerRecvFunc recvFunction, int port);

/**
 * @brief Sends a message to a given port
 *
 * @param message
 * @param size
 * @param port
 * @param sendCallback
 *
 * @return TRUE if there were no issues in the SendMPMessage process
 */
BOOL WirelessManager_SendMessage(void *message, u16 size, int port, WirelessManagerSendFunc callback);

/**
 * @brief Resets the internal WM. Hangs if scanning.
 */
void WirelessManager_Reset(void);

/**
 * @brief Ends the internal MP process and resets the WirelessManager
 */
void WirelessManager_Finalize(void);

/**
 * @brief Ends the internal WM
 *
 * @return TRUE if there is no issue in the ending process.
 */
BOOL WirelessManager_End(void);

/**
 * @brief Gets the WirelessManager's AID
 *
 * @return sWirelessManager->aid
 */
u16 WirelessManager_GetAID(void);

/**
 * @brief Sets the max number of connections
 *
 * @param numConnectionsMax
 */
void WirelessManager_SetMaxNumConnections(int numConnectionsMax);

/**
 * @brief Checks if the WirelessManager is idle.
 *
 * @return sWirelessManager->state == WIRELESS_STATE_IDLE
 */
BOOL WirelessManager_IsIdle(void);

/**
 * @brief Checks if the WirelessManager is busy.
 *
 * @return sWirelessManager->state == WIRELESS_STATE_BUSY
 */
BOOL WirelessManager_IsBusy(void);

/**
 * @brief Checks if the WirelessManager is erroring.
 *
 * @return sWirelessManager->state == WIRELESS_STATE_ERROR
 */
BOOL WirelessManager_IsError(void);

/**
 * @brief Checks if the WirelessManager is scanning.
 *
 * @return sWirelessManager->state == WIRELESS_STATE_SCAN
 */
BOOL WirelessManager_IsScanning(void);

/**
 * @brief Sets the internal WM GameInfo
 *
 * @param buffer
 * @param size
 * @param ggid
 * @param tgid
 */
void WirelessManager_SetGameInfo(void *buffer, int size, int ggid, int tgid);

/**
 * @brief Callback used when the WM_SetEntry asynchronous process completes. Sets setEntry to TRUE on success.
 *
 * @param wm_callback
 */
void WirelessManager_FinishSetEntry(void *wm_callback);

/**
 * @brief Sets whether or not the WirelessManager can connect to clients
 *
 * @param enable
 *
 * @return TRUE if WM_SetEntry has no errors.
 */
BOOL WirelessManager_SetEntry(BOOL enable);

/**
 * @brief Checks if all beacons have been sent by the server.
 *
 * @return sWirelessManager->sentBeaconCount >= 6
 */
BOOL WirelessManager_ServerSentAllBeacons(void);

/**
 * @brief Resets the beacon sent count used by the Server
 */
void WirelessManager_ResetBeaconSentCount(void);

/**
 * @brief Sets the ggidScanCallback
 *
 * @param callback
 */
void WirelessManager_SetGGIDScanCallback(WirelessManagerGGIDScanFunc callback);

/**
 * @brief Sets the disconnectCallback
 *
 * @param callback
 */
void WirelessManager_SetDisconnectCallback(WirelessManagerConnectFunc callback);

/**
 * @brief Sets the connectCallback
 *
 * @param callback
 */
void WirelessManager_SetConnectCallback(WirelessManagerConnectFunc callback);

/**
 * @brief Pauses or unpauses the connection
 *
 * @param pause
 */
void WirelessManager_SetPauseConnection(BOOL pause);

/**
 * @brief Gets whether the connection is currently paused
 *
 * @return sWirelessManager->pauseConnection
 */
BOOL WirelessManager_GetPauseConnection(void);

/**
 * @brief Sets whether the system is paused
 *
 * @param pause
 */
void WirelessManager_SetPauseConnectionSystem(BOOL pause);

/**
 * @brief Sets whether the client is paused. WirelessManager must be initialized as a client for this to do anything.
 *
 * @param pause
 */
void WirelessManager_SetPauseClientConnection(BOOL pause);
