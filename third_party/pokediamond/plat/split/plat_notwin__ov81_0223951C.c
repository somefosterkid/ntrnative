/* TradeSendPhase_FreeBrightnessAnimState: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sys_task_manager.h"

#include "../notwin/ov81_022393A4.h"

void SysTask_Destroy(SysTask *task);
void *sub_0201B6C8(SysTask *task);

void TradeSendPhase_FreeBrightnessAnimState(UnkStruct_ov81_0223951C *arg0) {
    SysTask *temp_r0;

    temp_r0 = arg0->unk_64;
    if (temp_r0 != NULL) {
        DeferredFree_Enqueue(sub_0201B6C8(temp_r0));
        SysTask_Destroy(arg0->unk_64);
        arg0->unk_64 = NULL;
    }
}
