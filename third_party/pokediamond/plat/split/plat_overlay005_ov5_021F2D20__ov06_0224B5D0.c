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

void ov5_021F2D4C(UnkStruct_ov5_021F2D20 *param0);
void ov5_021F2E2C(UnkStruct_ov5_021F2D20 *param0);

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

int ov5_021F2F0C(OverworldAnimManager *param0, void *param1)
{
    int v0, v1;
    VecFx32 v2;
    UnkStruct_021F2FA0 *v3;
    const UnkStruct_021F2EA4 *v4;

    v3 = param1;
    v4 = OverworldAnimManager_GetUserData(param0);

    v3->unk_18 = *v4;
    v3->unk_04 = MapObject_GetEffectiveGraphicsID(v3->unk_18.unk_18);
    v3->unk_08 = MapObject_GetLocalID(v3->unk_18.unk_18);
    v3->unk_0C = MapObject_GetMapHeaderID(v3->unk_18.unk_18);

    v2.x = (((v3->unk_18.unk_00) << 4) * FX32_ONE);
    v2.z = (((v3->unk_18.unk_08) << 4) * FX32_ONE);
    v2.y = MapObject_GetPosY(v3->unk_18.unk_18);
    v3->unk_14 = MapObject_RecalculatePositionHeight(v3->unk_18.fieldSystem, &v2);

    v2.x += ((16 * FX32_ONE) >> 1);
    v2.z += (((16 * FX32_ONE) >> 1) + (FX32_ONE * 6) + (FX32_ONE * 4));

    OverworldAnimManager_SetPosition(param0, &v2);

    v3->unk_34 = ov5_021DF84C(v3->unk_18.unk_10, 0, &v2);

    if (OverworldAnimManager_GetUserInt(param0) == 0) {
        v3->unk_00 = 1;
    }

    return 1;
}

void ov5_021F2FA0(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_021F2FA0 *v0 = param1;
    Billboard_Delete(v0->unk_34);
}

void ov5_021F2FAC(OverworldAnimManager *param0, void *param1)
{
    int v0;
    UnkStruct_021F2FA0 *v1 = param1;
    MapObject *v2 = v1->unk_18.unk_18;

    if (sub_020627B4(v2, v1->unk_04, v1->unk_08, v1->unk_0C) == 0) {
        FieldEffectManager_FinishAnimManager(param0);
        return;
    }

    if (v1->unk_14 == 0) {
        VecFx32 v3, v4;

        OverworldAnimManager_GetPosition(param0, &v3);

        v4.x = (((v1->unk_18.unk_00) << 4) * FX32_ONE);
        v4.z = (((v1->unk_18.unk_08) << 4) * FX32_ONE);
        v4.y = v3.y;

        v1->unk_14 = MapObject_RecalculatePositionHeight(v1->unk_18.fieldSystem, &v4);

        if (v1->unk_14 == 1) {
            v3.y = v4.y;
            OverworldAnimManager_SetPosition(param0, &v3);
        }
    }

    switch (v1->unk_00) {
    case 0:
        Billboard_AdvanceAnim(v1->unk_34, FX32_ONE);
        v0 = Billboard_GetAnimFrameNum(v1->unk_34) / FX32_ONE;

        if (v0 >= 12) {
            v1->unk_00 = 1;
        }
        break;
    case 1:
        Billboard_SetFrameNum(v1->unk_34, (12 * FX32_ONE));
        v1->unk_00 = 2;
    case 2:
        if (sub_020627B4(v2, v1->unk_04, v1->unk_08, v1->unk_0C) == 0) {
            FieldEffectManager_FinishAnimManager(param0);
            return;
        }

        {
            int v5, v6;

            v5 = MapObject_GetX(v2);
            v6 = MapObject_GetZ(v2);

            if ((v1->unk_18.unk_00 != v5) || (v1->unk_18.unk_08 != v6)) {
                FieldEffectManager_FinishAnimManager(param0);
                return;
            }
        }
        break;
    }
}

void ov5_021F308C(OverworldAnimManager *param0, void *param1)
{
    VecFx32 v0;
    UnkStruct_021F2FA0 *v1 = param1;
    MapObject *v2 = v1->unk_18.unk_18;

    if (sub_020627B4(v2, v1->unk_04, v1->unk_08, v1->unk_0C) == 0) {
        FieldEffectManager_FinishAnimManager(param0);
        return;
    }

    OverworldAnimManager_GetPosition(param0, &v0);
    Billboard_SetPos(v1->unk_34, &v0);
}

extern const OverworldAnimManagerFuncs Unk_ov5_022004EC;

extern const BillboardAnim Unk_ov5_02200540[2];

extern const OverworldAnimManagerFuncs Unk_ov5_02200500;

void include_unk_ov5_02200500(void);

int ov5_021F30C4(OverworldAnimManager *param0, void *param1)
{
    VecFx32 v0;
    UnkStruct_021F30FC *v1;
    const UnkStruct_021F30C4 *v2;

    v1 = param1;
    v2 = OverworldAnimManager_GetUserData(param0);
    v1->unk_08 = *v2;

    OverworldAnimManager_GetPosition(param0, &v0);
    v1->unk_1C = ov5_021DF84C(v1->unk_08.unk_0C, 0, &v0);

    return 1;
}

void ov5_021F30FC(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_021F30FC *v0 = param1;
    Billboard_Delete(v0->unk_1C);
}

void ov5_021F3108(OverworldAnimManager *param0, void *param1)
{
    int v0;
    UnkStruct_021F30FC *v1 = param1;

    switch (v1->unk_00) {
    case 0:
        Billboard_AdvanceAnim(v1->unk_1C, FX32_ONE);
        v0 = Billboard_GetAnimFrameNum(v1->unk_1C) / FX32_ONE;

        if (v0 >= 12) {
            v1->unk_04 = 1;
            v1->unk_00 = 1;
        }
        break;
    case 1:
        break;
    }
}

void ov5_021F313C(OverworldAnimManager *param0, void *param1)
{
    VecFx32 v0;
    UnkStruct_021F30FC *v1 = param1;
    OverworldAnimManager_GetPosition(param0, &v0);
    Billboard_SetPos(v1->unk_1C, &v0);
}

extern const OverworldAnimManagerFuncs Unk_ov5_02200500;

extern const OverworldAnimManagerFuncs Unk_ov5_02200514;

extern const BillboardAnim Unk_ov5_02200558[2];

extern const BillboardAnim Unk_ov5_02200528[2];

extern const BillboardAnim Unk_ov5_02200570[2];

OverworldAnimManager *ov5_021F3154(FieldSystem *fieldSystem, int param1, int param2, int param3);

int ov5_021F31A8(OverworldAnimManager *param0);

int ov5_021F31B4(OverworldAnimManager *param0, void *param1);

void ov5_021F3238(OverworldAnimManager *param0, void *param1);

void ov5_021F3244(OverworldAnimManager *param0, void *param1);

void ov5_021F326C(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200514;
