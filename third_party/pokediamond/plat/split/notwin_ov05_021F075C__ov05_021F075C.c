#include <nitro.h>

#include "overlay005/ov5_021ECE40.h"

#include "billboard.h"
#include "map_object.h"

typedef struct UnkStruct_ov05_021F075C {
    s16 unk_00;
} UnkStruct_ov05_021F075C;

void ov05_021F194C(Billboard *param0);

void ov05_021F075C(MapObject *mapObj, Billboard *param1, UnkStruct_ov05_021F075C *param2, int param3)
{
    if (param3 != param2->unk_00) {
        int v0 = ov5_021EDF18(param3);
        Billboard_SetAnimNum(param1, v0);
        Billboard_SetAnimFrameNum(param1, 0);
    } else {
        ov05_021F194C(param1);
    }

    Billboard_AdvanceAnim(param1, 0);
}
