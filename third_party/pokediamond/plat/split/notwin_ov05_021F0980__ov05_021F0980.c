#include <nitro.h>

#include "billboard.h"
#include "map_object.h"

typedef struct UnkStruct_ov05_021F0880 {
    s16 unk_00;
    s16 unk_02;
    int unk_04;
    Billboard *unk_08;
} UnkStruct_ov05_021F0880;

int ov05_021F2FAC(int param0);
int ov05_021F1DFC(MapObject *mapObj);

typedef struct UnkStruct_ov05_021FC494 {
    fx32 val[8];
} UnkStruct_ov05_021FC494;

extern const UnkStruct_ov05_021FC494 ov05_021FC494;

void ov05_021F0980(MapObject *mapObj, Billboard *param1, UnkStruct_ov05_021F0880 *param2, int param3)
{
    if (param3 != param2->unk_00) {
        int v0 = ov05_021F2FAC(param3);

        Billboard_SetAnimNum(param1, v0);
        Billboard_SetAnimFrameNum(param1, 0);
        param2->unk_02 = 0;
    }

    if (param2->unk_04 != 8) {
        param2->unk_02 = 0;
    }

    if (ov05_021F1DFC(mapObj) == 0) {
        UnkStruct_ov05_021FC494 v1 = ov05_021FC494;

        Billboard_AdvanceAnim(param1, v1.val[param2->unk_02]);
        param2->unk_02++;

        if (v1.val[param2->unk_02] == 0) {
            param2->unk_02 = 0;
        }
    }
}
