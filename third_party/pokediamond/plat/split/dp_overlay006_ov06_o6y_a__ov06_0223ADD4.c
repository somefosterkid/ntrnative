#include <nitro.h>

#include "billboard.h"
#include "map_object.h"
#include "sys_task.h"
#include "notwin/ov06_0223A7DC.h"

#include "assert.h"

void ov06_0223A7DC(UnkStruct_ov06_0223A7DC *param0);

void ov06_0223ACD8(UnkStruct_ov06_0223ACD8 *param0, u32 param1);

void ov06_0223A868(UnkStruct_ov06_0223A7DC *param0);

void ov06_0223A944(SysTask *task, void *data);

Billboard *ov06_0223AEE8(UnkStruct_ov06_0223ADD4 *param0);
void ov06_0223AEF8(Billboard *billboard, fx32 scaleX);

void ov06_0223ADD4(UnkStruct_ov06_0223ADD4 *param0)
{
    VecFx32 offset;
    Billboard *billboard = ov06_0223AEE8(param0);

    param0->state = 1;
    MapObject_SetHidden(param0->mapObj, FALSE);
    ov06_0223AEF8(billboard, 0);
    ov06_0223A350(&param0->scaleX, 0, FX32_CONST(1.5), 6);
    ov06_0223A350(&param0->offsetY, FX32_ONE * 32, 0, 44);

    offset.x = 0;
    offset.y = param0->offsetY.value;
    offset.z = 0;
    MapObject_SetSpritePosOffset(param0->mapObj, &offset);
}
