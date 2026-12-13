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

OverworldAnimManager *ov5_021F511C(MapObject *param0);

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

void ov5_021F51A4(OverworldAnimManager *param0, void *param1);

void ov5_021F5204(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200A50;
