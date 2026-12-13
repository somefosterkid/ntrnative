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

typedef struct UnkStruct_ov05_021FC42C {
    fx32 val[4];
} UnkStruct_ov05_021FC42C;

extern const UnkStruct_ov05_021FC42C ov05_021FC42C;

void ov05_021F0904(MapObject *mapObj, Billboard *param1, UnkStruct_ov05_021F0880 *param2, int param3)
{
    if (param3 != param2->unk_00) {
        int v0 = ov05_021F2FAC(param3);

        Billboard_SetAnimNum(param1, v0);
        Billboard_SetAnimFrameNum(param1, 0);
        param2->unk_02 = 0;
    }

    if (param2->unk_04 != 7) {
        param2->unk_02 = 0;
    }

    if (ov05_021F1DFC(mapObj) == 0) {
        UnkStruct_ov05_021FC42C v1 = ov05_021FC42C;

        Billboard_AdvanceAnim(param1, v1.val[param2->unk_02]);
        param2->unk_02++;

        if (v1.val[param2->unk_02] == 0) {
            param2->unk_02 = 0;
        }
    }
}
