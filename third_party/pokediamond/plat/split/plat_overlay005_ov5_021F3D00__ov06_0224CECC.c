#include "overlay005/ov5_021F3D00.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "map_object.h"
#include "map_object_move.h"
#include "overworld_anim_manager.h"
#include "simple3d.h"
#include "unk_02069BE0.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    FieldEffectManager *unk_00;
    Simple3DModel unk_04[4];
    Simple3DRenderObj unk_54[4];
} UnkStruct_ov5_021F3D2C;

typedef struct {
    int unk_00;
    FieldEffectManager *unk_04;
    UnkStruct_ov5_021F3D2C *unk_08;
    MapObject *unk_0C;
    Simple3DRenderObj *unk_10;
} UnkStruct_ov5_021F3D90;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    UnkStruct_ov5_021F3D90 unk_10;
} UnkStruct_ov5_021F3E00;

void ov5_021F3D2C(UnkStruct_ov5_021F3D2C *param0);
void ov5_021F3D6C(UnkStruct_ov5_021F3D2C *param0);
Simple3DRenderObj *ov5_021F3D84(UnkStruct_ov5_021F3D2C *param0, int param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200688;
extern const u32 Unk_ov5_02200678[4];

void *ov5_021F3D00(FieldEffectManager *param0);

void ov5_021F3D1C(void *param0);

void ov5_021F3D2C(UnkStruct_ov5_021F3D2C *param0);

void ov5_021F3D6C(UnkStruct_ov5_021F3D2C *param0);

Simple3DRenderObj *ov5_021F3D84(UnkStruct_ov5_021F3D2C *param0, int param1);

OverworldAnimManager *ov5_021F3D90(MapObject *param0, int param1)
{
    VecFx32 v0;
    OverworldAnimManager *v1;
    UnkStruct_ov5_021F3D90 v2;
    FieldEffectManager *v3 = MapObject_GetFieldEffectManager(param0);

    {
        FieldSystem *fieldSystem = FieldEffectManager_GetFieldSystem(v3);
        int v5 = MapObject_GetX(param0);
        int v6 = MapObject_GetZ(param0);

        VecFx32_SetPosFromMapCoords(v5, v6, &v0);
        MapObject_RecalculatePositionHeight(fieldSystem, &v0);
    }

    {
        v2.unk_00 = param1;
        v2.unk_04 = v3;
        v2.unk_08 = FieldEffectManager_GetRendererContext(v3, 28);
        v2.unk_0C = param0;
        v2.unk_10 = ov5_021F3D84(v2.unk_08, param1);
    }

    {
        int v7 = MapObject_CalculateTaskPriority(param0, 2);
        v1 = FieldEffectManager_InitAnimManager(v3, &Unk_ov5_02200688, &v0, 0, &v2, v7);
    }

    return v1;
}

int ov5_021F3E00(OverworldAnimManager *param0, void *param1);

void ov5_021F3E30(OverworldAnimManager *param0, void *param1);

void ov5_021F3E50(OverworldAnimManager *param0, void *param1);

void ov5_021F3E54(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200688;

extern const u32 Unk_ov5_02200678[4];
