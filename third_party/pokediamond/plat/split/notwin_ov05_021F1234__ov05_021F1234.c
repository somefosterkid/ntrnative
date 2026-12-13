#include <nitro.h>

#include "overlay005/ov5_021ECE40.h"

#include "billboard.h"
#include "map_object.h"

typedef struct UnkStruct_ov05_021F1234 {
    s8 unk_00;
    s8 unk_01;
    s8 unk_02;
    u8 unk_03_0 : 1;
    u8 unk_03_1 : 7;
    Billboard *unk_04;
} UnkStruct_ov05_021F1234;

extern void (*const ov05_021FC4D8[])(MapObject *, Billboard *, UnkStruct_ov05_021F1234 *, int);
void ov05_021F19A4(MapObject *mapObj, Billboard *param1);

void ov05_021F1234(MapObject *mapObj)
{
    int v0, v1;
    UnkStruct_ov05_021F1234 *v2 = sub_02062AF0(mapObj);
    Billboard *v3 = v2->unk_04;

    v2 = sub_02062AF0(mapObj);

    if (ov5_021EDD94(mapObj) == 1) {
        return;
    }

    if (v3 == NULL) {
        return;
    }

    v0 = MapObject_GetFacingDir(mapObj);
    v1 = sub_02062A14(mapObj);

    GF_ASSERT(v1 < 12);

    if ((v2->unk_02 == 0x0) && (v1 != v2->unk_02) && (v2->unk_03_0 == 0)) {
        v2->unk_00 = -1;
    }

    ov05_021FC4D8[v1](mapObj, v3, v2, v0);

    v2->unk_00 = v0;
    v2->unk_02 = v1;

    ov5_021EDEB4(mapObj, v3);
    ov05_021F19A4(mapObj, v3);
}
