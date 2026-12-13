#include "overlay005/ov5_021F17B8.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"
#include "overlay005/ov5_021EB1A0.h"
#include "overlay005/ov5_021ECE40.h"

#include "berry_patch_graphics.h"
#include "billboard.h"
#include "map_object.h"
#include "map_object_move.h"
#include "overworld_anim_manager.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    FieldEffectManager *unk_00;
} UnkStruct_ov5_021F17E4;

typedef struct {
    FieldSystem *fieldSystem;
    FieldEffectManager *unk_04;
    UnkStruct_ov5_021F17E4 *unk_08;
    MapObject *unk_0C;
} UnkStruct_ov5_021F1800;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    UnkStruct_ov5_021F1800 unk_14;
    Billboard *unk_24;
    VecFx32 unk_28;
    fx32 unk_34;
} UnkStruct_ov5_021F1A24;

typedef struct {
    FieldSystem *fieldSystem;
    FieldEffectManager *unk_04;
    UnkStruct_ov5_021F17E4 *unk_08;
    BillboardResources unk_0C;
    const Billboard *unk_34;
} UnkStruct_ov5_021F1BEC;

typedef struct {
    int unk_00;
    UnkStruct_ov5_021F1BEC unk_04;
    Billboard *unk_3C;
    VecFx32 unk_40;
    fx32 unk_4C;
    VecFx32 unk_50;
} UnkStruct_ov5_021F1AD8;

void ov5_021F17E4(UnkStruct_ov5_021F17E4 *param0);
void ov5_021F17F4(UnkStruct_ov5_021F17E4 *param0);
void ov5_021F1A24(UnkStruct_ov5_021F1A24 *param0, MapObject *param1, VecFx32 *param2);
void ov5_021F1A8C(OverworldAnimManager *param0, UnkStruct_ov5_021F1A24 *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200338;

void *ov5_021F17B8(FieldEffectManager *param0);

void ov5_021F17D4(void *param0);

void ov5_021F17E4(UnkStruct_ov5_021F17E4 *param0);

void ov5_021F17F4(UnkStruct_ov5_021F17E4 *param0);

void ov5_021F1800(MapObject *param0, int param1);

int ov5_021F184C(OverworldAnimManager *param0, void *param1);

void ov5_021F18D0(OverworldAnimManager *param0, void *param1);

void ov5_021F18E0(OverworldAnimManager *param0, void *param1);

void ov5_021F1978(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200338;

void ov5_021F1A24(UnkStruct_ov5_021F1A24 *param0, MapObject *param1, VecFx32 *param2);

void ov5_021F1A8C(OverworldAnimManager *param0, UnkStruct_ov5_021F1A24 *param1)
{
    int v0;
    void *v1;
    VecFx32 v2;
    BillboardResources v3;

    {
        const MapObjectManager *v4 = MapObject_MapObjectManager(param1->unk_14.unk_0C);

        if (ov5_021ED150(v4, param1->unk_08, &v3) == 0) {
            return;
        }

        if (ov5_021EDD94(param1->unk_14.unk_0C) == 1) {
            return;
        }
    }

    v1 = ov5_021DF9FC(param1->unk_14.unk_04, 2);
    v3.modelRes = v1;

    OverworldAnimManager_GetPosition(param0, &v2);

    param1->unk_24 = ov5_021DF7F8(param1->unk_14.unk_04, &v3, &v2);
    param1->unk_0C = 1;
}

extern const OverworldAnimManagerFuncs Unk_ov5_0220034C;

void ov5_021F1AD8(OverworldAnimManager *param0, UnkStruct_ov5_021F1AD8 *param1)
{
    int v0;
    void *v1;
    VecFx32 v2;
    BillboardResources v3 = param1->unk_04.unk_0C;

    v1 = ov5_021DF9FC(param1->unk_04.unk_04, 2);
    v3.modelRes = v1;

    OverworldAnimManager_GetPosition(param0, &v2);
    param1->unk_3C = ov5_021DF7F8(param1->unk_04.unk_04, &v3, &v2);

    {
        const Billboard *v4 = param1->unk_04.unk_34;

        Billboard_SetAnimNum(param1->unk_3C, Billboard_GetAnimNum(v4));
        Billboard_SetAnimFrameNum(param1->unk_3C, Billboard_GetAnimFrameNum(v4));
        Billboard_SetFrameNum(param1->unk_3C, Billboard_GetFrameNum(v4));
        Billboard_AdvanceAnim(param1->unk_3C, 0);
        Billboard_TryRequestVRAMTransfer(param1->unk_3C);
    }
}

void ov5_021F1B4C(UnkStruct_ov5_021F1AD8 *param0, VecFx32 *param1);

OverworldAnimManager *ov5_021F1BA4(FieldEffectManager *param0, const BillboardResources *param1, const Billboard *param2, const VecFx32 *param3, int param4, int param5);

int ov5_021F1BEC(OverworldAnimManager *param0, void *param1);

void ov5_021F1C54(OverworldAnimManager *param0, void *param1);

void ov5_021F1C60(OverworldAnimManager *param0, void *param1);

void ov5_021F1CA4(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_0220034C;
