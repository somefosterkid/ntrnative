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

OverworldAnimManager *ov5_021F5488(MapObject *param0);

int ov5_021F54C4(OverworldAnimManager *param0, void *param1);

void ov5_021F5510(OverworldAnimManager *param0, void *param1);

void ov5_021F5514(OverworldAnimManager *param0, void *param1);

void ov5_021F554C(OverworldAnimManager *param0, void *param1);

const OverworldAnimManagerFuncs Unk_ov5_02200AD8 = {
    (sizeof(UnkStruct_ov5_021F54C4)),
    ov5_021F54C4,
    ov5_021F5510,
    ov5_021F5514,
    ov5_021F554C
};
