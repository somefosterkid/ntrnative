#include "overlay005/ov5_021F5894.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"

#include "map_object.h"
#include "overworld_anim_manager.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    FieldEffectManager *unk_00;
    Simple3DModel unk_04;
    Simple3DAnimation unk_18;
} UnkStruct_021F58C0;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_021F58C0 *unk_04;
} UnkStruct_021F58FC;

typedef struct {
    Simple3DAnimation unk_00;
    Simple3DRenderObj unk_24;
    UnkStruct_021F58FC unk_78;
} UnkStruct_021F5988;

void ov5_021F58C0(UnkStruct_021F58C0 *param0);
void ov5_021F58E8(UnkStruct_021F58C0 *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_02200B68;

void *ov5_021F5894(FieldEffectManager *param0);

void ov5_021F58B0(void *param0)
{
    UnkStruct_021F58C0 *v0 = param0;

    ov5_021F58E8(v0);
    FieldEffectManager_HeapFree(v0);
}

void ov5_021F58C0(UnkStruct_021F58C0 *param0);

void ov5_021F58E8(UnkStruct_021F58C0 *param0);

void ov5_021F58FC(MapObject *param0, int param1, int param2, int param3);

int ov5_021F5988(OverworldAnimManager *param0, void *param1);

void ov5_021F59C0(OverworldAnimManager *param0, void *param1);

void ov5_021F59CC(OverworldAnimManager *param0, void *param1);

void ov5_021F59F4(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200B68;
