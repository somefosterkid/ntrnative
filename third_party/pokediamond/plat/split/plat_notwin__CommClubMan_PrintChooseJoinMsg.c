/* CommClubMan_PrintChooseJoinMsg: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov06_022404D8.h"
#include "bg_window.h"
#include "render_window.h"
#include "sys_task.h"
#include "sys_task_manager.h"

extern CommClubManager *sCommClubMan;
void CommClubMan_SetTask(CommClubManTaskFunc param0);
void CommClubMan_PrintMessage(int param0, BOOL param1);
void CommClubMan_Run(SysTask *task, void *param1);
void CommClubMan_DisplayPersonalTrainerInfo(CommClubManager *param0);
void ov06_0223F3B8(SysTask *task, void *param1);

void CommClubMan_PrintChooseJoinMsg(CommClubManager *param0)
{
    if (!Window_IsInUse(&sCommClubMan->unk_30)) {
        Window_Add(sCommClubMan->fieldSystem->bgConfig, &sCommClubMan->unk_30, 3, 23, 2, 8, 4, 13, 201);
    }

    Window_DrawStandardFrame(&sCommClubMan->unk_30, 1, 985, 11);
    Window_FillTilemap(&sCommClubMan->unk_30, 15);
    Window_CopyToVRAM(&sCommClubMan->unk_30);

    param0->unk_97 = 1;

    SysTask_Start(CommClubMan_Run, param0, 0);
    CommClubMan_DisplayPersonalTrainerInfo(sCommClubMan);

    u32 msgs[17] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

    if (sCommClubMan->commType == 8) {
        CommClubMan_PrintMessage(sCommClubMan->unk_92 + 0x59, FALSE);
    } else {
        CommClubMan_PrintMessage(msgs[sCommClubMan->commType], FALSE);
    }

    CommClubMan_SetTask(ov06_0223F3B8);
}
