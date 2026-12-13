#include "overlay005/ov5_021F5428.h"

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
} UnkStruct_ov5_021F5454;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_ov5_021F5454 *unk_04;
    MapObject *unk_08;
} UnkStruct_ov5_021F5488;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    VecFx32 unk_18;
    VecFx32 unk_24;
    int unk_30;
    UnkStruct_ov5_021F5488 unk_34;
} UnkStruct_ov5_021F54C4;

void ov5_021F5454(UnkStruct_ov5_021F5454 *param0);
void ov5_021F547C(UnkStruct_ov5_021F5454 *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_02200AD8;

void *ov5_021F5428(FieldEffectManager *param0);

void ov5_021F5444(void *param0);

void ov5_021F5454(UnkStruct_ov5_021F5454 *param0);

void ov5_021F547C(UnkStruct_ov5_021F5454 *param0);

OverworldAnimManager *ov5_021F5488(MapObject *param0)
{
    int v0, v1;
    UnkStruct_ov5_021F5488 v2;
    FieldEffectManager *v3;
    VecFx32 v4;
    OverworldAnimManager *v5;
    UnkStruct_ov5_021F54C4 *v6;

    v3 = MapObject_GetFieldEffectManager(param0);

    v2.unk_00 = v3;
    v2.unk_04 = FieldEffectManager_GetRendererContext(v3, 7);
    v2.unk_08 = param0;

    MapObject_GetPosPtr(param0, &v4);

    v0 = 0;
    v5 = FieldEffectManager_InitAnimManager(v3, &Unk_ov5_02200AD8, &v4, v0, &v2, 0xff);

    return v5;
}

int ov5_021F54C4(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F54C4 *v0;
    const UnkStruct_ov5_021F5488 *v1;
    VecFx32 v2;

    v0 = param1;
    v1 = OverworldAnimManager_GetUserData(param0);

    v0->unk_34 = *v1;
    v0->unk_08 = MapObject_GetLocalID(v0->unk_34.unk_08);
    v0->unk_0C = MapObject_GetMapHeaderID(v0->unk_34.unk_08);
    v0->unk_24.y = (FX32_ONE * 6);

    MapObject_GetPosPtr(v0->unk_34.unk_08, &v2);
    OverworldAnimManager_SetPosition(param0, &v2);

    v0->unk_30 = 60;

    return 1;
}

void ov5_021F5510(OverworldAnimManager *param0, void *param1)
{
    return;
}

void ov5_021F5514(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F54C4 *v0;
    MapObject *v1;
    VecFx32 v2;

    v0 = param1;

    if (v0->unk_30 != 0) {
        v0->unk_30--;
    } else {
        FieldEffectManager_FinishAnimManager(param0);
        return;
    }

    v1 = v0->unk_34.unk_08;
    MapObject_GetPosPtr(v1, &v2);

    v2.z += (FX32_ONE * -10);
    OverworldAnimManager_SetPosition(param0, &v2);
}

void ov5_021F554C(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200AD8;
