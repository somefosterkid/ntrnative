#include "global.h"

#include "bg_window.h"
#include "screen_fade_fx.h"
#include "screen_fade_internal.h"
#include "sys_task.h"
#include "sys_task_api.h"

void sub_02012E6C(CircleWipe *wipe, const CircleWipeParam *param, int steps, int framesPerStep, enum DSScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *hblanks, enum HeapID heapID) {
    UnkStruct_02010FC0 *buf;

    sub_02010E64(&wipe->unk_00, param->unk_08, screen, heapID);
    wipe->unk_14 = 0x7FFF80;
    wipe->unk_0C = param->unk_00;
    wipe->unk_10 = param->unk_02;
    wipe->unk_18 = param->unk_04;
    wipe->unk_1C = param->unk_04;
    wipe->unk_20 = 0xFFFF / steps;
    wipe->unk_24 = steps;
    wipe->unk_28 = framesPerStep;
    wipe->unk_2C = 0;
    wipe->unk_44 = hwSettings;
    wipe->unk_48 = hblanks;
    wipe->heapID = heapID;
    wipe->unk_34 = param->isOut;
    wipe->windowID = param->unk_08;
    wipe->screen = screen;
    wipe->unk_40 = 1;
    sub_020131AC(wipe);
    SysTask_CreateOnVWaitQueue(sub_02010F00, &wipe->unk_00, 0x3FFU);
    buf = sub_02010EE0(&wipe->unk_00, 0);
    sub_02010F84(hwSettings, param->inPlanes, param->outPlanes, param->unk_08, screen, buf->unk_300[0][0], 0, buf->unk_300[1][0], 0xC0, wipe->unk_34);
    if (param->unk_08 == 0) {
        sub_02011068(hwSettings, GX_WNDMASK_W0, screen, wipe->unk_34);
    } else {
        sub_02011068(hwSettings, GX_WNDMASK_W1, screen, wipe->unk_34);
    }
    sub_0200FF88(wipe->unk_48, wipe, sub_02010C38, screen, heapID);
}
