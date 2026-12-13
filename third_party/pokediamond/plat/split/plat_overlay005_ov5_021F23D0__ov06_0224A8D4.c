#include "overlay005/ov5_021F23D0.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"

#include "map_object.h"
#include "overworld_anim_manager.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    FieldEffectManager *unk_00;
    Simple3DModel unk_04;
    Simple3DAnimation unk_18;
} UnkStruct_ov5_021F23FC;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_ov5_021F23FC *unk_04;
    MapObject *unk_08;
} UnkStruct_ov5_021F2438;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    UnkStruct_ov5_021F2438 unk_10;
    Simple3DAnimation unk_1C;
    Simple3DRenderObj unk_40;
} UnkStruct_ov5_021F247C;

void ov5_021F23FC(UnkStruct_ov5_021F23FC *param0);
void ov5_021F2424(UnkStruct_ov5_021F23FC *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_02200464;

void *ov5_021F23D0(FieldEffectManager *param0);

void ov5_021F23EC(void *param0);

void ov5_021F23FC(UnkStruct_ov5_021F23FC *param0);

void ov5_021F2424(UnkStruct_ov5_021F23FC *param0);

OverworldAnimManager *ov5_021F2438(MapObject *param0)
{
    OverworldAnimManager *v0;
    FieldEffectManager *v1;
    UnkStruct_ov5_021F23FC *v2;
    UnkStruct_ov5_021F2438 v3;

    v1 = MapObject_GetFieldEffectManager(param0);
    v2 = FieldEffectManager_GetRendererContext(v1, 15);

    v3.unk_00 = v1;
    v3.unk_04 = v2;
    v3.unk_08 = param0;

    {
        VecFx32 v4 = { 0, 0, 0 };
        int v5 = MapObject_CalculateTaskPriority(param0, 2);

        v0 = FieldEffectManager_InitAnimManager(v1, &Unk_ov5_02200464, &v4, 0, &v3, v5);
    }

    return v0;
}

void ov5_021F247C(OverworldAnimManager *param0);

int ov5_021F2488(OverworldAnimManager *param0, void *param1);

void ov5_021F2510(OverworldAnimManager *param0, void *param1);

void ov5_021F251C(OverworldAnimManager *param0, void *param1);

void ov5_021F25A4(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200464;
