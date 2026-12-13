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
void ov06_02249388(SysTask *param0, void *param1);
void ov5_021F14FC(UnkStruct_ov5_021F1388 *param0);
void ov5_021F153C(UnkStruct_ov5_021F1388 *param0);
void ov5_021F1554(UnkStruct_ov5_021F1388 *param0, int param1);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs Unk_ov5_022002AC __asm__("dp_plat_overlay005_ov5_021F134C_Unk_ov5_022002AC");
#else
extern const OverworldAnimManagerFuncs Unk_ov5_022002AC;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs Unk_ov5_02200298 __asm__("dp_plat_overlay005_ov5_021F134C_Unk_ov5_02200298");
#else
extern const OverworldAnimManagerFuncs Unk_ov5_02200298;
#endif
extern const VecFx32 Unk_ov5_022002E4[];
extern const fx32 Unk_ov5_02200284[];
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const int Unk_ov5_02200278[3] __asm__("dp_plat_overlay005_ov5_021F134C_Unk_ov5_02200278");
#else
extern const int Unk_ov5_02200278[3];
#endif

void *ov5_021F134C(FieldEffectManager *param0);

void ov5_021F1370(void *param0);

void ov5_021F1388(UnkStruct_ov5_021F1388 *param0);

void ov5_021F13AC(UnkStruct_ov5_021F1388 *param0);

void ov5_021F13B8(UnkStruct_ov5_021F1388 *param0, VecFx32 *param1);

int ov5_021F13C8(int param0);

void ov5_021F13D4(UnkStruct_ov5_021F1388 *param0, int param1);

void ov5_021F1400(fx32 *param0, fx32 param1, fx32 param2);

void ov06_02249388(SysTask *param0, void *param1)
{
    int v0;
    UnkStruct_ov5_021F1388 *v1 = param1;

    v0 = GetTimeOfDay();

    switch (v1->unk_00) {
    case 0:
        v1->unk_04 = v0;
        ov5_021F13D4(v1, v1->unk_04);
        ov5_021F1554(v1, ov5_021F13C8(v1->unk_10));
        v1->unk_00++;
        break;
    case 1:
        if (v1->unk_04 == v0) {
            break;
        }

        v1->unk_00++;
    case 2: {
        fx32 v2 = Unk_ov5_02200284[v0];
        VecFx32 v3 = Unk_ov5_022002E4[v0];

        ov5_021F1400(&v1->unk_14.x, v3.x, 0x10);
        ov5_021F1400(&v1->unk_14.y, v3.y, 0x10);
        ov5_021F1400(&v1->unk_14.z, v3.z, 0x10);
        ov5_021F1400(&v1->unk_10, v2, 0x200);
        ov5_021F1554(v1, ov5_021F13C8(v1->unk_10));

        if ((v3.x == v1->unk_14.x) && (v3.y == v1->unk_14.y) && (v3.z == v1->unk_14.z) && (v2 == v1->unk_10)) {
            v1->unk_04 = v0;
            v1->unk_00 = 1;
        }
    } break;
    }
}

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
