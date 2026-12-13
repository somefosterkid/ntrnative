/* CommManUnderground_TryEnterBaseTransitionState: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field_comm_manager.h"
#include "functypes/funcptr_020598EC.h"

extern FieldCommunicationManager *sFieldCommMan;
void CommManUnderground_SetFieldCommManTask(FieldCommTask task, int timer);
void CommManUnderground_MainTaskServer(void);
void CommManUnderground_MainTaskClient(void);
void CommManUnderground_CheckForConnectionsTask(void);
void CommManUnderground_ClosedBaseTask(void);
void CommManUnderground_BaseTransitionStartTaskServer(void);
void CommManUnderground_BaseTransitionStartTaskClient(void);
void CommManUnderground_BaseTransitionStartTaskAlone(void);
void CommManUnderground_ClosedBaseTransitionStartTask(void);

BOOL CommManUnderground_TryEnterBaseTransitionState(void)
{
    FieldCommunicationManager *fieldCommMan = sFieldCommMan;

    FieldCommTask currentTask = fieldCommMan->task;
    FieldCommTask mainTaskServer = CommManUnderground_MainTaskServer;
    FieldCommTask mainTaskClient = CommManUnderground_MainTaskClient;
    FieldCommTask mainTaskAlone = CommManUnderground_CheckForConnectionsTask;
    FieldCommTask mainTaskClosedBase = CommManUnderground_ClosedBaseTask;
    FieldCommTask baseTransitionTasks[] = {
        CommManUnderground_BaseTransitionStartTaskServer,
        CommManUnderground_BaseTransitionStartTaskClient,
        CommManUnderground_BaseTransitionStartTaskAlone,
        CommManUnderground_ClosedBaseTransitionStartTask
    };

    if (currentTask == mainTaskServer) {
        CommManUnderground_SetFieldCommManTask(CommManUnderground_BaseTransitionStartTaskServer, 0);
        return TRUE;
    } else if (mainTaskClient == currentTask) {
        CommManUnderground_SetFieldCommManTask(CommManUnderground_BaseTransitionStartTaskClient, 0);
        return TRUE;
    } else if (mainTaskAlone == currentTask) {
        CommManUnderground_SetFieldCommManTask(CommManUnderground_BaseTransitionStartTaskAlone, 0);
        return TRUE;
    } else if (mainTaskClosedBase == currentTask) {
        CommManUnderground_SetFieldCommManTask(CommManUnderground_ClosedBaseTransitionStartTask, 0);
        return TRUE;
    }

    for (u32 i = 0; i < 4; i++) {
        if (currentTask == baseTransitionTasks[i]) {
            return TRUE;
        }
    }

    return FALSE;
}
