/* ov81_022394BC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "nitro/gx/g2.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/TradeSendPhase_DeleteBallSprites.h"

void ov81_0223953C(SysTask *, void *);

void ov81_022394BC(UnkStruct_ov81_022394BC_1 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp0;
    s32 temp_r1;
    UnkStruct_ov81_022394BC *temp_r0;

    sp0 = arg2;
    temp_r0 = Heap_Alloc(0x3AU, 0x14U);
    if (temp_r0 != NULL) {
        temp_r0->unk_00 = arg0;
        temp_r0->unk_04 = (s32) (arg1 << 0xC);
        temp_r1 = sp0 << 0xC;
        temp_r0->unk_08 = temp_r1;
        temp_r0->unk_0C = (s32) ((s32) (temp_r1 - temp_r0->unk_04) / arg3);
        temp_r0->unk_10 = arg3;
        arg0->unk_64 = SysTask_ExecuteOnVBlank(ov81_0223953C, temp_r0, 0U);
        G2x_SetBlendBrightness_(0x04000050U, 1, arg1);
    }
}
