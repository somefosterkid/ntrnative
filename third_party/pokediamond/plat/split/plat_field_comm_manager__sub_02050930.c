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
void FieldCommTask_StartBattleServer(void);

/**
 * @brief Indicator task that the Field Communication Manager initialized as a server is waiting for battles. Does nothing when called.
 */
void FieldCommTask_WaitBattleServer(void);

/**
 * @brief Task to start the initialize the communication manager as a client for battles
 */
void FieldCommTask_StartBattleClient(void);

/**
 * @brief Indicator task that the Field Communication Manager initialized as a client is scanning for battles. Does nothing when called.
 */
void FieldCommTask_ScanBattleClient(void);

/**
 * @brief Task to open a client connection for battles
 */
void FieldCommTask_ConnectBattleClient(void);

/**
 * @brief Task to send the Player Info of the client to the server
 */
void FieldCommTask_SendPlayerInfoClient(void);

/**
 * @brief Indicator task that the Field Communication Manager initialized as a client is waiting for battles. Does nothing when called.
 */
void FieldCommTask_WaitBattleClient(void);

/**
 * @brief Task used when returning to the overworld battle room from a battle
 */
void FieldCommTask_ReturnToBattleRoom(void);

/**
 * @brief Part of the Return to Battle Room sequence. Reinitializes the CommPlayerManager and sends the player's position
 */
void FieldCommTask_ReturnToBattleRoom_SendPos(void);

/**
 * @brief Part of the Return to Battle Room sequence. Renables the sending of movement data
 */
void FieldCommTask_ReturnToBattleRoom_EnableSendMovementData(void);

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
void FieldCommTask_WaitBattleRoomMovement(void)
{
    if (!sub_020590C4()) {
        sFieldCommMan->battleRoomMovement = FALSE;

        u8 data = 1;
        CommSys_SendDataFixedSize(94, &data);

        FieldCommManager_SetTask(FieldCommTask_BattleRoomMovement, 0);
    }

    FieldCommManager_CheckExitRoom();
}

/**
 * @brief Callback for sub_0205AB10. Effectively acts like a task, as it changes the task when called.
 *
 * @param param0
 * @param party
 */
void FieldCommManager_UnknownCallback(BOOL param0, const Party *party)
{
    if (party) {
        sFieldCommMan->party = Party_New(HEAP_ID_FIELD2);
        Party_Copy(party, sFieldCommMan->party);
    }

    if (param0) {
        FieldCommManager_SetTask(FieldCommTask_InitializeVsBattle, 3);
    } else {
        u8 data = 3;
        CommSys_SendDataFixedSize(94, &data);

        FieldCommManager_SetTask(FieldCommTask_WaitBattleRoomMovement, 0);
    }
}

/**
 * @brief Task that sets the task to FieldCommTask_WaitBattleRoomMovement and does nothing else.
 */
void FieldCommTask_StartWaitBattleRoom(void)
{
    FieldCommManager_SetTask(FieldCommTask_WaitBattleRoomMovement, 0);
}

/**
 * @brief Difficult to tell what this does without documenting further into unk_0205A0D8.c. Related to the 4 tiles of field events in the battle room.
 */
void FieldCommTask_02059C8C(void)
{
    if (sub_020363A0() || (0 != CommPlayer_GetMovementTimer(CommSys_CurNetId()))) {
        return;
    }

    if (sFieldCommMan->timer != 0) {
        sFieldCommMan->timer--;
        return;
    }

    CommPlayerMan_PauseFieldSystem();
    sub_0205AB10(sFieldCommMan->fieldSystem, FieldCommManager_UnknownCallback);
    FieldCommManager_SetTask(FieldCommTask_StartWaitBattleRoom, 0);
}

/**
 * @brief Task that checks for battle room movement and exiting the room.
 */
void FieldCommTask_BattleRoomMovement(void)
{
    if (sFieldCommMan->battleRoomMovement) {
        FieldCommManager_SetTask(FieldCommTask_02059C8C, 5);

        u8 data = 0;
        CommSys_SendDataFixedSize(94, &data);
    }

    FieldCommManager_CheckExitRoom();
}

/**
 * @brief Sets the update movement flag to TRUE if message's first element is the user's NetId
 *
 * @param unused0
 * @param unused1
 * @param message
 * @param unused3
 */
void FieldCommManager_UpdateBattleRoomMovement(int unused0, int unused1, void *message, void *unused3)
{
    u8 *data = message;

    if (data[0] == CommSys_CurNetId()) {
        sFieldCommMan->battleRoomMovement = TRUE;
    }
}

/**
 * @brief Checks if the current task is movement or waiting for movement
 *
 * @return TRUE if the current task is FieldCommTask_BattleRoomMovement or FieldCommTask_WaitBattleRoomMovement
 */
BOOL FieldCommManager_IsInMovementState(void)
{
    if (sFieldCommMan) {
        if ((sFieldCommMan->task == FieldCommTask_BattleRoomMovement) || (sFieldCommMan->task == FieldCommTask_WaitBattleRoomMovement)) {
            return TRUE;
        }
    }

    return FALSE;
}

/**
 * @brief Task that sets the preview party and starts a Vs battle, then deletes the Field Communication Manager
 */
void FieldCommTask_StartVsLinkBattle(void)
{
    int battleType;
    u8 partyOrder[MAX_PARTY_SIZE];

    if (sFieldCommMan->timer != 0) {
        sFieldCommMan->timer--;
        return;
    }

    battleType = BATTLE_TYPE_LINK | BATTLE_TYPE_TRAINER;

    switch (CommManager_GetCommType()) {
    case COMM_TYPE_MULTI_BATTLE_1:
    case COMM_TYPE_MULTI_BATTLE_2:
        battleType = BATTLE_TYPE_LINK_DOUBLES | BATTLE_TYPE_2vs2;
        break;
    case COMM_TYPE_DOUBLE_BATTLE:
        battleType = BATTLE_TYPE_LINK_DOUBLES;
        break;
    }

    CommManager_GetParty(partyOrder);

    if (sFieldCommMan->party == NULL) {
        Encounter_NewVsLinkWithRecording(sFieldCommMan->fieldSystem, partyOrder, battleType);
    } else {
        Encounter_NewVsLinkWithRecordingAndParty(sFieldCommMan->fieldSystem, sFieldCommMan->party, battleType);
        Heap_Free(sFieldCommMan->party);
        sFieldCommMan->party = NULL;
    }

    FieldCommManager_Delete();
}

/**
 * @brief Waits for the timer to stop before starting the Vs Link battle
 */
void FieldCommTask_WaitStartVsLinkBattle(void)
{
    if (CommSys_TransitionTypeIsParallel()) {
        if (sFieldCommMan->timer != 0) {
            sFieldCommMan->timer--;
        }

        if (sFieldCommMan->timer == 90) {
            CommTiming_StartSync(SYNC_START_VS_LINK_BATTLE);
        }

        if (CommTiming_IsSyncState(SYNC_START_VS_LINK_BATTLE)) {
            FieldCommManager_SetTask(FieldCommTask_StartVsLinkBattle, 0);
        }
    }
}

/**
 * @brief Switches the transition type to parallel and starts the wait vs link battle task
 */
void FieldCommTask_SwitchTransitionToParallelAndStartVsLinkBattle(void)
{
    if (sFieldCommMan->timer != 0) {
        sFieldCommMan->timer--;
        return;
    }

    CommSys_SwitchTransitionTypeToParallel();
    FieldCommManager_SetTask(FieldCommTask_WaitStartVsLinkBattle, 120);
}

/**
 * @brief Changes the task to FieldCommTask_SwitchTransitionToParallelAndStartVsLinkBattle
 */
void FieldCommTask_StartSwitchTransitionToParallelAndStartVsLinkBattle(void)
{
    if (CommTiming_IsSyncState(SYNC_INIT_VS_LINK_BATTLE)) {
        FieldCommManager_SetTask(FieldCommTask_SwitchTransitionToParallelAndStartVsLinkBattle, 2);
    }
}

/**
 * @brief Task to delete the Communication Player Manager and start the versus battle
 */
void FieldCommTask_InitializeVsBattle(void)
{
    if (sFieldCommMan->timer != 0) {
        sFieldCommMan->timer--;
        return;
    }

    CommPlayerMan_Delete(FALSE);
    CommTiming_StartSync(SYNC_INIT_VS_LINK_BATTLE);
    FieldCommManager_SetTask(FieldCommTask_StartSwitchTransitionToParallelAndStartVsLinkBattle, 0);
}

/**
 * @brief Task that resets the client for battles and reinitializes the Field Comm Manager
 */
void FieldCommTask_ResetBattleClient(void)
{
    CommManager_ResetBattleClient();
    FieldCommManager_SetTask(FieldCommTask_ReinitBattleClient, 2);
}

/**
 * @brief Task that reinitializes the client for battles without reinitializing the Field Comm Manager
 */
void FieldCommTask_ReinitBattleClient(void)
{
    if (!sub_02033E30()) {
        return;
    }

    FieldCommManager_SetTask(FieldCommTask_SendPlayerInfoClient, 10);
}

/**
 * @brief Sets the flag that indicates the player indicated by the netId had their trainer case successfully copied
 *
 * @param netId
 * @param unused1
 * @param unused2
 * @param unused3
 */
void FieldCommManager_SetTrainerCaseCopiedFlag(int netId, int unused1, void *unused2, void *unused3)
{
    sFieldCommMan->trainerCaseCopied[netId] = 1;
}

/**
 * @brief Gets the trainer case from the netId player
 *
 * @param netId
 * @param unused1
 * @param unused2
 *
 * @return sFieldCommMan->trainerCase[netId];
 */
u8 *FieldCommManager_GetTrainerCase(int netId, void *unused1, int unused2)
{
    GF_ASSERT(netId < 4);
    return (u8 *)sFieldCommMan->trainerCase[netId];
}

/**
 * @brief Task that sends the current player's trainer case info and waits for a response
 */
void FieldCommTask_StartCopyTrainerCase(void)
{
    int netId = CommSys_CurNetId();

    if (CommTiming_IsSyncState(SYNC_SEND_TRAINER_CASE)) {
        CommSys_SendDataHuge(88, sFieldCommMan->trainerCase[netId], sizeof(TrainerCase));
        FieldCommManager_SetTask(FieldCommTask_CopyTrainerCase, 0);
    }
}

/**
 * @brief Task that copies each other player's trainer case info
 */
void FieldCommTask_CopyTrainerCase(void)
{
    int netId;

    for (netId = 0; netId < CommSys_ConnectedCount(); netId++) {
        if (!sFieldCommMan->trainerCaseCopied[netId]) {
            return;
        }
    }

    CommTiming_StartSync(SYNC_SWITCH_TRANSITION);
    FieldCommManager_SetTask(FieldCommTask_SwitchTransitionType, 0);
}

/**
 * @brief Task that waits for the transition type to switch to parallel before changing to the battle room
 */
void CommFieldTask_WaitSwitchTransitionTypeAndChangeToBattleRoom(void)
{
    if (!CommSys_TransitionTypeIsParallel()) {
        if (sFieldCommMan->timer != 0) {
            sFieldCommMan->timer--;
        }

        if (sFieldCommMan->timer == 90) {
            CommTiming_StartSync(SYNC_5);
        }

        if (CommTiming_IsSyncState(SYNC_5)) {
            FieldCommManager_SetTask(FieldCommTask_ChangeToBattleRoom, 0);
        }
    }
}

/**
 * @brief Task that switches the transition type to server-client
 */
void FieldCommTask_SwitchTransitionTypeToServerClient(void)
{
    if (sFieldCommMan->timer != 0) {
        sFieldCommMan->timer--;
        return;
    }

    CommSys_SwitchTransitionTypeToServerClient();
    FieldCommManager_SetTask(CommFieldTask_WaitSwitchTransitionTypeAndChangeToBattleRoom, 120);
}

/**
 * @brief Task that sets the current task to FieldCommTask_SwitchTransitionTypeToServerClient
 */
void FieldCommTask_SwitchTransitionType(void)
{
    if (CommTiming_IsSyncState(SYNC_SWITCH_TRANSITION)) {
        FieldCommManager_SetTask(FieldCommTask_SwitchTransitionTypeToServerClient, 2);
    }
}

/**
 * @brief Task to change the player to the battle room / colosseum. Will call different tasks depending on if the player is returning from battle or entering from elsewhere.
 */
void FieldCommTask_ChangeToBattleRoom(void)
{
    if (sFieldCommMan->timer != 0) {
        sFieldCommMan->timer--;
        return;
    }

    CommTiming_StartSync(SYNC_CHANGE_TO_BATTLE_ROOM);

    if (sFieldCommMan->isReturningFromBattle) {
        FieldCommManager_SetTask(FieldCommTask_ReturnToBattleRoom, 30);
    } else {
        FieldCommManager_SetTask(FieldCommTask_EnterBattleRoom, 30);
    }
}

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
