/* BattleSubscreen_StartPanelSlide: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov11_0225902C.h"

void SysTask_SlidePanel(SysTask *, void *);

void BattleSubscreen_StartPanelSlide(UnkStruct_ov11_02259098 *arg0, s32 arg1, s32 arg2) {
    s32 temp_r4;

    temp_r4 = arg2 << 8;
    if (arg0->unk_6E0 != temp_r4) {
        arg0->unk_6E4 = arg1;
        arg0->unk_6E8 = temp_r4;
        SysTask_Start(SysTask_SlidePanel, arg0, 0x4B0U);
    }
}
