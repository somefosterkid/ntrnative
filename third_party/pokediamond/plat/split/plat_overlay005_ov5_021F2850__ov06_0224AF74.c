#include "overlay005/ov5_021F2850.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "fx_util.h"
#include "map_object.h"
#include "map_object_move.h"
#include "overworld_anim_manager.h"
#include "simple3d.h"
#include "sys_task_manager.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    SysTask *unk_0C;
    FieldEffectManager *unk_10;
    Simple3DModel unk_14;
    Simple3DRenderObj unk_28;
} UnkStruct_ov5_021F2874;

typedef struct {
    int unk_00;
    FieldEffectManager *unk_04;
    FieldSystem *fieldSystem;
    UnkStruct_ov5_021F2874 *unk_0C;
    MapObject *unk_10;
} UnkStruct_ov5_021F28F4;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    UnkStruct_ov5_021F28F4 unk_10;
} UnkStruct_ov5_021F2974;

void ov5_021F2874(UnkStruct_ov5_021F2874 *param0);
void ov5_021F287C(UnkStruct_ov5_021F2874 *param0);
static void ov5_021F288C(UnkStruct_ov5_021F2874 *param0);
static void ov5_021F28C0(UnkStruct_ov5_021F2874 *param0);
void ov5_021F28D4(UnkStruct_ov5_021F2874 *param0);
void ov5_021F28E4(UnkStruct_ov5_021F2874 *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_022004B0;

void *ov5_021F2850(FieldEffectManager *param0);

void ov5_021F2864(void *param0);

void ov5_021F2874(UnkStruct_ov5_021F2874 *param0);

void ov5_021F287C(UnkStruct_ov5_021F2874 *param0);

void ov5_021F288C(UnkStruct_ov5_021F2874 *param0);

void ov5_021F28C0(UnkStruct_ov5_021F2874 *param0);

void ov5_021F28D4(UnkStruct_ov5_021F2874 *param0);

void ov5_021F28E4(UnkStruct_ov5_021F2874 *param0);

OverworldAnimManager *ov5_021F28F4(MapObject *param0, int param1, int param2, int param3, int param4);

void ov5_021F2974(OverworldAnimManager *param0, int param1);

int ov5_021F2980(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F2974 *v0 = param1;
    const UnkStruct_ov5_021F28F4 *v1 = OverworldAnimManager_GetUserData(param0);

    v0->unk_10 = *v1;
    v0->unk_04 = v1->unk_00;
    v0->unk_0C = OverworldAnimManager_GetUserInt(param0);

    ov5_021F28D4(v0->unk_10.unk_0C);
    ov5_021F2874(v0->unk_10.unk_0C);

    return 1;
}

void ov5_021F29BC(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F2974 *v0 = param1;

    ov5_021F287C(v0->unk_10.unk_0C);
    ov5_021F28E4(v0->unk_10.unk_0C);
}

void ov5_021F29D0(OverworldAnimManager *param0, void *param1);

void ov5_021F2A04(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_022004B0;
