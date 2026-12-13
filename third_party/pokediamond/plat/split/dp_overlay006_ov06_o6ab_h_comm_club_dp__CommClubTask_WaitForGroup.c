#include "pch/global_pch.h"

#include <nitro.h>

#include "constants/communication/comm_type.h"

#include "field/field_system.h"

#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "field_comm_manager.h"
#include "field_message.h"
#include "sys_task.h"
#include "text.h"
#include "unk_020363E8.h"

#include "notwin/ov06_022404D8.h"

extern CommClubManager *sCommClubMan;

void CommClubMan_SetTask(CommClubManTaskFunc param0);
void CommClubMan_PrintMessage(int param0, BOOL param1);
void CommClubTask_ExitGuestRoom(SysTask *task, void *param1);
BOOL ov7_0224B4E4(void);
void ov7_0224B3A8(CommClubManager *param0);

void CommClubTask_WaitForGroup(SysTask *task, void *param1)
{
    CommClubManager *commClubMan = (CommClubManager *)param1;

    if ((CommSys_CurNetId() == 0) && (CommSys_ConnectedCount() != commClubMan->connectedCnt)) {
        CommClubMan_SetTask(CommClubTask_ExitGuestRoom);
    } else if (ov7_0224B4E4() || CommSys_CheckError()) {
        CommClubMan_SetTask(CommClubTask_ExitGuestRoom);
        return;
    } else if (!CommSys_IsPlayerConnected(0)) {
        CommClubMan_SetTask(CommClubTask_ExitGuestRoom);
        return;
    } else if (CommList_Get(0, 5) != -1) {
        CommClubMan_SetTask(CommClubTask_ExitGuestRoom);
        return;
    } else if (CommTiming_IsSyncState(10)) {
        if (CommTool_IsInitialized()) {
            if (!FieldMessage_FinishedPrinting(sCommClubMan->printMsgIndex)) {
                Text_RemovePrinter(sCommClubMan->printMsgIndex);
            }

            commClubMan->connectedCnt = CommSys_ConnectedCount();
            ov7_0224B3A8(commClubMan);
            SysTask_Done(task);
            return;
        }
    }

    if (sCommClubMan->msgDelay != 0) {
        sCommClubMan->msgDelay--;

        if (sCommClubMan->msgDelay == 0) {
            int sWaitingForGroupMsg[] = {
                0, 0, 0,
                0x2C, 0x2C, 0x2C, 0x2D, 0x2E, 0x2F,
                0, 0, 0, 0, 0, 0, 0, 0
            };

            if (sCommClubMan->commType == 8) {
                CommClubMan_PrintMessage(0x63 + sCommClubMan->unk_92, 0);
            } else {
                CommClubMan_PrintMessage(sWaitingForGroupMsg[commClubMan->commType], 0);
            }
        }
    }
}
