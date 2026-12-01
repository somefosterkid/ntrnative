#include "global.h"

#include "overlay_80_022310C4.h"
#include "sys_task.h"

SysTask *ov80_022313C8(SysTaskFunc callback);

SysTask *ov80_022313C0(SysTaskFunc callback, void *param) {
    return ov80_022313C8(callback);
}
