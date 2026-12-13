#include <nitro.h>

#include "map_object.h"
#include "overworld_anim_manager.h"

typedef struct UnkStruct_ov05_021E585C {
    u8 unk_00[0x8];
    int unk_08;
    int unk_0C;
    u8 unk_10[0x28];
    MapObject *unk_38;
} UnkStruct_ov05_021E585C;


void ov05_021E585C(OverworldAnimManager *animMan, UnkStruct_ov05_021E585C *param1)
{
    VecFx32 v0;
    MapObject *v1 = param1->unk_38;

    GF_ASSERT(sub_02062764(v1, param1->unk_08, param1->unk_0C));
    MapObject_GetPosPtr(v1, &v0);
    v0.z -= FX32_ONE * 10;
    OverworldAnimManager_SetPosition(animMan, &v0);
}
