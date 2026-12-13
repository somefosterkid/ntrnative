#include "underground/comm_manager.h"

#include <nitro.h>
#include <string.h>

#include "generated/trainer_score_events.h"

#include "field/field_system.h"
#include "functypes/funcptr_020598EC.h"
#include "underground/manager.h"
#include "underground/mining.h"
#include "underground/player.h"
#include "underground/secret_bases.h"
#include "underground/traps.h"

#include "comm_manager.h"
#include "comm_player_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "field_comm_manager.h"
#include "field_system.h"
#include "game_records.h"
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system_flags.h"
#include "unk_02033200.h"
#include "vars_flags.h"

void CommManUnderground_SetFieldCommManTask(FieldCommTask task, int timer);
static void CommManUnderground_SendInitialDataTask(void);
static void CommManUnderground_WaitForRoarkSceneTask(void);
static void CommManUnderground_DelayTask(void);
static void CommManUnderground_CheckForConnectionsTask(void);
static void CommManUnderground_ConnectTaskClient(void);
static void CommManUnderground_WaitForDataReadTaskClient(void);
static void CommManUnderground_WaitForFlagDataReceiptTaskClient(void);
static void CommManUnderground_WaitForTrapDataReceiptTaskClient(void);
static void CommManUnderground_WaitForBaseDataReceiptTaskClient(void);
void CommManUnderground_MainTaskClient(void);
static void CommManUnderground_BaseTransitionStartTaskClient(void);
static void CommManUnderground_BaseTransitionTaskClient(void);
void CommManUnderground_BaseTransitionEndTaskClient(void);
static void CommManUnderground_RestartTaskServer(void);
static void CommManUnderground_WaitUntilAloneTaskServer(void);
void CommManUnderground_RestartTaskClient(void);
static void CommManUnderground_CloseSecretBaseTask(void);
static void CommManUnderground_ConnectTaskServer(void);
static void CommManUnderground_MainTaskServer(void);
static void CommManUnderground_BaseTransitionStartTaskServer(void);
static void CommManUnderground_BaseTransitionTaskServer(void);
static void CommManUnderground_BaseTransitionEndTaskServer(void);
static void CommManUnderground_ExitUndergroundTask(void);
static void CommManUnderground_BaseTransitionStartTaskAlone(void);
static void CommManUnderground_BaseTransitionTaskAlone(void);
static void CommManUnderground_BaseTransitionEndTaskAlone(void);
static void CommManUnderground_ClosedBaseTransitionStartTask(void);
static void CommManUnderground_ClosedBaseTransitionTask(void);
static void CommManUnderground_ClosedBaseTransitionEndTask(void);
static void CommManUnderground_ClosedBaseTask(void);
static void CommManUnderground_RestartClient(void);

void CommManUnderground_DebugPrintDummy(char *string);

void CommManUnderground_InitUnderground(FieldSystem *fieldSystem);

void CommManUnderground_EnterUnderground(void);

void CommManUnderground_ExitUnderground(void);

void CommManUnderground_CloseSecretBase(void);

void CommManUnderground_ReopenSecretBaseTask(void);

void CommManUnderground_ReopenSecretBase(void);

BOOL CommManUnderground_TryEnterBaseTransitionState(void);

BOOL CommManUnderground_TryExitBaseTransitionState(void);

BOOL CommManUnderground_IsInputAllowed(void);

void CommManUnderground_SetFieldCommManTask(FieldCommTask task, int timer);

void CommManUnderground_SendInitialDataTask(void);

void CommManUnderground_WaitForRoarkSceneTask(void);

void CommManUnderground_DelayTask(void);

void CommManUnderground_CheckForConnectionsTask(void);

void CommManUnderground_ConnectTaskClient(void);

void CommManUnderground_ConnectTaskServer(void);

void CommManUnderground_MainTaskServer(void);

void CommManUnderground_BaseTransitionStartTaskServer(void);

void CommManUnderground_BaseTransitionTaskServer(void);

void CommManUnderground_BaseTransitionEndTaskServer(void);

void CommManUnderground_WaitForDataReadTaskClient(void);

void CommManUnderground_WaitForFlagDataReceiptTaskClient(void);

void CommManUnderground_WaitForTrapDataReceiptTaskClient(void);

void CommManUnderground_WaitForBaseDataReceiptTaskClient(void);

void CommManUnderground_WaitUntilAloneTaskServer(void);

void CommManUnderground_RestartTaskServer(void);

void CommManUnderground_RestartTaskClient(void);

void CommManUnderground_ClosedBaseTask(void);

void CommManUnderground_CloseSecretBaseTask(void);

void CommManUnderground_RestartClient(void);

void CommManUnderground_MainTaskClient(void);

void CommManUnderground_BaseTransitionStartTaskClient(void);

void CommManUnderground_BaseTransitionTaskClient(void);

void CommManUnderground_BaseTransitionEndTaskClient(void)
{
    FieldCommunicationManager *fieldCommMan = FieldCommManager_Get();

    CommPlayerMan_Restart();

    if (sub_02033E68() || CommSys_CheckError()) {
        SecretBases_ResetAllBaseInfo();
        CommPlayerMan_Stop();
        UndergroundMan_ForceEndCurrentSysTask();
        CommManager_ResetUnderground();
        UndergroundPlayer_ResetHeldFlagInfo();
        CommManUnderground_SetFieldCommManTask(CommManUnderground_RestartTaskClient, 0);
    } else {
        CommManUnderground_SetFieldCommManTask(CommManUnderground_MainTaskClient, 0);
    }
}

void CommManUnderground_BaseTransitionStartTaskAlone(void);

void CommManUnderground_BaseTransitionTaskAlone(void);

void CommManUnderground_BaseTransitionEndTaskAlone(void);

void CommManUnderground_ClosedBaseTransitionStartTask(void);

void CommManUnderground_ClosedBaseTransitionTask(void);

void CommManUnderground_ClosedBaseTransitionEndTask(void);

void CommManUnderground_ExitUndergroundTask(void);
