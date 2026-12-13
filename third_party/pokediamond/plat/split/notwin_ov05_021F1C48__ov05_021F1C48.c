#include <nitro.h>

#include "overlay005/ov5_021ECE40.h"

#include "billboard.h"
#include "map_object.h"

typedef struct UnkStruct_ov05_021F1C48 {
    Billboard *unk_00;
} UnkStruct_ov05_021F1C48;

void ov05_021F1C64(MapObject *param0, Billboard *param1);

void ov05_021F1C48(MapObject *param0)
{
    UnkStruct_ov05_021F1C48 *v0 = sub_02062AF0(param0);
    Billboard *v1 = v0->unk_00;

    ov5_021EDEB4(param0, v1);
    ov05_021F1C64(param0, v1);
}
