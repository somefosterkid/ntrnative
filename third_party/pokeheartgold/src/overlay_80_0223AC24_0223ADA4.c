#include "global.h"

#include "sys_task_api.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "overlay_80_brightness_fade_task.h"
#include "linear_interpolation_task.h"

s32 ov80_0223AD5C(s32, s32);

void ov80_0223ADA4(SysTask *arg0, void *arg1);

void ov80_0223ADB8(LinearInterpolationTaskS32 *param0, fx32 param1, fx32 param2, int param3);

void ov80_0223ADA4(SysTask *task, void *arg1) {
    ov80_0223AD5C(*((s32 *)&((BrightnessFadeTask *)arg1)->screen), *(s32 *)arg1);
    SysTask_Destroy(task);
}

void ov80_0223ADB8(LinearInterpolationTaskS32 *param0, fx32 param1, fx32 param2, int param3) {
    param0->currentValue = param1;
    param0->startValue = param1;
    param0->delta = param2 - param1;
    param0->numSteps = param3;
    param0->currentStep = 0;
}
