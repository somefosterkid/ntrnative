#include "global.h"
struct UnkStruct_ov22_0225AB54;
#include "constants/heap.h"
#include "bg_window.h"
#include "overlay_41_unk_struct_ov22_0225ab54.h"
#include "linear_interpolation_task.h"

void ov41_0224B310(struct UnkStruct_ov22_0225AB54 *arg0);

void ov41_0224B31C(LinearInterpolationTaskFX32 *param0, fx32 param1, fx32 param2, int param3);
BOOL ov41_0224B32C(LinearInterpolationTaskFX32 *param0);

void ov41_0224B310(UnkStruct_ov22_0225AB54 *arg0) {
    s32 v0;

    v0 = *((s32 *)&arg0->unk_20) - 1;
    if (v0 >= 0) {
        *((s32 *)&arg0->unk_20) = v0;
    }
}

void ov41_0224B31C(LinearInterpolationTaskFX32 *param0, fx32 param1, fx32 param2, int param3) {
    param0->currentValue = param1;
    param0->startValue = param1;
    param0->delta = param2 - param1;
    param0->numSteps = param3;
    param0->currentStep = 0;
}

BOOL ov41_0224B32C(LinearInterpolationTaskFX32 *param0) {
    fx32 v0;

    v0 = FX_MulInline(param0->delta, param0->currentStep << 12);
    v0 = FX_Div(v0, param0->numSteps << 12);

    param0->currentValue = v0 + param0->startValue;

    if ((param0->currentStep + 1) <= param0->numSteps) {
        param0->currentStep++;
        return 0;
    }

    param0->currentStep = param0->numSteps;

    return 1;
}
