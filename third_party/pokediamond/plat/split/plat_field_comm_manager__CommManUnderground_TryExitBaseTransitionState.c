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
void CommManUnderground_BaseTransitionEndTaskAlone(void);
void CommManUnderground_BaseTransitionEndTaskClient(void);
void CommManUnderground_BaseTransitionEndTaskServer(void);
void CommManUnderground_BaseTransitionStartTaskAlone(void);
void CommManUnderground_BaseTransitionStartTaskClient(void);
void CommManUnderground_BaseTransitionStartTaskServer(void);
void CommManUnderground_BaseTransitionTaskAlone(void);
void CommManUnderground_BaseTransitionTaskClient(void);
void CommManUnderground_BaseTransitionTaskServer(void);
void CommManUnderground_CheckForConnectionsTask(void);
void CommManUnderground_ClosedBaseTask(void);
void CommManUnderground_ClosedBaseTransitionEndTask(void);
void CommManUnderground_ClosedBaseTransitionStartTask(void);
void CommManUnderground_ClosedBaseTransitionTask(void);
void CommManUnderground_MainTaskClient(void);
void CommManUnderground_MainTaskServer(void);
void CommManUnderground_SetFieldCommManTask(FieldCommTask task, int timer);
void CommManUnderground_WaitForBaseDataReceiptTaskClient(void);
void CommManUnderground_WaitForDataReadTaskClient(void);
void CommManUnderground_WaitForFlagDataReceiptTaskClient(void);
void CommManUnderground_WaitForTrapDataReceiptTaskClient(void);
BOOL CommManUnderground_TryEnterBaseTransitionState(void);

BOOL CommManUnderground_TryExitBaseTransitionState(void)
{
    FieldCommTask currentTask = sFieldCommMan->task;
    FieldCommTask moveTaskServer = CommManUnderground_BaseTransitionTaskServer;
    FieldCommTask moveTaskClient = CommManUnderground_BaseTransitionTaskClient;
    FieldCommTask moveTaskAlone = CommManUnderground_BaseTransitionTaskAlone;
    FieldCommTask moveTaskClosedBase = CommManUnderground_ClosedBaseTransitionTask;

    if (currentTask == moveTaskServer) {
        CommManUnderground_SetFieldCommManTask(CommManUnderground_BaseTransitionEndTaskServer, 0);
        return TRUE;
    } else if (moveTaskClient == currentTask) {
        CommManUnderground_SetFieldCommManTask(CommManUnderground_BaseTransitionEndTaskClient, 0);
        return TRUE;
    } else if (moveTaskAlone == currentTask) {
        CommManUnderground_SetFieldCommManTask(CommManUnderground_BaseTransitionEndTaskAlone, 0);
        return TRUE;
    } else if (moveTaskClosedBase == currentTask) {
        CommManUnderground_SetFieldCommManTask(CommManUnderground_ClosedBaseTransitionEndTask, 0);
        return TRUE;
    }

    return FALSE;
}

BOOL CommManUnderground_IsInputAllowed(void);

