#include "overlay005/ov5_021F3284.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "billboard.h"
#include "map_object.h"
#include "overworld_anim_manager.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    FieldEffectManager *unk_00;
} UnkStruct_ov5_021F32B0;

typedef struct {
    FieldSystem *fieldSystem;
    FieldEffectManager *unk_04;
    UnkStruct_ov5_021F32B0 *unk_08;
    MapObject *unk_0C;
} UnkStruct_ov5_021F331C;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    UnkStruct_ov5_021F331C unk_14;
    Billboard *unk_24;
} UnkStruct_ov5_021F336C;

void ov5_021F32B0(UnkStruct_ov5_021F32B0 *param0);
void ov5_021F32F4(UnkStruct_ov5_021F32B0 *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_02200588;
extern const BillboardAnim Unk_ov5_0220059C[];

void *ov5_021F3284(FieldEffectManager *param0);

void ov5_021F32A0(void *param0);

void ov5_021F32B0(UnkStruct_ov5_021F32B0 *param0);

void ov5_021F32F4(UnkStruct_ov5_021F32B0 *param0);

void ov5_021F331C(MapObject *param0, int param1);

int ov5_021F336C(OverworldAnimManager *param0, void *param1)
{
    VecFx32 v0 = { 0, 0, 0 };
    UnkStruct_ov5_021F336C *v1;
    const UnkStruct_ov5_021F331C *v2;

    v1 = param1;
    v2 = OverworldAnimManager_GetUserData(param0);

    v1->unk_14 = *v2;
    v1->unk_04 = MapObject_GetEffectiveGraphicsID(v1->unk_14.unk_0C);
    v1->unk_08 = MapObject_GetLocalID(v1->unk_14.unk_0C);
    v1->unk_0C = MapObject_GetMapHeaderID(v1->unk_14.unk_0C);

    OverworldAnimManager_SetPosition(param0, &v0);
    v1->unk_24 = ov5_021DF84C(v1->unk_14.unk_04, 3, &v0);

    return 1;
}

void ov5_021F33C4(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F336C *v0 = param1;
    Billboard_Delete(v0->unk_24);
}

void ov5_021F33D0(OverworldAnimManager *param0, void *param1)
{
    int v0, v1;
    UnkStruct_ov5_021F336C *v2 = param1;
    MapObject *v3 = v2->unk_14.unk_0C;

    if (sub_020627B4(v3, v2->unk_04, v2->unk_08, v2->unk_0C) == 0) {
        FieldEffectManager_FinishAnimManager(param0);
        return;
    }

    v1 = OverworldAnimManager_GetUserInt(param0);

    if (v1 == 1) {
        if (sub_02062EC8(v3) == 0) {
            FieldEffectManager_FinishAnimManager(param0);
            return;
        }
    }

    switch (v2->unk_00) {
    case 0:
        Billboard_AdvanceAnim(v2->unk_24, FX32_ONE);
        v0 = Billboard_GetAnimFrameNum(v2->unk_24) / FX32_ONE;

        if (v0 >= 12) {
            if (v1 == 0) {
                FieldEffectManager_FinishAnimManager(param0);
                return;
            } else {
                Billboard_SetFrameNum(v2->unk_24, 0);
            }
        }
        break;
    }
}

void ov5_021F3448(OverworldAnimManager *param0, void *param1)
{
    VecFx32 v0;
    UnkStruct_ov5_021F336C *v1 = param1;
    MapObject *v2 = v1->unk_14.unk_0C;

    if (sub_020627B4(v2, v1->unk_04, v1->unk_08, v1->unk_0C) == 0) {
        FieldEffectManager_FinishAnimManager(param0);
        return;
    }

    MapObject_GetPosPtr(v2, &v0);

    v0.z += FX32_ONE * 8;
    Billboard_SetPos(v1->unk_24, &v0);
}

extern const OverworldAnimManagerFuncs Unk_ov5_02200588;

extern const BillboardAnim Unk_ov5_0220059C[2];
