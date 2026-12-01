#include "global.h"

#include "brightness.h"
#include "heap.h"
#include "sys_task_api.h"
#include "overlay_07_battle_anim_system.h"

s32 ov07_0221C69C(void);


void ov07_0221D330(SysTask *arg0, void *arg1);
void ov07_0221D2F4(BattleAnimBrightnessTask *arg0, s32 arg1);

void ov07_0221D330(SysTask *task, void *data) {
    BattleAnimBrightnessTask *ptr = data;
    DoAllScreenBrightnessTransitionStep();
    if (IsBrightnessTransitionActive(1U) != 0) {
        if (ptr->done != 0) {
            Heap_Free(ptr);
            SysTask_Destroy(task);
            ov07_0221C69C();
            return;
        }
        ov07_0221D2F4(ptr, 0);
        ptr->done = 1;
    }
}
