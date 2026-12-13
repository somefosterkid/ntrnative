#include "overlay005/ov5_021F2D20.h"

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

typedef struct UnkStruct_ov5_021F2D20_t {
    FieldEffectManager *unk_00;
} UnkStruct_ov5_021F2D20;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    FieldSystem *fieldSystem;
    FieldEffectManager *unk_10;
    UnkStruct_ov5_021F2D20 *unk_14;
    MapObject *unk_18;
} UnkStruct_021F2EA4;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    UnkStruct_021F2EA4 unk_18;
    Billboard *unk_34;
} UnkStruct_021F2FA0;

typedef struct {
    int unk_00;
    int unk_04;
    FieldSystem *fieldSystem;
    FieldEffectManager *unk_0C;
    UnkStruct_ov5_021F2D20 *unk_10;
} UnkStruct_021F30C4;

typedef struct {
    int unk_00;
    int unk_04;
    UnkStruct_021F30C4 unk_08;
    Billboard *unk_1C;
} UnkStruct_021F30FC;

typedef struct {
    int unk_00;
    int unk_04;
    FieldSystem *fieldSystem;
    FieldEffectManager *unk_0C;
    UnkStruct_ov5_021F2D20 *unk_10;
} UnkStruct_021F3154;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    UnkStruct_021F3154 unk_10;
    Billboard *unk_24;
} UnkStruct_021F31A8;

void include_unk_ov5_02200500(void);

static void ov5_021F2D4C(UnkStruct_ov5_021F2D20 *param0);
static void ov5_021F2E2C(UnkStruct_ov5_021F2D20 *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_022004EC;
extern const BillboardAnim Unk_ov5_02200540[];
extern const BillboardAnim Unk_ov5_02200558[];
extern const BillboardAnim Unk_ov5_02200528[];
extern const BillboardAnim Unk_ov5_02200570[];

void *ov5_021F2D20(FieldEffectManager *param0);

void ov5_021F2D3C(void *param0);

void ov5_021F2D4C(UnkStruct_ov5_021F2D20 *param0);

void ov5_021F2E2C(UnkStruct_ov5_021F2D20 *param0);

void ov5_021F2EA4(MapObject *param0, int param1);

int ov5_021F2F0C(OverworldAnimManager *param0, void *param1);

void ov5_021F2FA0(OverworldAnimManager *param0, void *param1);

void ov5_021F2FAC(OverworldAnimManager *param0, void *param1);

void ov5_021F308C(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_022004EC;

extern const BillboardAnim Unk_ov5_02200540[2];

extern const OverworldAnimManagerFuncs Unk_ov5_02200500;

void include_unk_ov5_02200500(void);

int ov5_021F30C4(OverworldAnimManager *param0, void *param1);

void ov5_021F30FC(OverworldAnimManager *param0, void *param1);

void ov5_021F3108(OverworldAnimManager *param0, void *param1);

void ov5_021F313C(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200500;

extern const OverworldAnimManagerFuncs Unk_ov5_02200514;

extern const BillboardAnim Unk_ov5_02200558[2];

extern const BillboardAnim Unk_ov5_02200528[2];

extern const BillboardAnim Unk_ov5_02200570[2];

OverworldAnimManager *ov5_021F3154(FieldSystem *fieldSystem, int param1, int param2, int param3)
{
    VecFx32 v0;
    UnkStruct_021F3154 v1;
    FieldEffectManager *v2;
    OverworldAnimManager *v3;

    v2 = fieldSystem->fieldEffMan;

    v1.unk_00 = param1;
    v1.unk_04 = param2;
    v1.unk_0C = v2;
    v1.fieldSystem = fieldSystem;
    v1.unk_10 = FieldEffectManager_GetRendererContext(v2, 21);

    v0.x = (((param1) << 4) * FX32_ONE) + ((16 * FX32_ONE) >> 1);
    v0.y = 0;
    v0.z = (((param2) << 4) * FX32_ONE) + ((((16 * FX32_ONE) >> 1) + (FX32_ONE * 6) + (FX32_ONE * 4)) / 2);

    v3 = FieldEffectManager_InitAnimManager(v2, &Unk_ov5_02200514, &v0, param3, &v1, 0xff);
    return v3;
}

int ov5_021F31A8(OverworldAnimManager *param0);

int ov5_021F31B4(OverworldAnimManager *param0, void *param1);

void ov5_021F3238(OverworldAnimManager *param0, void *param1);

void ov5_021F3244(OverworldAnimManager *param0, void *param1);

void ov5_021F326C(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200514;
