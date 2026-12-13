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

OverworldAnimManager *ov5_DrawFloorTexture(FieldSystem *fieldSystem, int x, int z, int size, int textureIdx);

OverworldAnimManager *ov5_DrawGrowingFloorTexture(FieldSystem *fieldSystem, int x, int z, int finalSize, int textureIdx)
{
    OverworldAnimManager *v1 = ov5_DrawFloorTexture(fieldSystem, x, z, finalSize, textureIdx);

    if (v1) {
        UnkStruct_ov5_021F4F18 *v0 = OverworldAnimManager_GetFuncsContext(v1);
        v0->currentSize = 0;
        v0->finalSize = finalSize;
    }

    return v1;
}

int ov5_021F4F44(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F4F18 *v0;
    const UnkStruct_ov5_021F4EAC *v1;
    VecFx32 v2;

    v0 = param1;
    v1 = OverworldAnimManager_GetUserData(param0);

    v0->unk_6C = *v1;

    v2.x = (((v0->unk_6C.unk_00) << 4) * FX32_ONE) + (FX32_ONE * 9);
    v2.z = (((v0->unk_6C.unk_04) << 4) * FX32_ONE);
    v2.y = 0;

    OverworldAnimManager_SetPosition(param0, &v2);

    return 1;
}

void ov5_021F4F88(OverworldAnimManager *param0, void *param1)
{
    return;
}

void ov5_021F4F8C(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F4F18 *v0 = param1;

    if (v0->currentSize < v0->finalSize) {
        v0->currentSize += 0.2;
    }
}

void ov5_021F4FB8(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200A0C;
