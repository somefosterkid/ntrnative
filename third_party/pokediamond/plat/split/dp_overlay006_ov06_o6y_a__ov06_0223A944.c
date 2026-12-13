#include <nitro.h>

#include "billboard.h"
#include "map_object.h"
#include "sys_task.h"
#include "notwin/ov06_0223A7DC.h"

#include "assert.h"

/* D/P link names (plat SysTask_Done, MapObject_GetPosPtr) */
void SysTask_Destroy(SysTask *task);
void MapObject_CopyPositionVector(const MapObject *mapObj, VecFx32 *pos);

void ov06_0223A7DC(UnkStruct_ov06_0223A7DC *param0);

void ov06_0223ACD8(UnkStruct_ov06_0223ACD8 *param0, u32 param1);

void ov06_0223A868(UnkStruct_ov06_0223A7DC *param0);

void ov06_0223A944(SysTask *task, void *data)
{
    UnkStruct_ov06_0223A7DC *param0 = data;

    switch (param0->taskState) {
    case 0:
        ov06_0223AA78(&param0->unk_40, &param0->unk_11C);
        param0->taskState++;
        break;
    case 1:
        ov06_02239714(&param0->unk_04);
        param0->taskState++;
        break;
    case 2:
        ov06_022396BC(&param0->unk_04);

        if (ov06_02239728(&param0->unk_04) == 5) {
            param0->taskState++;
        }
        break;
    case 3:
        param0->state = 5;
        SysTask_Destroy(task);
        break;
    }
}

Billboard *ov06_0223AEE8(UnkStruct_ov06_0223ADD4 *param0);
void ov06_0223AEF8(Billboard *billboard, fx32 scaleX);

void ov06_0223ADD4(UnkStruct_ov06_0223ADD4 *param0);
