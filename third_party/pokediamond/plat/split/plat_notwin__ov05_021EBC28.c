/* ov05_021EBC28: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sys_task_extensions.h"
#include "sys_task_manager.h"

s32 ov05_021EB764(s32, s32, s32 *);
extern s32 ov05_021F7950;

void ov05_021EBC28(SysTask *arg0, s32 arg1) {
    if (ov05_021EB764(arg1, 4, &ov05_021F7950) == 1) {
        SysTask_FinishAndFreeParam(arg0);
    }
}
