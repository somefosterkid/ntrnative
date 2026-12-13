/* ov84_021D8150: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "sys_task_manager.h"

#include "../notwin/overlay_84_thumb2.h"

void SysTask_Destroy(SysTask *task);

void ov84_021D8150(SysTask *task, UnkStruct_ov84_021D8150 *data)
{
    int ev;
    int sum;

    switch (data->state) {
    case 0:
        data->blendFn(data->plane1, data->plane2, 0, 16);
        data->state++;
        break;
    case 1:
        Bg_SetPriority(data->bgLayer1, 2);
        Bg_SetPriority(data->bgLayer0, 3);
        data->state++;
        break;
    case 2:
        sum = data->ev + data->evSpeed;
        ev = sum >> 12;
        data->ev = sum;
        if (ev >= 16) {
            ev = 16;
        }
        data->evFn(ev, 16 - ev);
        if (ev >= 16) {
            data->task = NULL;
            SysTask_Destroy(task);
        }
        break;
    }
}
