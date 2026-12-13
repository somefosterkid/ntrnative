#include "overlay005/ov5_021F575C.h"

#include <nitro.h>
#include <string.h>

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "overworld_anim_manager.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    int unk_00;
    FieldEffectManager *unk_04;
    Simple3DModel unk_08;
    Simple3DAnimation unk_1C;
} UnkStruct_021F5788;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_021F5788 *unk_04;
} UnkStruct_ov5_021F57C8;

typedef struct {
    Simple3DAnimation unk_00;
    Simple3DRenderObj unk_24;
    UnkStruct_ov5_021F57C8 unk_78;
} UnkStruct_ov5_021F580C;

void ov5_021F5788(UnkStruct_021F5788 *param0);
void ov5_021F57B4(UnkStruct_021F5788 *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_02200B54;

void *ov5_021F575C(FieldEffectManager *param0);

void ov5_021F5778(void *param0)
{
    UnkStruct_021F5788 *v0 = param0;

    ov5_021F57B4(v0);
    FieldEffectManager_HeapFree(v0);
}

void ov5_021F5788(UnkStruct_021F5788 *param0);

void ov5_021F57B4(UnkStruct_021F5788 *param0);

void ov5_DisplayBuriedSphereSparkle(FieldSystem *fieldSystem, int x, int z);

int ov5_021F580C(OverworldAnimManager *param0, void *param1);

void ov5_021F5844(OverworldAnimManager *param0, void *param1);

void ov5_021F5850(OverworldAnimManager *param0, void *param1);

void ov5_021F5878(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200B54;
