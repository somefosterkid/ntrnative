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

void ov5_021F3D1C(void *param0)
{
    UnkStruct_ov5_021F3D2C *v0 = param0;

    ov5_021F3D6C(v0);
    FieldEffectManager_HeapFree(v0);
}

void ov5_021F3D2C(UnkStruct_ov5_021F3D2C *param0);

void ov5_021F3D6C(UnkStruct_ov5_021F3D2C *param0);

Simple3DRenderObj *ov5_021F3D84(UnkStruct_ov5_021F3D2C *param0, int param1);

OverworldAnimManager *ov5_021F3D90(MapObject *param0, int param1);

int ov5_021F3E00(OverworldAnimManager *param0, void *param1);

void ov5_021F3E30(OverworldAnimManager *param0, void *param1);

void ov5_021F3E50(OverworldAnimManager *param0, void *param1);

void ov5_021F3E54(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200688;

extern const u32 Unk_ov5_02200678[4];
