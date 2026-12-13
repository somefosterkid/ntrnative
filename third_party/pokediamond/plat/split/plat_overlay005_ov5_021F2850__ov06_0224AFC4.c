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
void ov5_021F288C(UnkStruct_ov5_021F2874 *param0);
void ov5_021F28C0(UnkStruct_ov5_021F2874 *param0);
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

int ov5_021F2980(OverworldAnimManager *param0, void *param1);

void ov5_021F29BC(OverworldAnimManager *param0, void *param1);

void ov5_021F29D0(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F2974 *v0 = param1;
    MapObject *v1 = v0->unk_10.unk_10;

    if (v0->unk_0C == 0) {
        return;
    }

    {
        VecFx32 v2 = { 0, 0, 0 };
        MapObject_SetSpritePosOffset(v1, &v2);
    }

    {
        VecFx32 v3;

        MapObject_GetPosPtr(v1, &v3);
        v3.y += 0;
        OverworldAnimManager_SetPosition(param0, &v3);
    }
}

void ov5_021F2A04(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_022004B0;
