#include "overlay005/ov5_021F3E74.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "billboard.h"
#include "map_object.h"
#include "map_object_move.h"
#include "overworld_anim_manager.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    FieldEffectManager *unk_00;
} UnkStruct_ov5_021F3EA0;

typedef struct {
    FieldSystem *fieldSystem;
    FieldEffectManager *unk_04;
    UnkStruct_ov5_021F3EA0 *unk_08;
    MapObject *unk_0C;
} UnkStruct_ov5_021F3F10;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    UnkStruct_ov5_021F3F10 unk_10;
    Billboard *unk_20;
} UnkStruct_ov5_021F3FB8;

static void ov5_021F3EA0(UnkStruct_ov5_021F3EA0 *param0);
static void ov5_021F3EE8(UnkStruct_ov5_021F3EA0 *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_0220069C;
extern const BillboardAnim Unk_ov5_022006B0[];

void *ov5_021F3E74(FieldEffectManager *param0);

void ov5_021F3E90(void *param0);

void ov5_021F3EA0(UnkStruct_ov5_021F3EA0 *param0);

void ov5_021F3EE8(UnkStruct_ov5_021F3EA0 *param0);

void ov5_021F3F10(MapObject *param0)
{
    UnkStruct_ov5_021F3F10 v0;
    FieldEffectManager *v1;
    OverworldAnimManager *v2;
    VecFx32 v3;
    int v4;

    v1 = MapObject_GetFieldEffectManager(param0);

    v0.fieldSystem = MapObject_FieldSystem(param0);
    v0.unk_04 = v1;
    v0.unk_08 = FieldEffectManager_GetRendererContext(v1, 29);
    v0.unk_0C = param0;

    MapObject_GetPosPtr(param0, &v3);
    VecFx32_SetPosFromMapCoords(MapObject_GetX(param0), MapObject_GetZ(param0), &v3);

    v4 = MapObject_CalculateTaskPriority(param0, 2);
    v2 = FieldEffectManager_InitAnimManager(v1, &Unk_ov5_0220069C, &v3, 0, &v0, v4);
}

int ov5_021F3F74(OverworldAnimManager *param0, void *param1);

void ov5_021F3FB8(OverworldAnimManager *param0, void *param1);

void ov5_021F3FC4(OverworldAnimManager *param0, void *param1);

void ov5_021F3FF4(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_0220069C;

extern const BillboardAnim Unk_ov5_022006B0[2];
