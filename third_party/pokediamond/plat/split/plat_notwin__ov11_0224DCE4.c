/* BattleDisplay_InitTaskThrowTrainerBall: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "sys_task_manager.h"

#include "../notwin/ov11_0224DB4C.h"

void Task_ThrowTrainerBall(SysTask *, void *);
s32 sub_0206AA30(u8);
SysTask *SysTask_CreateOnMainQueue(SysTaskFunc callback, void *param, u32 priority);

void BattleDisplay_InitTaskThrowTrainerBall(s32 arg0, UnkStruct_ov11_0224DCE4_2 *arg1, UnkStruct_ov11_0224DCE4_1 *arg2) {
    s32 var_r0;
    UnkStruct_ov11_0224DCE4 *temp_r0;
    UnkStruct_ov11_0224DCE4_3 *temp_r0_2;

    temp_r0 = Heap_Alloc(5U, 0x1CU);
    var_r0 = 0;
    temp_r0->unk_0A = 0;
    temp_r0->unk_00 = arg0;
    temp_r0->unk_08 = (u8) arg2->unk_00;
    temp_r0->unk_10 = (s32) arg2->unk_01;
    temp_r0->unk_09 = (u8) arg1->unk_194;
    temp_r0->unk_04 = arg1;
    if (1 & arg1->unk_195) {
        temp_r0->unk_0B = 2;
    } else {
        temp_r0_2 = BattleSystem_GetTrainer(arg0, arg1->unk_194);
        temp_r0->unk_0B = 0;
        var_r0 = sub_0206AA30(temp_r0_2->unk_01);
    }
    temp_r0->unk_0C = var_r0;
    SysTask_CreateOnMainQueue(Task_ThrowTrainerBall, temp_r0, 0U);
}
