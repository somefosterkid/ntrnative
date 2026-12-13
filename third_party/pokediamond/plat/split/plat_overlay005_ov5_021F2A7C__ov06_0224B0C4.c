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

void ov5_021F2A98(void *param0)
{
    UnkStruct_ov5_021F2AA8 *v0 = param0;

    ov5_021F2AD0(v0);
    FieldEffectManager_HeapFree(v0);
}

void ov5_021F2AA8(UnkStruct_ov5_021F2AA8 *param0);

void ov5_021F2AD0(UnkStruct_ov5_021F2AA8 *param0);

void ov5_021F2AE4(MapObject *param0, int param1, int param2, int param3);

int ov5_021F2B48(OverworldAnimManager *param0, void *param1);

void ov5_021F2B80(OverworldAnimManager *param0, void *param1);

void ov5_021F2B8C(OverworldAnimManager *param0, void *param1);

void ov5_021F2BB4(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_022004C4;
