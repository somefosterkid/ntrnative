#include "overlay005/ov5_021F134C.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "map_object.h"
#include "overworld_anim_manager.h"
#include "rtc.h"
#include "simple3d.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    fx32 unk_10;
    VecFx32 unk_14;
    FieldEffectManager *unk_20;
    SysTask *unk_24;
    Simple3DModel unk_28[3];
    Simple3DRenderObj unk_64[3];
} UnkStruct_ov5_021F1388;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_ov5_021F1388 *unk_04;
    MapObject *unk_08;
} UnkStruct_ov5_021F1570;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    UnkStruct_ov5_021F1570 unk_14;
} UnkStruct_ov5_021F15B4;

void ov5_021F1388(UnkStruct_ov5_021F1388 *param0);
void ov5_021F13AC(UnkStruct_ov5_021F1388 *param0);
void ov5_021F13B8(UnkStruct_ov5_021F1388 *param0, VecFx32 *param1);
int ov5_021F13C8(int param0);
void ov5_021F13D4(UnkStruct_ov5_021F1388 *param0, int param1);
void ov5_021F1400(fx32 *param0, fx32 param1, fx32 param2);
void ov5_021F1424(SysTask *param0, void *param1);
void ov5_021F14FC(UnkStruct_ov5_021F1388 *param0);
void ov5_021F153C(UnkStruct_ov5_021F1388 *param0);
void ov5_021F1554(UnkStruct_ov5_021F1388 *param0, int param1);

extern const OverworldAnimManagerFuncs Unk_ov5_022002AC;
extern const OverworldAnimManagerFuncs Unk_ov5_02200298;
extern const VecFx32 Unk_ov5_022002E4[];
extern const fx32 Unk_ov5_02200284[];
extern const int Unk_ov5_02200278[3];

void *ov5_021F134C(FieldEffectManager *param0);

void ov5_021F1370(void *param0);

void ov5_021F1388(UnkStruct_ov5_021F1388 *param0);

void ov5_021F13AC(UnkStruct_ov5_021F1388 *param0);

void ov5_021F13B8(UnkStruct_ov5_021F1388 *param0, VecFx32 *param1);

int ov5_021F13C8(int param0);

void ov5_021F13D4(UnkStruct_ov5_021F1388 *param0, int param1);

void ov5_021F1400(fx32 *param0, fx32 param1, fx32 param2);

void ov5_021F1424(SysTask *param0, void *param1);

void ov5_021F14FC(UnkStruct_ov5_021F1388 *param0);

void ov5_021F153C(UnkStruct_ov5_021F1388 *param0);

void ov5_021F1554(UnkStruct_ov5_021F1388 *param0, int param1);

void ov5_021F1570(MapObject *param0)
{
    int v0, v1;
    UnkStruct_ov5_021F1570 v2;
    FieldEffectManager *v3;
    VecFx32 v4;

    v3 = MapObject_GetFieldEffectManager(param0);

    v2.unk_00 = v3;
    v2.unk_04 = FieldEffectManager_GetRendererContext(v3, 0);
    v2.unk_08 = param0;

    MapObject_GetPosPtr(param0, &v4);

    v0 = 0;
    v1 = MapObject_CalculateTaskPriority(param0, 2);

    FieldEffectManager_InitAnimManager(v3, &Unk_ov5_022002AC, &v4, v0, &v2, v1);
}

int ov5_021F15B4(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F15B4 *v0;
    const UnkStruct_ov5_021F1570 *v1;

    v0 = param1;
    v1 = OverworldAnimManager_GetUserData(param0);

    v0->unk_14 = *v1;
    v0->unk_10 = OverworldAnimManager_GetUserInt(param0);
    v0->unk_00 = MapObject_GetGraphicsID(v0->unk_14.unk_08);
    v0->unk_04 = MapObject_GetLocalID(v0->unk_14.unk_08);

    if (sub_02062E94(v0->unk_14.unk_08) == 1) {
        v0->unk_08 = sub_02062C18(v0->unk_14.unk_08);
    } else {
        v0->unk_08 = MapObject_GetMapHeaderID(v0->unk_14.unk_08);
    }

    return 1;
}

void ov5_021F1600(OverworldAnimManager *param0, void *param1)
{
    return;
}

void ov5_021F1604(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F15B4 *v0 = param1;
    MapObject *v1 = v0->unk_14.unk_08;

    if (sub_020627B4(v1, v0->unk_00, v0->unk_04, v0->unk_08) == 0) {
        FieldEffectManager_FinishAnimManager(param0);
        return;
    }

    if (MapObject_CheckManagerStatus(v1, (1 << 3))) {
        FieldEffectManager_FinishAnimManager(param0);
        return;
    }

    v0->unk_0C = 0;

    if (MapObject_CheckStatusFlag(v1, MAP_OBJ_STATUS_HIDE | MAP_OBJ_STATUS_HIDE_SHADOW) == 1) {
        v0->unk_0C = 1;
        return;
    }

    {
        VecFx32 v2;

        MapObject_GetPosPtr(v1, &v2);
        OverworldAnimManager_SetPosition(param0, &v2);
    }
}

void ov5_021F1670(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_022002AC;

OverworldAnimManager *ov5_021F16D4(MapObject *param0, int param1);

void ov5_021F1718(OverworldAnimManager *param0, void *param1);

void ov5_021F176C(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200298;

extern const VecFx32 Unk_ov5_022002E4[5];

extern const fx32 Unk_ov5_02200284[5];

extern const int Unk_ov5_02200278[3];
