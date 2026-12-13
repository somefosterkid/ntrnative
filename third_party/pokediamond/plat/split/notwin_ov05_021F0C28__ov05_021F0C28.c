#include <nitro.h>

#include "overlay005/ov5_021ECE40.h"

#include "billboard.h"
#include "map_object.h"

typedef struct UnkStruct_ov05_021F0C28 {
    s16 unk_00;
    u8 unk_02[0x2];
    int unk_04;
    Billboard *unk_08;
} UnkStruct_ov05_021F0C28;

void ov05_021F19A4(MapObject *mapObj, Billboard *param1);

void ov05_021F0C28(MapObject *mapObj)
{
    int v0, v1;
    UnkStruct_ov05_021F0C28 *v2 = sub_02062AF0(mapObj);
    Billboard *v3 = v2->unk_08;

    v2 = sub_02062AF0(mapObj);

    if (ov5_021EDD94(mapObj) == 1) {
        return;
    }

    if (v3 == NULL) {
        return;
    }

    v0 = MapObject_GetFacingDir(mapObj);
    v1 = sub_02062A14(mapObj);

    switch (v1) {
    case 0x0: {
        int v4;

        if ((v0 == 0) || (v0 == 1)) {
            v4 = 0;
        } else {
            v4 = 1;
        }

        if ((Billboard_GetAnimNum(v3) != v4) || (v2->unk_04 == 0x0)) {
            Billboard_SetAnimNum(v3, v4);
            Billboard_SetAnimFrameNum(v3, 0);
            Billboard_AdvanceAnim(v3, 0);
        }

        Billboard_AdvanceAnim(v3, 0);
    } break;
    default: {
        int v5;
        fx32 v6 = 0;

        if ((v0 == 0) || (v0 == 1)) {
            v5 = 0;
        } else {
            v5 = 1;
        }

        if (Billboard_GetAnimNum(v3) != v5) {
            Billboard_SetAnimNum(v3, v5);
            Billboard_SetAnimFrameNum(v3, 0);
        }

        Billboard_AdvanceAnim(v3, FX32_ONE);
    } break;
    }

    v2->unk_00 = v0;
    v2->unk_04 = sub_02062A14(mapObj);

    ov5_021EDEB4(mapObj, v3);
    ov05_021F19A4(mapObj, v3);
}
