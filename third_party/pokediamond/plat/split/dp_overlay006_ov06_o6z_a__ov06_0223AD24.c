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

BOOL ov06_0223AE28(UnkStruct_ov06_0223ADD4 *param0);

void ov06_0223B174(UnkStruct_ov06_0223AF7C *param0);

void ov06_0223AD24(UnkStruct_ov06_0223ACD8 *param0)
{
    switch (param0->state) {
    case 1:
        if (ov06_0223AFF4(&param0->unk_34) == TRUE) {
            param0->state++;
        }
        break;
    case 2:
        ov06_0223ADD4(&param0->unk_08);
        ov06_0223B174(&param0->unk_34);
        ov06_0223AFF4(&param0->unk_34);
        param0->state++;
        break;
    case 3:
        ov06_0223AFF4(&param0->unk_34);

        if (ov06_0223AE28(&param0->unk_08)) {
            param0->state++;
        }
        break;
    case 4:
        param0->state++;
        break;
    case 5:
        break;
    }
}

void ov06_022396A0(UnkStruct_ov06_02239714 *param0, FieldSystem *fieldSystem, int param2, int param3);

u8 ov06_022491FC(FieldSystem *fieldSystem);
