#include "global.h"

#include "screen_fade_internal.h"
#include "sys_task_api.h"

s32 sub_020131F4(s32, s32);

void sub_020134BC(SysTask *arg0, HardwareWindowVisibility *arg1);

void sub_020134BC(SysTask *task, HardwareWindowVisibility *arg1) {
    sub_020131F4(arg1->windowMask, arg1->screen);
    SysTask_Destroy(task);
}

s32 sub_02013220(s32, s32, s32, s32);

void sub_020134D0(SysTask *arg0, HardwareWindowInsidePlane *arg1);

void sub_020134D0(SysTask *task, HardwareWindowInsidePlane *arg1) {
    sub_02013220(arg1->wnd, arg1->applyColorEffect, arg1->windowID, arg1->screen);
    SysTask_Destroy(task);
}

s32 sub_020132A8(s32, s32, s32);

void sub_020134EC(SysTask *arg0, HardwareWindowOutsidePlane *arg1);

void sub_020134EC(SysTask *task, HardwareWindowOutsidePlane *arg1) {
    sub_020132A8(arg1->wnd, arg1->applyColorEffect, arg1->screen);
    SysTask_Destroy(task);
}
