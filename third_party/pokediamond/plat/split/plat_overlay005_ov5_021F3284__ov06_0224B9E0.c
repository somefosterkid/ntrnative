#include "overlay005/ov5_021F3284.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "billboard.h"
#include "map_object.h"
#include "overworld_anim_manager.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    FieldEffectManager *unk_00;
} UnkStruct_ov5_021F32B0;

typedef struct {
    FieldSystem *fieldSystem;
    FieldEffectManager *unk_04;
    UnkStruct_ov5_021F32B0 *unk_08;
    MapObject *unk_0C;
} UnkStruct_ov5_021F331C;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    UnkStruct_ov5_021F331C unk_14;
    Billboard *unk_24;
} UnkStruct_ov5_021F336C;

static void ov5_021F32B0(UnkStruct_ov5_021F32B0 *param0);
static void ov5_021F32F4(UnkStruct_ov5_021F32B0 *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_02200588;
extern const BillboardAnim Unk_ov5_0220059C[];

void *ov5_021F3284(FieldEffectManager *param0);

void ov5_021F32A0(void *param0);

void ov5_021F32B0(UnkStruct_ov5_021F32B0 *param0);

void ov5_021F32F4(UnkStruct_ov5_021F32B0 *param0);

void ov5_021F331C(MapObject *param0, int param1)
{
    UnkStruct_ov5_021F331C v0;
    FieldEffectManager *v1;
    OverworldAnimManager *v2;

    v1 = MapObject_GetFieldEffectManager(param0);

    v0.fieldSystem = MapObject_FieldSystem(param0);
    v0.unk_04 = v1;
    v0.unk_08 = FieldEffectManager_GetRendererContext(v1, 23);
    v0.unk_0C = param0;

    {
        VecFx32 v3 = { 0, 0, 0 };
        int v4 = MapObject_CalculateTaskPriority(param0, 2);

        v2 = FieldEffectManager_InitAnimManager(v1, &Unk_ov5_02200588, &v3, param1, &v0, v4);
    }
}

int ov5_021F336C(OverworldAnimManager *param0, void *param1);

void ov5_021F33C4(OverworldAnimManager *param0, void *param1);

void ov5_021F33D0(OverworldAnimManager *param0, void *param1);

void ov5_021F3448(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200588;

extern const BillboardAnim Unk_ov5_0220059C[2];
