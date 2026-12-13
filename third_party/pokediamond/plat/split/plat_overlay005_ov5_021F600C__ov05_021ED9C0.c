#include "overlay005/ov5_021F600C.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "billboard.h"
#include "map_object.h"
#include "overworld_anim_manager.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct UnkStruct_ov5_021F600C_t {
    FieldEffectManager *unk_00;
} UnkStruct_ov5_021F600C;

typedef struct {
    FieldSystem *fieldSystem;
    FieldEffectManager *unk_04;
    UnkStruct_ov5_021F600C *unk_08;
    MapObject *unk_0C;
} UnkStruct_ov5_021F6094;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    UnkStruct_ov5_021F6094 unk_10;
    Billboard *unk_20;
} UnkStruct_ov5_021F6134;

void ov5_021F6038(UnkStruct_ov5_021F600C *param0);
void ov5_021F6074(UnkStruct_ov5_021F600C *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_02200BD8;
extern const BillboardAnim Unk_ov5_02200BEC[];

void *ov5_021F600C(FieldEffectManager *param0)
{
    UnkStruct_ov5_021F600C *v0 = FieldEffectManager_HeapAllocInit(param0, (sizeof(UnkStruct_ov5_021F600C)), 0, 0);
    v0->unk_00 = param0;

    ov5_021F6038(v0);
    return v0;
}

void ov5_021F6028(void *param0)
{
    UnkStruct_ov5_021F600C *v0 = param0;

    ov5_021F6074(v0);
    FieldEffectManager_HeapFree(v0);
}

void ov5_021F6038(UnkStruct_ov5_021F600C *param0)
{
    ov5_021DF9E0(param0->unk_00, 4, red_frame_nsbmd);
    ov5_021DFA3C(param0->unk_00, 3, red_frame_nsbtx, 1);
    ov5_021DF864(param0->unk_00, 4, 4, 0, 3, 0, Unk_ov5_02200BEC);
}

void ov5_021F6074(UnkStruct_ov5_021F600C *param0)
{
    ov5_021DFA08(param0->unk_00, 4);
    ov5_021DFA7C(param0->unk_00, 3);
    ov5_021DF9D4(param0->unk_00, 4);
}

OverworldAnimManager *ov5_021F6094(MapObject *param0);

int ov5_021F60E4(OverworldAnimManager *param0, void *param1);

void ov5_021F6134(OverworldAnimManager *param0, void *param1);

void ov5_021F6140(OverworldAnimManager *param0, void *param1);

void ov5_021F615C(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200BD8;

extern const BillboardAnim Unk_ov5_02200BEC[2];
