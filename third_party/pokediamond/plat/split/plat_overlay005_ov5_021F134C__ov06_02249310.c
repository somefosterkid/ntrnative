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

void ov5_021F13AC(UnkStruct_ov5_021F1388 *param0)
{
    SysTask_Done(param0->unk_24);
}

void ov5_021F13B8(UnkStruct_ov5_021F1388 *param0, VecFx32 *param1)
{
    *param1 = param0->unk_14;
}

int ov5_021F13C8(int param0)
{
    return param0 / FX32_ONE;
}

void ov5_021F13D4(UnkStruct_ov5_021F1388 *param0, int param1)
{
    param0->unk_10 = Unk_ov5_02200284[param0->unk_04];
    param0->unk_14 = Unk_ov5_022002E4[param0->unk_04];
}

void ov5_021F1400(fx32 *param0, fx32 param1, fx32 param2)
{
    if ((*param0) < param1) {
        (*param0) += param2;

        if ((*param0) > param1) {
            (*param0) = param1;
        }
    } else if ((*param0) > param1) {
        (*param0) -= param2;

        if ((*param0) < param1) {
            (*param0) = param1;
        }
    }
}

void ov5_021F1424(SysTask *param0, void *param1);

void ov5_021F14FC(UnkStruct_ov5_021F1388 *param0);

void ov5_021F153C(UnkStruct_ov5_021F1388 *param0);

void ov5_021F1554(UnkStruct_ov5_021F1388 *param0, int param1);

void ov5_021F1570(MapObject *param0);

int ov5_021F15B4(OverworldAnimManager *param0, void *param1);

void ov5_021F1600(OverworldAnimManager *param0, void *param1);

void ov5_021F1604(OverworldAnimManager *param0, void *param1);

void ov5_021F1670(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_022002AC;

OverworldAnimManager *ov5_021F16D4(MapObject *param0, int param1);

void ov5_021F1718(OverworldAnimManager *param0, void *param1);

void ov5_021F176C(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200298;

extern const VecFx32 Unk_ov5_022002E4[5];

extern const fx32 Unk_ov5_02200284[5];

extern const int Unk_ov5_02200278[3];
