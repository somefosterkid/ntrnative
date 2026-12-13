/* SysTask_FlyInMessageBox: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "sys_task_manager.h"

#include "../notwin/SysTask_DrawSprites.h"

void SysTask_Destroy(SysTask *task);

void SysTask_FlyInMessageBox(SysTask *arg0, UnkStruct_SysTask_FlyInMessageBox *arg1) {
    arg1->unk_2434 = (s32) (arg1->unk_2434 + 3);
    Bg_SetOffset(arg1->unk_04, 1U, 3U, arg1->unk_2434);
    if (arg1->unk_2434 == 0) {
        SysTask_Destroy(arg0);
    }
}
