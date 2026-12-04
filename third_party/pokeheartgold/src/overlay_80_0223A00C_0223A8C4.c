#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "linear_interpolation_task.h"

void ov80_0223A8C4(LinearInterpolationTaskFX32 *param0, fx32 param1, fx32 param2, int param3);
BOOL ov80_0223A8D4(LinearInterpolationTaskFX32 *param0);
VecFx32 ov80_0223A91C(fx32 param0, fx32 param1, fx32 param2);

void ov80_0223A8C4(LinearInterpolationTaskFX32 *param0, fx32 param1, fx32 param2, int param3) {
    param0->currentValue = param1;
    param0->startValue = param1;
    param0->delta = param2 - param1;
    param0->numSteps = param3;
    param0->currentStep = 0;
}

BOOL ov80_0223A8D4(LinearInterpolationTaskFX32 *param0) {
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

VecFx32 ov80_0223A91C(fx32 param0, fx32 param1, fx32 param2) {
    VecFx32 v0;

    v0.x = param0;
    v0.y = param1;
    v0.z = param2;
    return v0;
}
