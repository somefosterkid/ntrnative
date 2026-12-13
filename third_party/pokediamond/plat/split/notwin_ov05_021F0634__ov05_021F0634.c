#include <nitro.h>

#include "overlay005/ov5_021ECE40.h"

#include "billboard.h"
#include "map_object.h"

typedef struct UnkStruct_ov05_021F0634 {
    u8 unk_00[0x8];
    Billboard *unk_08;
    UnkStruct_ov5_021ED01C unk_0C;
} UnkStruct_ov05_021F0634;

void ov05_021F0634(MapObject *mapObj)
{
    UnkStruct_ov05_021F0634 *v1 = sub_02062AF0(mapObj);

    if (ov5_021EDD94(mapObj) == 1) {
        return;
    }

    if (v1->unk_08 == NULL) {
        ov5_021ECF04(mapObj, &v1->unk_08);
    }

    if (v1->unk_08 != NULL) {
        ov5_021ED03C(v1->unk_08, &v1->unk_0C);
        ov5_021EDEB4(mapObj, v1->unk_08);
        MapObject_SetStatusFlagOff(mapObj, MAP_OBJ_STATUS_21);
    }
}
