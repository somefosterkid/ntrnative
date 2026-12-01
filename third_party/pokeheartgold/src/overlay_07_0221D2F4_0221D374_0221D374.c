#include "global.h"

#include "brightness.h"
#include "heap.h"
#include "sys_task_api.h"
#include "overlay_07_battle_anim_system.h"

void ov07_0221D2F4(BattleAnimBrightnessTask *, s32);

void ov07_0221D330(SysTask *task, void *data);


void ov07_0221D374(BattleAnimSystem *arg0, s32 arg1, s32 arg2);

void ov07_0221D374(BattleAnimSystem *arg0, s32 arg1, s32 arg2) {
    BattleAnimBrightnessTask *work = Heap_Alloc(*(enum HeapID *)arg0, sizeof(BattleAnimBrightnessTask));
    u32 **script;

    MI_CpuFill8(work, 0, sizeof(BattleAnimBrightnessTask));
    work->ctx = arg0;
    script = &arg0->scriptPtr;
    *script += 1;
    work->stepCount = (u8) * *script;
    *script += 1;
    ScreenBrightnessData_InitAll();
    ov07_0221D2F4(work, 1);
    SysTask_CreateOnMainQueue(ov07_0221D330, work, 0x1001);
}
