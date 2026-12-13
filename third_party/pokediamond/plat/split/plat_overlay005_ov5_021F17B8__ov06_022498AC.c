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

void ov5_021F18D0(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F1A24 *v0 = param1;

    if (v0->unk_0C == 1) {
        Billboard_Delete(v0->unk_24);
    }
}

void ov5_021F18E0(OverworldAnimManager *param0, void *param1)
{
    int v0;
    UnkStruct_ov5_021F1A24 *v1 = param1;
    MapObject *v2 = v1->unk_14.unk_0C;
    v0 = MapObject_GetGraphicsID(v2);

    if (BerryPatchGraphics_IsBerryPatch(v0) == 1) {
        v0 = BerryPatchGraphics_GetCurrentGraphicsResourceID(v1->unk_14.unk_0C);
    }

    if ((v1->unk_08 != v0) || (sub_02062764(v2, v1->unk_00, v1->unk_04) == 0) || (sub_02062F64(v2) == 0)) {
        FieldEffectManager_FinishAnimManager(param0);
        return;
    }

    v1->unk_28.x += v1->unk_34;

    if (v1->unk_28.x >= (FX32_ONE + (FX32_ONE / 8))) {
        v1->unk_28.x = (FX32_ONE + (FX32_ONE / 8));
        v1->unk_34 = -v1->unk_34;
    } else if (v1->unk_28.x <= (FX32_ONE - (FX32_ONE / 8))) {
        v1->unk_28.x = (FX32_ONE - (FX32_ONE / 8));
        v1->unk_34 = -v1->unk_34;
    }

    {
        VecFx32 v3;

        ov5_021F1A24(v1, v2, &v3);
        OverworldAnimManager_SetPosition(param0, &v3);
    }

    {
        if (v1->unk_0C == 0) {
            ov5_021F1A8C(param0, v1);
        }
    }
}

void ov5_021F1978(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F1A24 *v0 = param1;
    MapObject *v1 = v0->unk_14.unk_0C;

    {
        int v2 = MapObject_GetGraphicsID(v1);

        if (BerryPatchGraphics_IsBerryPatch(v2) == 1) {
            v2 = BerryPatchGraphics_GetCurrentGraphicsResourceID(v0->unk_14.unk_0C);
        }

        if ((v0->unk_08 != v2) || (sub_02062764(v1, v0->unk_00, v0->unk_04) == 0) || (sub_02062F64(v1) == 0)) {
            FieldEffectManager_FinishAnimManager(param0);
            return;
        }
    }

    if (v0->unk_0C == 0) {
        return;
    }

    if (MapObject_IsHidden(v1) == 1) {
        Billboard_SetDrawFlag(v0->unk_24, 0);
    } else {
        Billboard_SetDrawFlag(v0->unk_24, 1);
    }

    {
        VecFx32 v3;

        OverworldAnimManager_GetPosition(param0, &v3);
        Billboard_SetPos(v0->unk_24, &v3);
    }

    Billboard_SetScale(v0->unk_24, &v0->unk_28);

    {
        Billboard *v4 = ov5_021EB1A0(v0->unk_14.unk_0C);

        Billboard_SetAnimNum(v0->unk_24, Billboard_GetAnimNum(v4));
        Billboard_SetFrameNum(v0->unk_24, Billboard_GetFrameNum(v4));
    }
}

extern const OverworldAnimManagerFuncs Unk_ov5_02200338;

void ov5_021F1A24(UnkStruct_ov5_021F1A24 *param0, MapObject *param1, VecFx32 *param2);

void ov5_021F1A8C(OverworldAnimManager *param0, UnkStruct_ov5_021F1A24 *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_0220034C;

void ov5_021F1AD8(OverworldAnimManager *param0, UnkStruct_ov5_021F1AD8 *param1);

void ov5_021F1B4C(UnkStruct_ov5_021F1AD8 *param0, VecFx32 *param1);

OverworldAnimManager *ov5_021F1BA4(FieldEffectManager *param0, const BillboardResources *param1, const Billboard *param2, const VecFx32 *param3, int param4, int param5);

int ov5_021F1BEC(OverworldAnimManager *param0, void *param1);

void ov5_021F1C54(OverworldAnimManager *param0, void *param1);

void ov5_021F1C60(OverworldAnimManager *param0, void *param1);

void ov5_021F1CA4(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_0220034C;
