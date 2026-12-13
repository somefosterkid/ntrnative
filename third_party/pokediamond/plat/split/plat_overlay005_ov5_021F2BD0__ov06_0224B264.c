#include "overlay005/ov5_021F2BD0.h"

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
} UnkStruct_ov5_021F2BFC;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_ov5_021F2BFC *unk_04;
} UnkStruct_ov5_021F2C38;

typedef struct {
    Simple3DAnimation unk_00;
    Simple3DRenderObj unk_24;
    UnkStruct_ov5_021F2C38 unk_78;
} UnkStruct_ov5_021F2C98;

void ov5_021F2BFC(UnkStruct_ov5_021F2BFC *param0);
void ov5_021F2C24(UnkStruct_ov5_021F2BFC *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_022004D8;

void *ov5_021F2BD0(FieldEffectManager *param0);

void ov5_021F2BEC(void *param0)
{
    UnkStruct_ov5_021F2BFC *v0 = param0;

    ov5_021F2C24(v0);
    FieldEffectManager_HeapFree(v0);
}

void ov5_021F2BFC(UnkStruct_ov5_021F2BFC *param0);

void ov5_021F2C24(UnkStruct_ov5_021F2BFC *param0);

void ov5_021F2C38(MapObject *param0, int param1, int param2, int param3);

int ov5_021F2C98(OverworldAnimManager *param0, void *param1);

void ov5_021F2CD0(OverworldAnimManager *param0, void *param1);

void ov5_021F2CDC(OverworldAnimManager *param0, void *param1);

void ov5_021F2D04(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_022004D8;
