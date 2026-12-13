#include "overlay005/ov5_021F4E08.h"

#include <nitro.h>
#include <string.h>

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "overworld_anim_manager.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    FieldEffectManager *unk_00;
    Simple3DModel unk_04[33];
    Simple3DRenderObj unk_298[33];
} UnkStruct_ov5_021F4E38;

typedef struct {
    int unk_00;
    int unk_04;
    FieldSystem *fieldSystem;
    FieldEffectManager *unk_0C;
    UnkStruct_ov5_021F4E38 *unk_10;
} UnkStruct_ov5_021F4EAC;

typedef struct {
    NNSG3dRenderObj unk_00;
    int unk_54;
    float currentSize;
    float finalSize;
    int unk_60;
    int unk_64;
    int unk_68;
    UnkStruct_ov5_021F4EAC unk_6C;
} UnkStruct_ov5_021F4F18;

void ov5_LoadFloorTextures(UnkStruct_ov5_021F4E38 *param0);
void ov5_021F4E94(UnkStruct_ov5_021F4E38 *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_02200A0C;

void *ov5_021F4E08(FieldEffectManager *param0);

void ov5_021F4E28(void *param0);

void ov5_LoadFloorTextures(UnkStruct_ov5_021F4E38 *param0);

void ov5_021F4E94(UnkStruct_ov5_021F4E38 *param0);

OverworldAnimManager *ov5_DrawFloorTexture(FieldSystem *fieldSystem, int x, int z, int size, int textureIdx)
{
    FieldEffectManager *v3 = fieldSystem->fieldEffMan;

    UnkStruct_ov5_021F4EAC v2;
    v2.unk_0C = v3;
    v2.unk_10 = FieldEffectManager_GetRendererContext(v3, 3);
    v2.unk_00 = x;
    v2.unk_04 = z;
    v2.fieldSystem = fieldSystem;

    VecFx32 v4;
    v4.x = (x << 4) * FX32_ONE + FX32_ONE * 9;
    v4.y = 0;
    v4.z = (z << 4) * FX32_ONE;

    OverworldAnimManager *v5 = FieldEffectManager_InitAnimManager(v3, &Unk_ov5_02200A0C, &v4, 0, &v2, 0xff);

    if (v5) {
        UnkStruct_ov5_021F4F18 *v6 = OverworldAnimManager_GetFuncsContext(v5);
        v6->unk_54 = textureIdx;
        v6->currentSize = size;
        v6->finalSize = size;
    }

    return v5;
}

OverworldAnimManager *ov5_DrawGrowingFloorTexture(FieldSystem *fieldSystem, int x, int z, int finalSize, int textureIdx);

int ov5_021F4F44(OverworldAnimManager *param0, void *param1);

void ov5_021F4F88(OverworldAnimManager *param0, void *param1);

void ov5_021F4F8C(OverworldAnimManager *param0, void *param1);

void ov5_021F4FB8(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200A0C;
