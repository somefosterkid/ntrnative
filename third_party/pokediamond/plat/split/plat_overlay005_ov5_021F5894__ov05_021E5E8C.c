#include "overlay005/ov5_021F5894.h"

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
} UnkStruct_021F58C0;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_021F58C0 *unk_04;
} UnkStruct_021F58FC;

typedef struct {
    Simple3DAnimation unk_00;
    Simple3DRenderObj unk_24;
    UnkStruct_021F58FC unk_78;
} UnkStruct_021F5988;

void ov5_021F58C0(UnkStruct_021F58C0 *param0);
void ov5_021F58E8(UnkStruct_021F58C0 *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_02200B68;

void *ov5_021F5894(FieldEffectManager *param0);

void ov5_021F58B0(void *param0);

void ov5_021F58C0(UnkStruct_021F58C0 *param0);

void ov5_021F58E8(UnkStruct_021F58C0 *param0);

void ov5_021F58FC(MapObject *param0, int param1, int param2, int param3)
{
    int v0, v1, v2;
    UnkStruct_021F58FC v3;
    VecFx32 v4;

    v3.unk_00 = MapObject_GetFieldEffectManager(param0);
    v3.unk_04 = FieldEffectManager_GetRendererContext(v3.unk_00, 10);

    MapObject_GetPosPtr(param0, &v4);

    v2 = MapObject_GetFacingDir(param0);

    switch (v2) {
    case 0:
        v4.z -= (16 * FX32_ONE);
        break;
    case 1:
        v4.z += (16 * FX32_ONE);
        break;
    case 3:
        v4.x += (16 * FX32_ONE);
        break;
    case 2:
        v4.x -= (16 * FX32_ONE);
        break;
    }

    v1 = 0;
    v0 = MapObject_CalculateTaskPriority(param0, 2);

    FieldEffectManager_InitAnimManager(v3.unk_00, &Unk_ov5_02200B68, &v4, v1, &v3, v0);
}

int ov5_021F5988(OverworldAnimManager *param0, void *param1);

void ov5_021F59C0(OverworldAnimManager *param0, void *param1);

void ov5_021F59CC(OverworldAnimManager *param0, void *param1);

void ov5_021F59F4(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200B68;
