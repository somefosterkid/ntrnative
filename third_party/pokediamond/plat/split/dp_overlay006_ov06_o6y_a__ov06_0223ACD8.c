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

void ov06_0223ACD8(UnkStruct_ov06_0223ACD8 *param0, u32 param1)
{
    VecFx32 pos;

    ov06_0223ADB4(&param0->unk_08.mapObj, param0->unk_04, param1);
    MapObject_CopyPositionVector(param0->unk_08.mapObj, &pos);
    pos.z -= FX32_ONE * 16;
    ov06_0223AF7C(&param0->unk_34, pos.x, pos.y, pos.z);
    param0->state = 1;
}

void ov06_0223A868(UnkStruct_ov06_0223A7DC *param0);

void ov06_0223A944(SysTask *task, void *data);

Billboard *ov06_0223AEE8(UnkStruct_ov06_0223ADD4 *param0);
void ov06_0223AEF8(Billboard *billboard, fx32 scaleX);

void ov06_0223ADD4(UnkStruct_ov06_0223ADD4 *param0);
