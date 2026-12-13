#include "field_comm_manager.h"

#include <nitro.h>
#include <string.h>

#include "constants/communication/comm_sync.h"
#include "constants/communication/comm_type.h"
#include "constants/graphics.h"
#include "constants/heap.h"

#include "field/field_system.h"
#include "functypes/funcptr_020598EC.h"
#include "overlay007/communication_club.h"
#include "underground/manager.h"

#include "appearance.h"
#include "comm_manager.h"
#include "comm_player_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "encounter.h"
#include "field_system.h"
#include "heap.h"
#include "party.h"
#include "savedata.h"
#include "screen_fade.h"
#include "script_manager.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "trainer_case.h"
#include "trainer_info.h"
#include "underground.h"
#include "unk_02033200.h"
#include "unk_020363E8.h"
#include "unk_0205A0D8.h"
#include "unk_02099500.h"

void FieldCommManager_RunTask(SysTask *task, void *unused);
void FieldCommManager_SetTask(FieldCommTask task, int time);
void FieldCommTask_StartBattleServer(void);
void FieldCommTask_WaitBattleServer(void);
void FieldCommTask_StartBattleClient(void);
void FieldCommTask_ScanBattleClient(void);
void FieldCommTask_ConnectBattleClient(void);
void FieldCommTask_SendPlayerInfoClient(void);
void FieldCommTask_WaitBattleClient(void);
void FieldCommTask_EnterBattleRoom(void);
void FieldCommTask_EnterBattleRoom_SendPos(void);
void FieldCommTask_ReturnToBattleRoom(void);
void FieldCommTask_ReturnToBattleRoom_SendPos(void);
void FieldCommTask_ReturnToBattleRoom_WaitForScreenFade(void);
void FieldCommTask_WaitBattleRoomMovement(void);
void FieldCommTask_BattleRoomMovement(void);
void FieldCommTask_ResetBattleClient(void);
void FieldCommTask_ReinitBattleClient(void);
void FieldCommTask_InitializeVsBattle(void);
void FieldCommTask_StartVsLinkBattle(void);
void FieldCommTask_CopyTrainerCase(void);
void FieldCommTask_SwitchTransitionType(void);
void FieldCommTask_StartCopyTrainerCase(void);
void FieldCommTask_ChangeToBattleRoom(void);
void FieldCommTask_EndBattleSync(void);
void FieldCommTask_EndBattleNoSync(void);
void FieldCommTask_EndConnection(void);

extern FieldCommunicationManager *sFieldCommMan;

/**
 * @brief Gets the pointer to the field communication manager
 *
 * @return sFieldCommMan
 */
FieldCommunicationManager *FieldCommManager_Get(void);

/**
 * @brief Deadstripped function. Does nothing when called.
 */
void FieldCommManager_Dummy(void);

/**
 * @brief Initializes the field communication manager
 *
 * @param fieldSystem
 */
void FieldCommManager_Init(FieldSystem *fieldSystem);

/**
 * @brief Frees the field communication manager.
 */
void FieldCommManager_Delete(void);

/**
 * @brief Initializes the Field Communication Manager for battles as a server
 *
 * @param fieldSystem
 * @param commType
 * @param regulation
 */
void FieldCommManager_StartBattleServer(FieldSystem *fieldSystem, int commType, int regulation);

/**
 * @brief Initializes the Field Communication Manager for battles as a client
 *
 * @param fieldSystem
 * @param commType
 * @param regulation
 */
void FieldCommManager_StartBattleClient(FieldSystem *fieldSystem, int commType, int regulation);

/**
 * @brief Begins connecting a client to the battle
 *
 * @param connectID
 */
void FieldCommManager_ConnectBattleClient(int connectID);

/**
 * @brief Attempts to reconnect the client to a battle
 */
void FieldCommManager_ReconnectBattleClient(void);

/**
 * @brief Launches the Union's Battle Room / Colosseum and begins the overworld connection tasks
 */
void FieldCommManager_EnterBattleRoom(FieldSystem *fieldSystem);

/**
 * @brief Forcibly ends the battle and connection without sync checking or error handling
 */
void FieldCommManager_EndBattleNoSync(void);

/**
 * @brief Ends the battle and connection with sync checking and error handling
 */
void FieldCommManager_EndBattleSync(void);

/**
 * @brief Ends the given task and runs the internal sFieldCommMan->task
 *
 * @param task
 * @param unused
 */
void FieldCommManager_RunTask(SysTask *task, void *unused);

/**
 * @brief Sets the current task with a time before it gets executed, if that task has a timer
 *
 * @param task
 * @param time
 */
void FieldCommManager_SetTask(FieldCommTask task, int time);

/**
 * @brief Task to start the initialize the communication manager as a server for battles
 */
void FieldCommTask_StartBattleServer(void)
{
    if (!CommSys_IsPlayerConnected(CommSys_CurNetId())) {
        return;
    }

    ov7_0224B4B8();

    CommInfo_SendPlayerInfo();
    FieldCommManager_SetTask(FieldCommTask_WaitBattleServer, 0);
}

/**
 * @brief Indicator task that the Field Communication Manager initialized as a server is waiting for battles. Does nothing when called.
 */
void FieldCommTask_WaitBattleServer(void)
{
    return;
}

/**
 * @brief Task to start the initialize the communication manager as a client for battles
 */
void FieldCommTask_StartBattleClient(void)
{
    if (!WirelessDriver_IsReady()) {
        return;
    }

    CommClub_PrintChooseJoinMsg();
    FieldCommManager_SetTask(FieldCommTask_ScanBattleClient, 0);
}

/**
 * @brief Indicator task that the Field Communication Manager initialized as a client is scanning for battles. Does nothing when called.
 */
void FieldCommTask_ScanBattleClient(void)
{
    return;
}

/**
 * @brief Task to open a client connection for battles
 */
void FieldCommTask_ConnectBattleClient(void)
{
    CommManager_ConnectBattleClient(sFieldCommMan->connectID);
    FieldCommManager_SetTask(FieldCommTask_SendPlayerInfoClient, 0);
}

/**
 * @brief Task to send the Player Info of the client to the server
 */
void FieldCommTask_SendPlayerInfoClient(void)
{
    if (!CommManager_IsWaitingBattle()) {
        return;
    }

    CommInfo_SendPlayerInfo();
    FieldCommManager_SetTask(FieldCommTask_WaitBattleClient, 0);
}

/**
 * @brief Indicator task that the Field Communication Manager initialized as a client is waiting for battles. Does nothing when called.
 */
void FieldCommTask_WaitBattleClient(void)
{
    return;
}

/**
 * @brief Task used when returning to the overworld battle room from a battle
 */
void FieldCommTask_ReturnToBattleRoom(void)
{
    if (CommTiming_IsSyncState(SYNC_CHANGE_TO_BATTLE_ROOM)) {
        void *commPlayerData = Heap_Alloc(HEAP_ID_COMMUNICATION, CommPlayer_Size());
        CommPlayerMan_Init(commPlayerData, sFieldCommMan->fieldSystem, 0);
        sub_02059524();
        CommSys_DisableSendMovementData();
        CommTiming_StartSync(SYNC_PAUSE_BATTLE);
        FieldCommManager_SetTask(FieldCommTask_ReturnToBattleRoom_SendPos, 0);
        return;
    }

    if (sFieldCommMan->timer != 0) {
        sFieldCommMan->timer--;
    } else {
        sFieldCommMan->timer = 30;
        CommTiming_StartSync(SYNC_CHANGE_TO_BATTLE_ROOM);
    }
}

/**
 * @brief Part of the Return to Battle Room sequence. Reinitializes the CommPlayerManager and sends the player's position
 */
void FieldCommTask_ReturnToBattleRoom_SendPos(void)
{
    if (CommSys_CurNetId() == 0) {
        CommInfo_ServerSendArray();
    }

    if (CommTiming_IsSyncState(SYNC_PAUSE_BATTLE)) {
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
        ResetVisibleHardwareWindows(DS_SCREEN_MAIN);
        ResetVisibleHardwareWindows(DS_SCREEN_SUB);
        CommPlayerMan_Restart();
        CommPlayer_SendPos(FALSE);
        FieldCommManager_SetTask(FieldCommTask_ReturnToBattleRoom_WaitForScreenFade, 1);
    }
}

/**
 * @brief Part of the Return to Battle Room sequence. Renables the sending of movement data
 */
void FieldCommTask_ReturnToBattleRoom_EnableSendMovementData(void)
{
    if (sFieldCommMan->timer != 0) {
        sFieldCommMan->timer--;
        return;
    }

    if (CommTiming_IsSyncState(SYNC_BATTLE_ROOM_RETURN)) {
        CommSys_EnableSendMovementData();
        FieldCommManager_SetTask(FieldCommTask_WaitBattleRoomMovement, 0);
    }
}

/**
 * @brief Part of the Return to Battle Room sequence. Waits for the screen fade to finish before changing the sync state.
 */
void FieldCommTask_ReturnToBattleRoom_WaitForScreenFade(void);

/**
 * @brief Task to initialize the union room when entering for the first time
 */
void FieldCommTask_EnterBattleRoom(void);

/**
 * @brief Part of the Enter Battle Room sequence. Reinitializes the CommPlayerManager and sends the player's position
 */
void FieldCommTask_EnterBattleRoom_SendPos(void);

/**
 * @brief Checks if the current Field System task is NULL, indicating the room has been left. Frees trainer case data on exit.
 */
void FieldCommManager_CheckExitRoom(void);

/**
 * @brief Task for when a player is waiting in the battle room / colosseum. Checks for a battle starting or a player exiting the room. Movement allowed.
 */
void FieldCommTask_WaitBattleRoomMovement(void);

/**
 * @brief Callback for sub_0205AB10. Effectively acts like a task, as it changes the task when called.
 *
 * @param param0
 * @param party
 */
void FieldCommManager_UnknownCallback(BOOL param0, const Party *party);

/**
 * @brief Task that sets the task to FieldCommTask_WaitBattleRoomMovement and does nothing else.
 */
void FieldCommTask_StartWaitBattleRoom(void);

/**
 * @brief Difficult to tell what this does without documenting further into unk_0205A0D8.c. Related to the 4 tiles of field events in the battle room.
 */
void FieldCommTask_02059C8C(void);

/**
 * @brief Task that checks for battle room movement and exiting the room.
 */
void FieldCommTask_BattleRoomMovement(void);

/**
 * @brief Sets the update movement flag to TRUE if message's first element is the user's NetId
 *
 * @param unused0
 * @param unused1
 * @param message
 * @param unused3
 */
void FieldCommManager_UpdateBattleRoomMovement(int unused0, int unused1, void *message, void *unused3);

/**
 * @brief Checks if the current task is movement or waiting for movement
 *
 * @return TRUE if the current task is FieldCommTask_BattleRoomMovement or FieldCommTask_WaitBattleRoomMovement
 */
BOOL FieldCommManager_IsInMovementState(void);

/**
 * @brief Task that sets the preview party and starts a Vs battle, then deletes the Field Communication Manager
 */
void FieldCommTask_StartVsLinkBattle(void);

/**
 * @brief Waits for the timer to stop before starting the Vs Link battle
 */
void FieldCommTask_WaitStartVsLinkBattle(void);

/**
 * @brief Switches the transition type to parallel and starts the wait vs link battle task
 */
void FieldCommTask_SwitchTransitionToParallelAndStartVsLinkBattle(void);

/**
 * @brief Changes the task to FieldCommTask_SwitchTransitionToParallelAndStartVsLinkBattle
 */
void FieldCommTask_StartSwitchTransitionToParallelAndStartVsLinkBattle(void);

/**
 * @brief Task to delete the Communication Player Manager and start the versus battle
 */
void FieldCommTask_InitializeVsBattle(void);

/**
 * @brief Task that resets the client for battles and reinitializes the Field Comm Manager
 */
void FieldCommTask_ResetBattleClient(void);

/**
 * @brief Task that reinitializes the client for battles without reinitializing the Field Comm Manager
 */
void FieldCommTask_ReinitBattleClient(void);

/**
 * @brief Sets the flag that indicates the player indicated by the netId had their trainer case successfully copied
 *
 * @param netId
 * @param unused1
 * @param unused2
 * @param unused3
 */
void FieldCommManager_SetTrainerCaseCopiedFlag(int netId, int unused1, void *unused2, void *unused3);

/**
 * @brief Gets the trainer case from the netId player
 *
 * @param netId
 * @param unused1
 * @param unused2
 *
 * @return sFieldCommMan->trainerCase[netId];
 */
u8 *FieldCommManager_GetTrainerCase(int netId, void *unused1, int unused2);

/**
 * @brief Task that sends the current player's trainer case info and waits for a response
 */
void FieldCommTask_StartCopyTrainerCase(void);

/**
 * @brief Task that copies each other player's trainer case info
 */
void FieldCommTask_CopyTrainerCase(void);

/**
 * @brief Task that waits for the transition type to switch to parallel before changing to the battle room
 */
void CommFieldTask_WaitSwitchTransitionTypeAndChangeToBattleRoom(void);

/**
 * @brief Task that switches the transition type to server-client
 */
void FieldCommTask_SwitchTransitionTypeToServerClient(void);

/**
 * @brief Task that sets the current task to FieldCommTask_SwitchTransitionTypeToServerClient
 */
void FieldCommTask_SwitchTransitionType(void);

/**
 * @brief Task to change the player to the battle room / colosseum. Will call different tasks depending on if the player is returning from battle or entering from elsewhere.
 */
void FieldCommTask_ChangeToBattleRoom(void);

/**
 * @brief Task to delete the Communication Player Manager and end the connection considering a sync state and error handling
 */
void FieldCommTask_EndBattleSync(void);

/**
 * @brief Task to delete the Communication Player Manager and end the connection without considering a sync state or error handling
 */
void FieldCommTask_EndBattleNoSync(void);

/**
 * @brief Task to end the connection. Deletes the Communication Manager and Field Communication Manager
 */
void FieldCommTask_EndConnection(void);

/**
 * @brief Gets the current secret base specified by UndergroundMan_GetCurrentOccupiedSecretBase(saveData)
 *
 * @param saveData
 *
 * @return The current occupied SecretBase* if underground, NULL if not underground and in a secret base
 */
SecretBase *FieldCommManager_GetCurrentOccupiedSecretBase(SaveData *saveData);

/**
 * @brief Calls UndergroundMan_PauseResources(), if underground
 */
void FieldCommManager_PauseUndergroundResources(void);

/**
 * @brief Calls UndergroundMan_UnpauseResources(), if underground
 */
void FieldCommManager_UnpauseUndergroundResources(void);
