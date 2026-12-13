#include <nitro.h>
#include <string.h>

#include "generated/object_events_gfx.h"

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"
#include "overlay005/object_event_gfx_data.h"
#include "overlay005/ov5_021ECA70.h"
#include "overlay005/ov5_021ECC20.h"
#include "overlay005/ov5_021ECE40.h"
#include "overlay005/ov5_021F10E8.h"
#include "overlay005/ov5_021F23D0.h"
#include "overlay005/struct_ov5_021ED01C.h"

#include "billboard.h"
#include "map_object.h"
#include "math_util.h"
#include "overworld_anim_manager.h"


typedef struct UnkStruct_ov05_021F0880 {
    s16 unk_00;
    s16 unk_02;
    int unk_04;
    Billboard *unk_08;
} UnkStruct_ov05_021F0880;

extern void (*const ov05_021FC528[])(MapObject *, Billboard *, UnkStruct_ov05_021F0880 *, int);

void ov05_021F0A04(MapObject *mapObj)
{
    int v0, v1;
    UnkStruct_ov05_021F0880 *v2 = sub_02062AF0(mapObj);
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

    GF_ASSERT(v1 < 10);
    ov05_021FC528[v1](mapObj, v3, v2, v0);

    v2->unk_00 = v0;
    v2->unk_04 = sub_02062A14(mapObj);

    ov5_021EDEB4(mapObj, v3);
    ov5_021EC6C0(mapObj, v3);
}
