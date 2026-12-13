#include "comm_manager.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "constants/communication/comm_available_connections.h"
#include "constants/communication/comm_error.h"
#include "constants/communication/comm_type.h"
#include "constants/net.h"

#include "nintendo_wfc/main.h"
#include "overlay065/struct_ov65_0222F6EC.h"
#include "overlay066/ov66_022324F0.h"

#include "battle_regulation.h"
#include "bg_window.h"
#include "communication_information.h"
#include "communication_system.h"
#include "heap.h"
#include "network_icon.h"
#include "save_player.h"
#include "savedata.h"
#include "sound_playback.h"
#include "system.h"
#include "trainer_info.h"
#include "unk_0203266C.h"
#include "unk_02032798.h"
#include "unk_02033200.h"
#include "unk_02039814.h"
#include "wireless_manager.h"

typedef void (*CommTaskFunc)(void);

typedef struct {
    void *unk_00;
    u8 party[6];
    MATHRandContext32 rand;
    CommTaskFunc task;
    SaveData *saveData;
    TrainerInfo *trainerInfo;
    const BattleRegulation *battleRegulation;
    UnkStruct_ov65_0222F6EC unk_34;
    int timer;
    u16 retryConnectionAttempts;
    u8 maxNumConnection;
    u8 connectedCount;
    u8 unionConnectState;
    u8 connectionID;
    u8 commType;
    u8 contestRegulation; // double check when documenting unk_02033200.c (replace.sh should hit this when renaming the file)
    u8 unk_4C;
    s8 wifiTarget;
    u8 unk_4E;
    u8 errorDisconnect;
    u8 errorUnknown_50;
    u8 globalWifi;
    u8 resetType;
    u8 pauseUnion;
    u8 availableConnections;
    u8 initializeAsServer; // always FALSE
    u8 unk_56;
    u8 doNotConnectUnderground;
    u8 disconnectedWifi;
    u8 commError;
    u8 pauseUnderground;
    const void *unk_5C;
    u8 plazaLoginSuccess;
    u8 unk_61[3];
} CommunicationManager;

static void CommManager_SetTask(CommTaskFunc task, int timer);
static void CommTask_StartUnderground(void);
static void CommTask_ReinitUndergroundClient(void);
static void CommTask_ReinitUnderground(void);
static void CommTask_SearchUndergroundClient(void);
static void CommTask_ForceConnectUndergroundClient(void);
static void CommTask_ConnectingUndergroundClient(void);
static void CommTask_ConnectUndergroundClient(void);
static void CommTask_ResetUnderground(void);
static void CommTask_ResetUndergroundServer(void);
static void CommTask_ResetUndergroundClient(void);
static void CommTask_InitUndergroundServer(void);
static void CommTask_WaitUndergroundServer(void);
static void CommTask_InitConnectUndergroundServer(void);
static void CommTask_ConnectUndergroundServer(void);
static void CommManager_EndConnectionUnderground(void);
static void CommTask_RestartSecretBase(void);
static void CommTask_StartBattleServer(void);
static void CommTask_WaitBattleServer(void);
static void CommTask_ConnectingBattleServer(void);
static void CommTask_StartBattleClient(void);
static void CommTask_ScanBattleClient(void);
static void CommTask_ConnectBattleClient(void);
static void CommTask_ConnectingBattleClient(void);
static void CommTask_WaitBattleClient(void);
static void CommTask_RetryBattleClient(void);
static void CommTask_ReinitBattleClient(void);
static void CommTask_ResetBattleClient(void);
static void CommTask_ReconnectBattleClient(void);
static void CommTask_StartUndergroundWifiClient(void);
static void CommTask_StartUnion(void);
static void CommTask_SearchUnionClient(void);
static void CommTask_EndUnionClient(void);
static void CommTask_InitializeServerUnion(void);
static void CommTask_WaitUnionServer(void);
static void CommTask_RestartUnionClient(void);
static void CommTask_ConnectUnionClient(void);
static void CommTask_StartForceConnectUnion1(void);
static void CommTask_StartForceConnectUnion2(void);
static void CommTask_ForceConnectUnion(void);
static void CommTask_ConnectingUnionClient(void);
static void CommTask_SucceededConnectUnionClient(void);
void CommTask_FailedConnectUnionClient(void);
static void CommTask_ResetUnionClient(void);
static void CommTask_ConnectUnionServer(void);
static void CommTask_PauseUnionServer(void);
static void CommTask_StartRandomBattleServer(void);
static void CommTask_StartRandomBattleClient(void);
void CommTask_None(void);
static void CommTask_End(void);
static void CommTask_WaitEndConnectionUnionClient(void);
static void CommTask_EndConnectionUnionClient(void);
static void CommTask_EndConnection(void);
static void CommTask_WifiBattleLogin(void);
static void CommTask_LogoutWifi(void);
static void CommTask_StartWifiPlaza(void);
static void CommTask_LogInWifiPlaza(void);
static void CommTask_ConnectWifiPlaza(void);
static void CommTask_LogoutWifiPlaza(void);
static void CommTask_WaitLogoutWifiPlaza(void);
static void CommTask_WifiPlazaError(void);
static void CommTask_ConnectWifiPlazaP2P(void);
static void CommTask_WaitWifiPlazaMatchServerP2P(void);
static void CommTask_DisconnectWifiPlazaP2P(void);
static void CommTask_WifiPlazaTimeout(void);
static BOOL CommManager_ProcessWifiPlazaDWCError(int param0);
static BOOL CommManager_UpdateWifiPlaza(void);
static BOOL CommManager_UpdateWifiPlazaCommon(void);
static BOOL CommManager_UpdateWifiPlazaMatchmaking(u32 *param0);
static void CommTask_StartDrawClient(void);
static void CommTask_InitDrawClient(void);
static void CommTask_ConnectDraw(void);
static void CommTask_ConnectingDraw(void);

extern CommunicationManager *sCommMan;
extern u8 sFreakConfirmationMessage[1];
extern u8 sGameConfirmationMessage[1];
extern u8 sFullConfirmationMessage[1];

/**
 * @brief Initializes sCommMan with the given commType
 *
 * @param SaveData
 * @param commType
 */
void CommManager_Initialize(SaveData *saveData, int commType);

/**
 * @brief Frees sCommMan, if it exists
 */
void CommManager_Free(void);

/**
 * @brief Checks if sCommMan is initialized
 *
 * @return TRUE if sCommMan is not NULL
 */
BOOL CommManager_IsInitialized(void);

/**
 * @brief Initializes the Communication Manager for Underground play
 */
void CommManager_StartUnderground(SaveData *saveData);

/**
 * @brief Shuts down and ends the Communication Manager for Underground play
 */
void CommManager_EndUnderground(void);

/**
 * @brief Resets the Commmunication Manager for the underground
 */
void CommManager_ResetUnderground(void);

/**
 * @brief Sets a flag to pause underground connection that pauses the client search process
 *
 * @param pause
 */
void CommManager_SetPauseUnderground(BOOL pause);

/**
 * @brief Resets the Communication Manager as a server for the underground
 */
void CommManager_ResetUndergroundServer(void);

/**
 * @brief Checks if the current CommManager task is an underground connecting task. Unused
 *
 * @return TRUE if the current sCommMan->task is CommTask_ConnectUndergroundClient or CommTask_ConnectUndergroundServer
 */
BOOL CommManager_IsConnectingUnderground(void);

/**
 * @brief Closes the secret base and switches to single player underground mode
 */
void CommManager_CloseSecretBase(void);

/**
 * @brief Sets a flag that prevents the CommManager from connecting after initializing for the underground
 */
void CommManager_SetDoNotConnectUndergroundFlag(void);

/**
 * @brief Reopens the underground secret base to Wireless/Online play
 */
void CommManager_ReopenSecretBase(void);

/**
 * @brief Initializes the Communication Manager for battles as a server
 *
 * @param saveData
 * @param commType
 * @param contestRegulation
 * @param battleRegulation
 * @param unusedBool
 */
void CommManager_StartBattleServer(SaveData *saveData, int commType, int contestRegulation, const BattleRegulation *battleRegulation, BOOL unusedBool);

/**
 * @brief Initializes the Communication Manager for battles as a client
 *
 * @param saveData
 * @param commType
 * @param contestRegulation
 * @param battleRegulation
 * @param unusedBool
 */
void CommManager_StartBattleClient(SaveData *saveData, int commType, int contestRegulation, const BattleRegulation *battleRegulation, BOOL unusedBool);

/**
 * @brief Connects a client to the battle with the given connectionID
 *
 * @param connectionID
 */
void CommManager_ConnectBattleClient(int connectionID);

/**
 * @brief Resets the communication system and manager for battles for the client
 */
void CommManager_ResetBattleClient(void);

/**
 * @brief Ends the communication for battles
 */
void CommManager_EndBattle(void);

/**
 * @brief Calls WirelessManager_SetEntry(entry)
 *
 * @param entry
 */
void CommManager_SetWirelessEntry(BOOL entry);

/**
 * @brief Checks if the current CommManager task is a battle waiting task.
 *
 * @return TRUE if the current sCommMan->task is CommTask_WaitBattleServer or CommTask_WaitBattleClient
 */
BOOL CommManager_IsWaitingBattle(void);

/**
 * @brief Initializes the Communication Manager for Union play
 *
 * @param saveData
 */
void CommManager_StartUnion(SaveData *saveData);

/**
 * @brief Connect to the union with the given connectionID
 *
 * @param connectionID
 */
void CommManager_ConnectUnion(int connectionID);

/**
 * @brief Checks if the current CommManager task is the union client connection success task
 *
 * @return TRUE if the task is CommTask_SucceededConnectUnionClient, -1 if sCommMan isn't initialized or the current task is CommTask_FailedConnectUnionClient, FALSE otherwise
 */
int CommManager_IsConnectedUnionClientSuccess(void);

/**
 * @brief Checks if the current CommManager task is the union server connect task
 *
 * @return TRUE if the task is CommTask_ConnectUnionServer, FALSE otherwise or if sCommMan isn't initialized or the current task
 */
BOOL CommManager_IsConnectUnionServer(void);

/**
 * @brief Restarts the search for clients in the union and resets the connection
 */
void CommManager_UnionRestartSearch(void);

/**
 * @brief Checks if the Comm Manager has restarted successfully for Union play
 *
 * @return TRUE when sCommMan is NULL or when the current task is not CommTask_EndUnionClient
 */
BOOL CommManager_UnionRestartSuccess(void);

/**
 * @brief Starts the Communication Manager end connection task for union play
 */
void CommManager_ExitUnion(void);

/**
 * @brief Pauses the client connection to the server for union play
 */
void CommManager_PauseUnionClient(void);

/**
 * @brief Pauses the server connection to the clients for union play
 */
void CommManager_PauseUnionServer(void);

/**
 * @brief Sets sCommMan->commType to COMM_TYPE_UNION_APP
 */
void CommManager_SetState_UnionApp(void);

/**
 * @brief Sets sCommMan->commType to COMM_TYPE_UNION
 */
void CommManager_SetState_Union(void);

/**
 * @brief Initializes the Communication Manager as a server to play a battle against a random opponent
 *
 * @param saveData
 * @param commType
 */
void CommManager_StartRandomBattleServer(SaveData *saveData, int commType);

/**
 * @brief Initializes the Communication Manager as a client to play a battle against a random opponent
 *
 * @param saveData
 * @param commType
 */
void CommManager_StartRandomBattleClient(SaveData *saveData, int commType);

/**
 * @brief Calls the current task function and updates the network icon
 */
void CommManager_Update(void);

/**
 * @brief Sets the Communication Manager's current task and timer
 *
 * @param task
 * @param timer
 */
void CommManager_SetTask(CommTaskFunc task, int timer);

/**
 * @brief Starts the Underground process
 */
void CommTask_StartUnderground(void);

/**
 * @brief Reinitializes the Communication Manager for underground play
 */
void CommTask_ReinitUnderground(void);

/**
 * @brief Reinitializes the Communication Manager for underground play. Only allows the Communication Manager to be initialized as a client.
 */
void CommTask_ReinitUndergroundClient(void);

/**
 * @brief Task indicating the client is searching for servers to connect to for underground play
 */
void CommTask_SearchUndergroundClient(void);

/**
 * @brief Forcibly opens an underground connection by connecting a client to a found server or restarting the Communication Manager as a server if that isn't possible
 */
void CommTask_ForceConnectUndergroundClient(void);

/**
 * @brief Task indicating the client is connecting to a server for underground play
 */
void CommTask_ConnectingUndergroundClient(void);

/**
 * @brief Switches to a server mode and initializes the Communication Manager as a server
 */
void CommTask_ResetUndergroundServer(void);

/**
 * @brief Switches to a client mode and initializes the Communication Manager as a client
 */
void CommTask_ResetUndergroundClient(void);

/**
 * @brief Initializes the Communication Manager as a server for underground play
 */
void CommTask_InitUndergroundServer(void);

/**
 * @brief Wait task for the server for underground play. Times out if no clients connect.
 */
void CommTask_WaitUndergroundServer(void);

/**
 * @brief Initializes all server variables for underground play as a server.
 */
void CommTask_InitConnectUndergroundServer(void);

/**
 * @brief State task to indicate the Communication Manager is connected as a server for underground play. Does nothing when called.
 */
void CommTask_ConnectUndergroundServer(void);

/**
 * @brief State task to indicate the Communication Manager is connected as a client for underground play. Does nothing when called.
 */
void CommTask_ConnectUndergroundClient(void);

/**
 * @brief Starts a secret base connection. Only one person is allowed in the secret base at a time.
 */
void CommTask_StartSecretBase(void);

/**
 * @brief Restarts a secret base connection and the communication system
 */
void CommTask_RestartSecretBase(void);

/**
 * @brief Starts the Communication Manager for underground online play as a client
 */
void CommTask_StartUndergroundWifiClient(void);

/**
 * @brief Resets and reinitializes the communication manager for underground play
 */
void CommTask_ResetUnderground(void);

/**
 * @brief Initializes the communication manager for battles as a server
 */
void CommTask_StartBattleServer(void);

/**
 * @brief Task that indicates the Communication Manager is connecting to a battle as a server
 */
void CommTask_ConnectingBattleServer(void);

/**
 * @brief Task that indicates the Communication Manager is waiting during battle as a server
 */
void CommTask_WaitBattleServer(void);

/**
 * @brief Initializes the Communication Manager and System as a client for battles
 */
void CommTask_StartBattleClient(void);

/**
 * @brief Task that indicates the client is scanning for servers to connect to for battles
 */
void CommTask_ScanBattleClient(void);

/**
 * @brief Begins connecting the client for battles
 */
void CommTask_ConnectBattleClient(void);

/**
 * @brief Task that indicates the Communication Manager is connecting to a battle as a client
 */
void CommTask_ConnectingBattleClient(void);

/**
 * @brief Resets the client's connection for battles
 */
void CommTask_ResetBattleClient(void);

/**
 * @brief Task that indicates the Communication Manager is attempting to reconnect during battle as a client.
 */
void CommTask_ReconnectBattleClient(void);

/**
 * @brief Task that indicates the Communication Manager is waiting during battle as a client
 */
void CommTask_WaitBattleClient(void);

/**
 * @brief Attempts to retry the connection for the battle client
 */
void CommTask_RetryBattleClient(void);

/**
 * @brief Task that indicates the Communication Manager is trying to reconnect during battle as a client, reinitializes the client if it fails
 */
void CommTask_ReinitBattleClient(void);

/**
 * @brief Blank task, does nothing when called
 */
void CommTask_None(void)
{
    return;
}

/**
 * @brief Deletes the Communication Manager after the connection ended
 */
void CommTask_End(void);

/**
 * @brief Calls the end connection function for underground connections
 */
void CommManager_EndConnectionUnderground(void);

/**
 * @brief Wait task to end the client's connection to the union
 */
void CommTask_WaitEndConnectionUnionClient(void);

/**
 * @brief Task to end the client's connection to the union, without wait
 */
void CommTask_EndConnectionUnionClient(void);

/**
 * @brief Handles ending the connection and deletes the Communication System
 */
void CommTask_EndConnection(void);

/**
 * @brief Task to initialize sCommMan for Union play
 */
void CommTask_StartUnion(void);

/**
 * @brief Searches for parents to connect to as a client for union play, initializes as a server if none are found
 */
void CommTask_SearchUnionClient(void);

/**
 * @brief Ends the clients connection to the union. Reinitializes as a server if applicable.
 */
void CommTask_EndUnionClient(void);

/**
 * @brief Initializes the current CommManager as a server for union play
 */
void CommTask_InitializeServerUnion(void);

/**
 * @brief Wait task for the server's union connection
 */
void CommTask_WaitUnionServer(void);

/**
 * @brief Restarts the communication manager and reinitializes it as a client for union play
 */
void CommTask_RestartUnionClient(void);

/**
 * @brief Starts to force connects to the union. Part 1 waits for a potential internal swap between server and client.
 */
void CommTask_StartForceConnectUnion1(void);

/**
 * @brief Starts to force connects to the union. Part 2 initializes the Communication Manager as a client
 */
void CommTask_StartForceConnectUnion2(void);

/**
 * @brief Forces a connection to the union. If not possible, resets the communication manager as a client.
 */
void CommTask_ForceConnectUnion(void);

/**
 * @brief Task that indicates a client is connecting to the union. Resets on timeout or error.
 */
void CommTask_ConnectingUnionClient(void);

/**
 * @brief Connects the client to the union server. Resets on error or timeout.
 */
void CommTask_ConnectUnionClient(void);

/**
 * @brief Task that indicates a client has sucessfully connected to the union. Monitors for errors and resets on error.
 */
void CommTask_SucceededConnectUnionClient(void);

/**
 * @brief Task that indicates the client failed to connect to the union server. Does nothing when called.
 */
void CommTask_FailedConnectUnionClient(void)
{
    return;
}

/**
 * @brief Resets the Communication Manager as a client for union play. Fails after retrying too many times.
 */
void CommTask_ResetUnionClient(void);

/**
 * @brief Connection task for the server for union play
 */
void CommTask_ConnectUnionServer(void);

/**
 * @brief Task to indicate the connection is paused without causing errors. Reinitializes the connection when unpaused.
 */
void CommTask_PauseUnionServer(void);

/**
 * @brief Initializes the Communication Manager for the Drawing minigame in the union as a server
 */
void CommManager_StartDrawServer(void);

/**
 * @brief Initializes the Communication Manager for the Drawing minigame in the union as a client
 *
 * @param connectionID
 */
void CommManager_StartDrawClient(int connectionID);

/**
 * @brief Sets the current commType to COMM_TYPE_MIX_RECORDS
 */
void CommManager_SetState_MixRecords(void);

/**
 * @brief Initializes the Communication Manager to Mix Records as a client
 *
 * @param connectionID
 */
void CommManager_StartMixRecordsClient(int connectionID);

/**
 * @brief Sets sCommMan->commType to COMM_TYPE_SPIN_TRADE
 */
void CommManager_SetState_SpinTrade(void);

/**
 * @brief Initializes the Communication Manager for Spin Trade as a client
 *
 * @param connectionID
 */
void CommManager_StartSpinTradeClient(int connectionID);

/**
 * @brief Task to start the draw connection for clients
 */
void CommTask_StartDrawClient(void);

/**
 * @brief Task to initialize the Communication Manager for the union Draw minigame for clients
 */
void CommTask_InitDrawClient(void);

/**
 * @brief Connects the Communication Manager to other players for the union Draw minigame.
 */
void CommTask_ConnectDraw(void);

/**
 * @brief Task that indicates the Communication Manager is connecting to other players for the union Draw minigame
 */
void CommTask_ConnectingDraw(void);

/**
 * @brief Validates a confirmation message that should be "FREAK" to ensure communication has been established. Sends a response with the user's netID based on the result
 *
 * @param netID
 * @param unused_1
 * @param confirmationMessage
 * @param unused_3
 */
void CommManager_ValidateConfirmationMessage(int netID, int unused_1, void *msg, void *unused_3);

/**
 * @brief Validates a confirmation response message that should be "[netID]GAME" or "[netID]FULL" to ensure communication has been established.
 *
 * @param unused_0
 * @param unused_1
 * @param confirmationMessage
 * @param unused_3
 */
void CommManager_ValidateConfirmationResponseMessage(int unused_0, int unused_1, void *msg, void *unused_3);

/**
 * @brief Gets the size of the confirmation messages used to validate connections
 *
 * @return sizeof(sFreakConfirmationMessage)
 */
int CommManager_ConfirmationMessage_sizeof(void);

/**
 * @brief Sets the max number of connections allowed by the Communication Manager
 *
 * @param maxNumConnection
 */
void CommManager_SetMaxNumConnections(int maxNumConnection);

/**
 * @brief Scans for other connections for the Poketch Link Search feature
 */
void CommTask_ScanPoketch(void);

/**
 * @brief Starts the connection for the Poketch Link Search feature as as client
 */
void CommTask_StartPoketchClient(void);

/**
 * @brief Initializes the Communication Manager for the Link Search poketch app. Always initializes as a client.
 *
 * @param saveData
 */
void CommManager_InitializePoketchLinkSearch(SaveData *saveData);

/**
 * @brief Ends the connection used by the Poketch Link Search app
 */
void CommManager_EndPoketchLinkSearch(void);

/**
 * @brief Checks if the communication manager is in a poketch search state
 *
 * @return TRUE if the current task is CommTask_ScanPoketch
 */
BOOL CommManager_IsPoketchSearching(void);

/**
 * @brief Callback used by WirelessManager_SetGGIDScanCallback. Sets the avaliable connections.
 *
 * @param ggid
 * @param commType
 */
void CommManager_GGIDScanCallback(u32 ggid, int commType);

/**
 * @brief Initializes the communication system for the party search and switches to the scan mode used by the poketch
 */
void CommTask_SearchPartyClient(void);

/**
 * @brief Task to initialize the party search as a client
 */
void CommTask_InitSearchPartyClient(void);

/**
 * @brief Initializes the Communication Manager to search for a party to join
 *
 * @param saveData
 */
void CommManager_InitializeSearchParty(SaveData *saveData);

/**
 * @brief Ends the party searc communication
 */
void CommManager_EndSearchParty(void);

/**
 * @brief Gets the Communication Manager's avaliable connections
 *
 * @return sCommMan->availableConnections
 */
u8 CommManager_GetAvailableConnections(void);

/**
 * @brief Shuts down or resets the Communication Manager, depending on commType
 *
 * @return TRUE if the CommManager shut down, FALSE if it reset
 */
BOOL CommManager_ExitOrReset(void);

/**
 * @brief Task to initialize the connection to a random battle as a server
 */
void CommTask_StartRandomBattleServer(void);

/**
 * @brief Task to initialize the connection to a random battle as a client
 */
void CommTask_StartRandomBattleClient(void);

/**
 * @brief Task that indicates there was an error during a wifi battle. Does nothing when called.
 */
void CommTask_WifiBattleError(void)
{
    return;
}

/**
 * @brief Task that indicates there was an timeout during a wifi battle.
 */
void CommTask_WifiBattleTimeout(void);

/**
 * @brief Task that indicates there was a disconnect during a wifi battle.
 */
void CommTask_DisconnectWifiBattle(void)
{
    return;
}

/**
 * @brief Task that indicates there was a failure during a wifi battle.
 */
void CommTask_WifiBattleFailed(void)
{
    return;
}

/**
 * @brief Task that establishes a connection for the wifi battle
 */
void CommTask_ConnectWifiBattle(void);

/**
 * @brief Sets sCommMan->unk34 struct with the given variables
 *
 * @param errorCode
 * @param errorType
 * @param error
 */
void CommManager_SetUnk34(int errorCode, int errorType, int error);

/**
 * @brief Processes the matchmaking result from the internal libraries for battles
 */
void CommTask_WifiBattleMatchmaking(void);

/**
 * @brief Cancels the wifi battle connection
 */
void CommTask_CancelWifiBattle(void);

/**
 * @brief Starts the Wifi Battle connection
 *
 * @param target
 *
 * @return FALSE if the Communication Manager is still matchmaking, TRUE on success
 */
int CommManager_StartWifiBattle(int target);

/**
 * @brief Checks if the Communication Manager is in a battle matchmaking state and gets the result
 *
 * return 0 - matchmaking, 1 connecting, 2 - default, 3 - timeout, 4 - disconnect, 5 - failed
 */
int CommManager_GetMatchmakingState(void);

/**
 * @brief Logs in to the wifi, sets data transfer callbacks, and prrocesses errors during battle
 */
void CommTask_WifiBattleLogin(void);

/**
 * @brief Wifi matchmaking end task
 */
void CommTask_EndMatchmakingWifi(void);

/**
 * @brief Ends wifi matchmaking and sets the disconnected from wifi flag. Params unused
 */
void CommManager_DisconnectWifi(int unused_0, int unused_1, void *unused_2, void *unused_3);

/**
 * @brief Gets the wifi disconnected flag
 *
 * @return sCommMan->disconnectedWifi
 */
BOOL CommManager_GetDisconnectedWifi(void);

/**
 * @brief Checks if the current task is loging in to the wifi battle
 *
 * @return TRUE if task is CommTask_WifiBattleLogin, or CommTask_ConnectWifiPlaza
 */
BOOL CommManager_IsLoginBattleWifi(void);

/**
 * @brief Checks if the current task is loging in to the wifi battle matchmaking
 *
 * @return TRUE if task is CommTask_WifiBattleMatchmaking, CommTask_WifiBattleLogin, or CommTask_ConnectWifiPlaza
 */
BOOL CommManager_IsLoginBattleMatchWifi(void);

/**
 * @brief Gets sCommMan->unk_34. Related to wifi errors.
 *
 * @return &sCommMan->unk_34
 */
UnkStruct_ov65_0222F6EC *CommManager_GetUnk34(void);

/**
 * @brief Wifi logout task. Handles errors and ends the connection.
 */
void CommTask_LogoutWifi(void);

/**
 * @brief Logs out of wifi and ends the connection
 */
void CommManager_LogoutWifi(void);

/**
 * @brief Ends wifi matchmaking
 */
void CommManager_EndWifiMatch(void);

/**
 * @brief Ends trade wifi matchmaking and sets error handling
 */
void CommManager_EndTradeWifiMatch(void);

/**
 * @brief Ends battle wifi matchmaking and sends the exit wifi message
 */
void CommManager_EndBattleWifiMatch(void);

/**
 * @brief Checks if the Communication Manager is in a wifi error task
 *
 * @return TRUE if task is CommTask_WifiBattleError, CommTask_WifiBattleTimeout, or CommTask_WifiPlazaTimeout
 */
BOOL CommManager_CheckWifiError(void);

/**
 * @brief Initializes the Communication Manager for the GTS and Global Matchmaking
 *
 * @param saveData
 */
void CommManager_InitializeGlobalWifi(SaveData *saveData);

/**
 * @brief Ends the Communication Manager for the GTS and Global Matchmaking
 */
void CommManager_EndGlobalWifi(void);

/**
 * @brief Starts the mystery gift wifi connection
 */
void CommManager_StartMysteryGiftWifi(SaveData *saveData);

/**
 * @brief Ends the mystery gift wifi connection
 */
void CommManager_EndMysteryGiftWifi(void);

/**
 * @brief Starts the mail wifi connection
 */
void CommManager_StartWifiMail(SaveData *saveData);

/**
 * @brief Ends the mail wifi connection
 */
void CommManager_EndWifiMail(void);

/**
 * @brief Checks if there is a DWC error. Only applicable to certain wifi comm types (24, 25, email)
 *
 * @return TRUE if there is a DWC error, FALSE otherwise
 */
BOOL CommManager_GetDWCError(void);

/**
 * @brief Task to indicate the Communication Manager is connecting to a wifi battle. Errors on timeout
 */
void CommTask_ConnectingWifiBattle(void);

/**
 * @brief Initializes the Communication Manager as a server for wifi battles
 */
void CommTask_StartWifiBattleServer(void);

/**
 * @brief Initializes the Communication Manager and logs in for wifi battles as a server
 *
 * @param saveData
 * @param size
 *
 * @return sCommMan->unk_00
 */
void *CommManager_LoginWifiBattleServer(SaveData *saveData, int size);

/**
 * @brief Initializes the Communication Manager for the Wifi Plaza
 *
 * @param saveData
 * @param param1
 */
void CommManager_LoginWifiPlaza(SaveData *saveData, const void *param1);

/**
 * @brief Begins the Communication Manager's log out of wifi Plaza task
 */
void CommManager_LogoutWifiPlaza(void);

/**
 * @brief Gets the flag for whether the login task has been reached successfully
 *
 * @return sCommMan->plazaLoginSuccess
 */
BOOL CommManager_GetWifiPlazaLoginSuccess(void);

/**
 * @brief Checks if the current Communication Manager is in a Wifi Plaza Error state
 *
 * @return TRUE if the current task is CommTask_WifiPlazaError
 */
BOOL CommManager_IsWifiPlazaError(void);

/**
 * @brief Starts the wifi p2p connection
 */
void CommManager_StartWifiP2P(UnkEnum_ov66_02232F38 param0);

/**
 * @brief Ends the wifi p2p connection
 */
void CommManager_EndWifiP2P(void);

/**
 * @brief Gets the current p2p connection state based on the current task
 *
 * @return 0 - none, 1 - wait, 2 - connect, 3 - disconnect
 */
u32 CommManager_GetWifiP2PConnectState(void);

/**
 * @brief Gets unk_00
 *
 * @return sCommMan->unk_00
 */
void *CommManager_GetUnk00(void);

/**
 * @brief Sets and handles errors for the Communication Manager
 *
 * @param errorDisconnect
 * @param errorUnknown
 */
void CommManager_SetErrorHandling(BOOL errorDisconnect, BOOL errorUnknown);

/**
 * @brief Checks if the communication manager has a reported error
 *
 * @return TRUE if commError is not COMM_ERROR_NONE, errorUnknown_50 otherwise
 */
BOOL CommManager_CheckError(void);

/**
 * @brief Gets the Communication Manager's current communication type
 *
 * @return sCommMan->commType (default COMM_TYPE_SINGLE_BATTLE)
 */
int CommManager_GetCommType(void);

/**
 * @brief Gets the Communication Manager's current contest regulation type
 *
 * @return sCommMan->contestRegulation (default 0)
 */
int CommManager_GetContestRegulation(void);

/**
 * @brief Sets the party species list for battle preview
 *
 * @return src
 */
void CommManager_SetParty(u8 *src);

/**
 * @brief Gets the party species list for battle preview
 *
 * @return dest
 */
void CommManager_GetParty(u8 *dest);

/**
 * @brief Checks if the Communication Manager is connected to the proper wifi group
 *
 * @return CommLocal_IsWifiGroup(CommManager_GetCommType())
 */
BOOL CommManager_IsConnectedToWifi(void);

/**
 * @brief Sets the Communication Manager's resetType
 *
 * @param resetType
 */
void CommManager_SetResetType(u8 resetType);

/**
 * @brief Gets the Communication Manager's resetType
 *
 * @return sCommMan->resetType (default 0)
 */
u8 CommManager_GetResetType(void);

/**
 * @brief Displays the Fatal Error screen and halts the game
 */
void NetworkError_DisplayFatalError(int param0);

/**
 * @brief Displays the GTS Critical Error screen and halts the game
 */
void NetworkError_DisplayGTSCriticalError(void);

/**
 * @brief Former debug function. Does nothing when called
 *
 * @param unused_int
 * @param unused_BgConfig
 */
void CommManager_Dummy_02038A1C(int unused_int, BgConfig *bgConfig)
{
    return;
}

/**
 * @brief Checks for a communication error and displays an error message
 *
 * @param unused
 */
void CommManager_DisplayError(int unused);

/**
 * @brief Checks if the Commmunication Manager is in a state that indicates it's finished being reset
 *
 * @return TRUE if it has been reset
 */
BOOL CommManager_CheckResetFinished(void);

/**
 * @brief Sets the Communication Manager's current comm error
 *
 * @param error
 *
 * @return TRUE if sCommMan is initialized
 */
BOOL CommManager_SetCommError(int error);

/**
 * @brief Sets sCommMan->commType to COMM_TYPE_POFFIN_WIFI and updates the data transfer callbacks
 */
void CommManager_SetState_WifiPoffin(void);

/**
 * @brief Sets sCommMan->commType to COMM_TYPE_CLUB_WIFI and updates the data transfer callbacks
 */
void CommManager_SetState_WifiClub(void);

/**
 * @brief Sets sCommMan->commType to COMM_TYPE_WIFI_PLAZA and updates the data transfer callbacks
 */
void CommManager_SetState_WifiPlaza(void);

/**
 * @brief Sets sCommMan->commType to COMM_TYPE_LOGIN_WIFI and updates the data transfer callbacks
 */
void CommManager_SetState_LoginWifi(void);

/**
 * @brief Sets sCommMan->commType to COMM_TYPE_SINGLE_BATTLE and updates the data transfer callbacks
 */
void CommManager_SetState_SingleBattleWifi(void);

/**
 * @brief Task to initialize the Communication Manager for the Wifi Plaza and battle
 */
void CommTask_StartWifiPlaza(void);

/**
 * @brief Task while logging in to the wifi Plaza, errors if timed out
 */
void CommTask_LogInWifiPlaza(void);

/**
 * @brief Task while connecting to the wifi Plaza. Internal process handled entirely by CommManager_UpdateWifiPlazaCommon
 */
void CommTask_ConnectWifiPlaza(void);

/**
 * @brief Processes any DWC Error when handling the wifi connection for the wifi Plaza
 *
 * @return TRUE if no error occured
 */
BOOL CommManager_ProcessWifiPlazaDWCError(int dwcError);

/**
 * @brief Calls the updates wifi Plaza function
 *
 * @return TRUE if no error occured processing the Plaza
 */
BOOL CommManager_UpdateWifiPlaza(void);

/**
 * @brief Calls the update wifi Plaza function and wifi connection process function
 *
 * @return TRUE if no error occured processing the Plaza or handling the connection
 */
BOOL CommManager_UpdateWifiPlazaCommon(void);

/**
 * @brief Updates the wifi Plaza matchmaking
 *
 * @param matchmakingRet
 *
 * @return TRUE if no errors occurred while updating the Plaza or while processing matchmaking
 */
BOOL CommManager_UpdateWifiPlazaMatchmaking(u32 *matchmakingRet);

/**
 * @brief Calls the Wifi Plaza logout function and waits
 */
void CommTask_LogoutWifiPlaza(void);

/**
 * @brief Waits until the Wifi logout function is complete, then ends communication
 */
void CommTask_WaitLogoutWifiPlaza(void);

/**
 * @brief Task the Comm Manager uses to indicate that an error has occured in the wifi Plaza. Does nothing when called.
 */
void CommTask_WifiPlazaError(void);

/**
 * @brief Connects to the Wifi Plaza using a p2p connection
 */
void CommTask_ConnectWifiPlazaP2P(void);

/**
 * @brief Task that indicates the server is waiting for a p2p connection for wifi Plaza matchmaking. Disconnects if there's an error.
 */
void CommTask_WaitWifiPlazaMatchServerP2P(void);

/**
 * @brief Handles a wifi Plaza p2p disconnect and updates the wifi Plaza
 */
void CommTask_DisconnectWifiPlazaP2P(void);

/**
 * @brief Handles a wifi Plaza timeout and updates the wifi Plaza
 */
void CommTask_WifiPlazaTimeout(void);

/**
 * @brief Sets the Communication Manager's commType to COMM_TYPE_FRONTIER_WIFI
 */
void CommManager_SetState_FrontierWifi(void);

/**
 * @brief Checks if the Communication System is initialized and the comm type isn't poketch
 *
 * @return TRUE if the Communication System is initialized and the comm type isn't poketch
 */
BOOL CommManager_IsInitializedNotPoketch(void);
