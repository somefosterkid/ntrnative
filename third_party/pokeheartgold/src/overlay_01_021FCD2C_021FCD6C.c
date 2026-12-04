#include "global.h"

#include "overlay_01_021FCD2C.h"
#include "sys_task.h"

s32 ov01_021FCD6C(SysTask *task) {
    UnkStruct_ov5_021F0FB8 *data = SysTask_GetData(task);

    return data->unk_08;
}
