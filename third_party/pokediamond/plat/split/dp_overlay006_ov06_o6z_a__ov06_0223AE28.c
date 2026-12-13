#include <nitro.h>

#include "billboard.h"
#include "field/field_system.h"
#include "gx_layers.h"
#include "map_object.h"
#include "math_util.h"
#include "notwin/ov06_0223A7DC.h"

Billboard *ov06_0223AEE8(UnkStruct_ov06_0223ADD4 *param0);
void ov06_0223AEF8(Billboard *billboard, fx32 scaleX);
void ov06_0223972C(GXBanks *banks);
int TVCommercial_GetUnlockedMessages(FieldSystem *fieldSystem, u8 *messages);

BOOL ov06_0223AE28(UnkStruct_ov06_0223ADD4 *param0)
{
    BOOL done;
    VecFx32 offset;
    Billboard *billboard = ov06_0223AEE8(param0);

    switch (param0->state) {
    case 1:
        param0->counter++;
        done = ov06_0223A35C(&param0->scaleX, param0->counter);
        ov06_0223AEF8(billboard, param0->scaleX.value);

        if (done == TRUE) {
            ov06_0223A350(&param0->scaleX, FX32_CONST(1.5), FX32_ONE, 2);
            param0->counter = 0;
            param0->state++;
        }
        break;
    case 2:
        param0->counter++;
        done = ov06_0223A35C(&param0->scaleX, param0->counter);
        ov06_0223AEF8(billboard, param0->scaleX.value);

        if (done == TRUE) {
            param0->counter = 0;
            param0->state++;
        }
        break;
    case 3:
        param0->counter++;
        done = ov06_0223A35C(&param0->offsetY, param0->counter);
        offset.x = 0;
        offset.y = param0->offsetY.value;
        offset.z = 0;
        MapObject_SetSpritePosOffset(param0->mapObj, &offset);

        if (done == TRUE) {
            param0->state++;
        }
        break;
    case 4:
        return TRUE;
    }

    return FALSE;
}

void ov06_0223B174(UnkStruct_ov06_0223AF7C *param0);

void ov06_0223AD24(UnkStruct_ov06_0223ACD8 *param0);

void ov06_022396A0(UnkStruct_ov06_02239714 *param0, FieldSystem *fieldSystem, int param2, int param3);

u8 ov06_022491FC(FieldSystem *fieldSystem);
