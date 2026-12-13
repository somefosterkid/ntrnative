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

static void ov5_021F17E4(UnkStruct_ov5_021F17E4 *param0);
static void ov5_021F17F4(UnkStruct_ov5_021F17E4 *param0);
void ov5_021F1A24(UnkStruct_ov5_021F1A24 *param0, MapObject *param1, VecFx32 *param2);
void ov5_021F1A8C(OverworldAnimManager *param0, UnkStruct_ov5_021F1A24 *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200338;

void *ov5_021F17B8(FieldEffectManager *param0);

void ov5_021F17D4(void *param0);

void ov5_021F17E4(UnkStruct_ov5_021F17E4 *param0);

void ov5_021F17F4(UnkStruct_ov5_021F17E4 *param0);

void ov5_021F1800(MapObject *param0, int param1);

int ov5_021F184C(OverworldAnimManager *param0, void *param1)
{
    VecFx32 v0;
    UnkStruct_ov5_021F1A24 *v1;
    const UnkStruct_ov5_021F1800 *v2;

    v1 = param1;
    v2 = OverworldAnimManager_GetUserData(param0);

    v1->unk_14 = *v2;
    v1->unk_10 = OverworldAnimManager_GetUserInt(param0);
    v1->unk_00 = MapObject_GetLocalID(v1->unk_14.unk_0C);
    v1->unk_04 = MapObject_GetMapHeaderID(v1->unk_14.unk_0C);
    v1->unk_08 = MapObject_GetGraphicsID(v1->unk_14.unk_0C);

    if (BerryPatchGraphics_IsBerryPatch(v1->unk_08) == 1) {
        v1->unk_08 = BerryPatchGraphics_GetCurrentGraphicsResourceID(v1->unk_14.unk_0C);
    }

    v1->unk_28.x = FX32_ONE;
    v1->unk_28.y = FX32_ONE;
    v1->unk_28.z = FX32_ONE;
    v1->unk_34 = (FX32_ONE / 64);

    if (v1->unk_10 == 2) {
    }

    ov5_021F1A24(v1, v1->unk_14.unk_0C, &v0);
    OverworldAnimManager_SetPosition(param0, &v0);
    ov5_021F1A8C(param0, v1);

    return 1;
}

void ov5_021F18D0(OverworldAnimManager *param0, void *param1);

void ov5_021F18E0(OverworldAnimManager *param0, void *param1);

void ov5_021F1978(OverworldAnimManager *param0, void *param1);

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
