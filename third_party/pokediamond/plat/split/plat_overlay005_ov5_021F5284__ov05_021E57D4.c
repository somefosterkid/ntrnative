#include "overlay005/ov5_021F5284.h"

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
} UnkStruct_021F52B0;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_021F52B0 *unk_04;
    MapObject *unk_08;
} UnkStruct_021F52E4;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    VecFx32 unk_18;
    VecFx32 unk_24;
    UnkStruct_021F52E4 unk_30;
} UnkStruct_021F5320;

void ov5_021F52B0(UnkStruct_021F52B0 *param0);
void ov5_021F52D8(UnkStruct_021F52B0 *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_02200A94;

void *ov5_021F5284(FieldEffectManager *param0);

void ov5_021F52A0(void *param0);

void ov5_021F52B0(UnkStruct_021F52B0 *param0);

void ov5_021F52D8(UnkStruct_021F52B0 *param0);

OverworldAnimManager *ov5_021F52E4(MapObject *param0)
{
    int v0, v1;
    UnkStruct_021F52E4 v2;
    FieldEffectManager *v3;
    VecFx32 v4;
    OverworldAnimManager *v5;
    UnkStruct_021F5320 *v6;

    v3 = MapObject_GetFieldEffectManager(param0);

    v2.unk_00 = v3;
    v2.unk_04 = FieldEffectManager_GetRendererContext(v3, 6);
    v2.unk_08 = param0;

    MapObject_GetPosPtr(param0, &v4);

    v0 = 0;
    v5 = FieldEffectManager_InitAnimManager(v3, &Unk_ov5_02200A94, &v4, v0, &v2, 0xff);

    return v5;
}

int ov5_021F5320(OverworldAnimManager *param0, void *param1);

void ov5_021F5368(OverworldAnimManager *param0, void *param1);

void ov5_021F536C(OverworldAnimManager *param0, void *param1);

void ov5_021F53A8(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200A94;
