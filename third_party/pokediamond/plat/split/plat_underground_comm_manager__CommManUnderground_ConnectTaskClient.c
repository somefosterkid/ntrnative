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
void CommManUnderground_SendInitialDataTask(void);
static void CommManUnderground_WaitForRoarkSceneTask(void);
static void CommManUnderground_DelayTask(void);
static void CommManUnderground_CheckForConnectionsTask(void);
void CommManUnderground_ConnectTaskClient(void);
static void CommManUnderground_WaitForDataReadTaskClient(void);
static void CommManUnderground_WaitForFlagDataReceiptTaskClient(void);
static void CommManUnderground_WaitForTrapDataReceiptTaskClient(void);
static void CommManUnderground_WaitForBaseDataReceiptTaskClient(void);
static void CommManUnderground_MainTaskClient(void);
static void CommManUnderground_BaseTransitionStartTaskClient(void);
static void CommManUnderground_BaseTransitionTaskClient(void);
static void CommManUnderground_BaseTransitionEndTaskClient(void);
static void CommManUnderground_RestartTaskServer(void);
static void CommManUnderground_WaitUntilAloneTaskServer(void);
static void CommManUnderground_RestartTaskClient(void);
void CommManUnderground_CloseSecretBaseTask(void);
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

extern FieldCommunicationManager *sFieldCommMan;

void CommManUnderground_ConnectTaskClient(void)
{
    if (sFieldCommMan->timer != 0) {
        sFieldCommMan->timer--;
    }

    if (sub_02033E68() || CommSys_CheckError() || sFieldCommMan->timer == 0) {
        CommManager_ResetUnderground();
        CommManUnderground_SetFieldCommManTask(CommManUnderground_RestartTaskClient, 0);
    } else if (CommSys_IsPlayerConnected(CommSys_CurNetId())) {
        if (sFieldCommMan->timer != 0) {
            sFieldCommMan->timer--;

            if (CommSys_SendRingRemainingSize() != COMM_RING_BUFFER_SIZE) {
                return;
            }
        }

        UndergroundMan_ForceEndCurrentSysTask();
        CommPlayer_CopyPersonal(0);

        Traps_EndCurrentTrapEffectServer(0, 0, NULL, NULL);
        Traps_ForceEndCurrentTrapEffectClient(0, TRUE);

        CommInfo_InitPlayer(0);
        CommPlayer_Destroy(0, FALSE, FALSE);
        sub_02059570();

        CommManUnderground_SetFieldCommManTask(CommManUnderground_WaitForDataReadTaskClient, 10);
        return;
    }
}
