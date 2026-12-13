/* ov06_022406D4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field_comm_manager.h"
#include "sys_task.h"
#include "sys_task_manager.h"

void ov06_022406EC(SysTask *, void *);

void ov06_022406D4(void *arg0) {
    FieldCommManager_ReconnectBattleClient();
    SysTask_Start(ov06_022406EC, arg0, 0U);
}
