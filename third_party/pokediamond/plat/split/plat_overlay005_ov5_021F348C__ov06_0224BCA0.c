#include "overlay005/ov5_021F348C.h"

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
    u32 unk_00;
    FieldEffectManager *unk_04;
} UnkStruct_ov5_021F34D0;

typedef struct {
    FieldSystem *fieldSystem;
    FieldEffectManager *unk_04;
    UnkStruct_ov5_021F34D0 *unk_08;
    MapObject *unk_0C;
} UnkStruct_ov5_021F35E8;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    UnkStruct_ov5_021F35E8 unk_10;
    Billboard *unk_20;
} UnkStruct_ov5_021F36F4;

static void ov5_021F34D0(UnkStruct_ov5_021F34D0 *param0);
static void ov5_021F3518(UnkStruct_ov5_021F34D0 *param0);
static void ov5_021F358C(UnkStruct_ov5_021F34D0 *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_022005C4;
extern const BillboardAnim Unk_ov5_022005D8[];

void *ov5_021F348C(FieldEffectManager *param0);

void ov5_021F34A8(void *param0);

void ov5_021F34B8(FieldEffectManager *param0);

void ov5_021F34D0(UnkStruct_ov5_021F34D0 *param0);

void ov5_021F3518(UnkStruct_ov5_021F34D0 *param0);

void ov5_021F358C(UnkStruct_ov5_021F34D0 *param0);

void ov5_021F35E8(FieldEffectManager *param0, MapObject *param1, UnkStruct_ov5_021F35E8 *param2, VecFx32 *param3, int *param4);

void ov5_021F3638(MapObject *param0);

void ov5_021F3678(MapObject *param0, int param1);

int ov5_021F36F4(OverworldAnimManager *param0, void *param1);

void ov5_021F3754(OverworldAnimManager *param0, void *param1);

void ov5_021F3760(OverworldAnimManager *param0, void *param1)
{
    int v0;
    UnkStruct_ov5_021F36F4 *v1 = param1;
    MapObject *v2 = v1->unk_10.unk_0C;

    switch (v1->unk_00) {
    case 0:
        Billboard_AdvanceAnim(v1->unk_20, FX32_ONE);
        v0 = Billboard_GetAnimFrameNum(v1->unk_20) / FX32_ONE;

        if (v0 >= 9) {
            FieldEffectManager_FinishAnimManager(param0);
            return;
        }
        break;
    }
}

void ov5_021F3790(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_022005C4;

extern const BillboardAnim Unk_ov5_022005D8[2];
