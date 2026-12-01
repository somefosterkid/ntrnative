#include "global.h"

#include "sys_task_api.h"
#include "overlay_96_unk_struct_ov96_0220_be28.h"

void ov96_0220C15C(SysTask *task, void *data);

void ov96_0220C3E0(UnkStruct_ov96_0220BE28 *arg0);

void ov96_0220C3E0(UnkStruct_ov96_0220BE28 *arg0) {
    arg0->state = 0;
    arg0->cnt = 0;
    arg0->busy = 1;
    arg0->task = SysTask_CreateOnMainQueue(ov96_0220C15C, arg0, 1U);
}
