#include "overlay005/ov5_021F3A50.h"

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
} UnkStruct_ov5_021F3A7C;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    FieldSystem *fieldSystem;
    FieldEffectManager *unk_10;
    UnkStruct_ov5_021F3A7C *unk_14;
    MapObject *unk_18;
} UnkStruct_ov5_021F3AEC;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    UnkStruct_ov5_021F3AEC unk_18;
    Billboard *unk_34;
} UnkStruct_ov5_021F3B54;

void ov5_021F3A7C(UnkStruct_ov5_021F3A7C *param0);
void ov5_021F3AC4(UnkStruct_ov5_021F3A7C *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_0220064C;
extern const BillboardAnim Unk_ov5_02200660[];

void *ov5_021F3A50(FieldEffectManager *param0)
{
    UnkStruct_ov5_021F3A7C *v0 = FieldEffectManager_HeapAllocInit(param0, (sizeof(UnkStruct_ov5_021F3A7C)), 0, 0);
    v0->unk_00 = param0;

    ov5_021F3A7C(v0);
    return v0;
}

void ov5_021F3A6C(void *param0)
{
    UnkStruct_ov5_021F3A7C *v0 = param0;

    ov5_021F3AC4(v0);
    FieldEffectManager_HeapFree(v0);
}

void ov5_021F3A7C(UnkStruct_ov5_021F3A7C *param0);

void ov5_021F3AC4(UnkStruct_ov5_021F3A7C *param0);

void ov5_021F3AEC(MapObject *param0, int param1);

int ov5_021F3B54(OverworldAnimManager *param0, void *param1);

void ov5_021F3BF4(OverworldAnimManager *param0, void *param1);

void ov5_021F3C00(OverworldAnimManager *param0, void *param1);

void ov5_021F3CCC(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_0220064C;

extern const BillboardAnim Unk_ov5_02200660[2];
