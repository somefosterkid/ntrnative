#include "overlay005/ov5_021F50BC.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"

#include "fx_util.h"
#include "map_object.h"
#include "overworld_anim_manager.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    int unk_00;
    int unk_04;
    FieldEffectManager *unk_08;
    Simple3DModel unk_0C;
    Simple3DRenderObj unk_20;
    MapObject *unk_74;
} UnkStruct_021F50E8;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_021F50E8 *unk_04;
    MapObject *unk_08;
} UnkStruct_ov5_021F511C;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    enum MapHeaderID unk_0C;
    int unk_10;
    int unk_14;
    VecFx32 unk_18;
    VecFx32 unk_24;
    UnkStruct_ov5_021F511C unk_30;
} UnkStruct_ov5_021F5158;

void ov5_021F50E8(UnkStruct_021F50E8 *param0);
void ov5_021F5110(UnkStruct_021F50E8 *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_02200A50;

void *ov5_021F50BC(FieldEffectManager *param0);

void ov5_021F50D8(void *param0);

void ov5_021F50E8(UnkStruct_021F50E8 *param0);

void ov5_021F5110(UnkStruct_021F50E8 *param0);

OverworldAnimManager *ov5_021F511C(MapObject *param0)
{
    int v0, v1;
    UnkStruct_ov5_021F511C v2;
    FieldEffectManager *v3;
    VecFx32 v4;
    OverworldAnimManager *v5;

    v3 = MapObject_GetFieldEffectManager(param0);

    v2.unk_00 = v3;
    v2.unk_04 = FieldEffectManager_GetRendererContext(v3, 5);
    v2.unk_08 = param0;

    MapObject_GetPosPtr(param0, &v4);

    v0 = 0;
    v5 = FieldEffectManager_InitAnimManager(v3, &Unk_ov5_02200A50, &v4, v0, &v2, 0xff);

    return v5;
}

int ov5_021F5158(OverworldAnimManager *param0, void *param1)
{
    VecFx32 v2;

    UnkStruct_ov5_021F5158 *v0 = param1;
    const UnkStruct_ov5_021F511C *v1 = OverworldAnimManager_GetUserData(param0);

    v0->unk_30 = *v1;
    v0->unk_08 = MapObject_GetLocalID(v0->unk_30.unk_08);
    v0->unk_0C = MapObject_GetMapHeaderID(v0->unk_30.unk_08);
    v0->unk_24.y = (FX32_ONE * 6);

    MapObject_GetPosPtr(v0->unk_30.unk_08, &v2);
    OverworldAnimManager_SetPosition(param0, &v2);

    return 1;
}

void ov5_021F51A0(OverworldAnimManager *param0, void *param1)
{
    return;
}

void ov5_021F51A4(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F5158 *v0;
    MapObject *v1;
    VecFx32 v2;

    v0 = param1;
    v1 = v0->unk_30.unk_08;

    GF_ASSERT(sub_02062764(v1, v0->unk_08, v0->unk_0C) != 0);

    switch (v0->unk_00) {
    case 0:
        MapObject_GetPosPtr(v1, &v2);
        v2.z += (FX32_ONE * -10);
        OverworldAnimManager_SetPosition(param0, &v2);
        break;
    case 1:
        v0->unk_04++;

        if (v0->unk_04 >= 30) {
            v0->unk_00++;
        }
        break;
    case 2:
        break;
    }
}

void ov5_021F5204(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200A50;
