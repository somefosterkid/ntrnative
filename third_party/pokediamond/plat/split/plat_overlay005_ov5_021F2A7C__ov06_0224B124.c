#include "overlay005/ov5_021F2A7C.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"

#include "map_object.h"
#include "map_object_move.h"
#include "overworld_anim_manager.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    FieldEffectManager *unk_00;
    Simple3DModel unk_04;
    Simple3DAnimation unk_18;
} UnkStruct_ov5_021F2AA8;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_ov5_021F2AA8 *unk_04;
} UnkStruct_ov5_021F2AE4;

typedef struct {
    Simple3DAnimation unk_00;
    Simple3DRenderObj unk_24;
    UnkStruct_ov5_021F2AE4 unk_78;
} UnkStruct_ov5_021F2B48;

void ov5_021F2AA8(UnkStruct_ov5_021F2AA8 *param0);
void ov5_021F2AD0(UnkStruct_ov5_021F2AA8 *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_022004C4;

void *ov5_021F2A7C(FieldEffectManager *param0);

void ov5_021F2A98(void *param0);

void ov5_021F2AA8(UnkStruct_ov5_021F2AA8 *param0);

void ov5_021F2AD0(UnkStruct_ov5_021F2AA8 *param0);

void ov5_021F2AE4(MapObject *param0, int param1, int param2, int param3)
{
    int v0, v1;
    UnkStruct_ov5_021F2AE4 v2;
    VecFx32 v3;

    v2.unk_00 = MapObject_GetFieldEffectManager(param0);
    v2.unk_04 = FieldEffectManager_GetRendererContext(v2.unk_00, 19);

    VecFx32_SetPosFromMapCoords(param1, param3, &v3);

    v3.z += ((param2) << 3) + (FX32_ONE * 1);
    v3.y = (((MapObject_GetYPrev(param0)) << 3) * FX32_ONE) + (-FX32_ONE * 8);

    v1 = 0;
    v0 = MapObject_CalculateTaskPriority(param0, 2);

    FieldEffectManager_InitAnimManager(v2.unk_00, &Unk_ov5_022004C4, &v3, v1, &v2, v0);
}

int ov5_021F2B48(OverworldAnimManager *param0, void *param1);

void ov5_021F2B80(OverworldAnimManager *param0, void *param1);

void ov5_021F2B8C(OverworldAnimManager *param0, void *param1);

void ov5_021F2BB4(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_022004C4;
