#include "overlay005/ov5_021F1CC8.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"

#include "map_object.h"
#include "map_object_move.h"
#include "overworld_anim_manager.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    FieldEffectManager *unk_00;
    Simple3DModel unk_04[10];
    Simple3DModel unk_CC[10];
    Simple3DRenderObj unk_194[10];
    Simple3DRenderObj unk_4DC[10];
} UnkStruct_021F1CF8;

typedef struct {
    int unk_00;
    Simple3DModel *unk_04;
    Simple3DRenderObj *unk_08;
} UnkStruct_021F1FB8;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    Simple3DModel *unk_14;
    Simple3DRenderObj *unk_18;
} UnkStruct_021F1FE4;

void ov5_021F1CF8(UnkStruct_021F1CF8 *param0);
void ov5_021F1D80(UnkStruct_021F1CF8 *param0);
Simple3DRenderObj *ov5_021F1DA4(UnkStruct_021F1CF8 *param0, int param1, int param2, int param3);
Simple3DModel *ov5_021F1E24(UnkStruct_021F1CF8 *param0, int param1, int param2, int param3);
OverworldAnimManager *ov06_02249E9C(const MapObject *param0, int param1);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const u32 Unk_ov5_0220039C[10] __asm__("dp_plat_overlay005_ov5_021F1CC8_Unk_ov5_0220039C");
#else
extern const u32 Unk_ov5_0220039C[10];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const u32 Unk_ov5_02200374[10] __asm__("dp_plat_overlay005_ov5_021F1CC8_Unk_ov5_02200374");
#else
extern const u32 Unk_ov5_02200374[10];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const int Unk_ov5_022003C4[4][4] __asm__("dp_plat_overlay005_ov5_021F1CC8_Unk_ov5_022003C4");
#else
extern const int Unk_ov5_022003C4[4][4];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs Unk_ov5_02200360 __asm__("dp_plat_overlay005_ov5_021F1CC8_Unk_ov5_02200360");
#else
extern const OverworldAnimManagerFuncs Unk_ov5_02200360;
#endif

void *ov5_021F1CC8(FieldEffectManager *param0);

void ov5_021F1CE8(void *param0);

void ov5_021F1CF8(UnkStruct_021F1CF8 *param0);

void ov5_021F1D80(UnkStruct_021F1CF8 *param0);

Simple3DRenderObj *ov5_021F1DA4(UnkStruct_021F1CF8 *param0, int param1, int param2, int param3);

Simple3DModel *ov5_021F1E24(UnkStruct_021F1CF8 *param0, int param1, int param2, int param3);

OverworldAnimManager *ov5_021F1E8C(const MapObject *param0);

OverworldAnimManager *ov5_021F1E98(const MapObject *param0);

OverworldAnimManager *ov5_021F1EA4(const MapObject *param0);

OverworldAnimManager *ov5_021F1EB0(const MapObject *param0);

OverworldAnimManager *ov5_021F1EBC(const MapObject *param0);

OverworldAnimManager *ov5_021F1EC8(const MapObject *param0);

OverworldAnimManager *ov06_02249E9C(const MapObject *param0, int param1)
{
    VecFx32 v0;
    OverworldAnimManager *v1;
    UnkStruct_021F1FB8 v2;
    int v3 = MapObject_GetXPrev(param0);
    int v4 = MapObject_GetZPrev(param0);
    fx32 v5 = MapObject_GetPosY(param0);
    int v6 = MapObject_GetFacingDir(param0);
    int v7 = MapObject_GetPrevFacingDir(param0);
    int v8 = MapObject_CalculateTaskPriority(param0, 2);
    FieldEffectManager *v9 = MapObject_GetFieldEffectManager(param0);
    UnkStruct_021F1CF8 *v10 = FieldEffectManager_GetRendererContext(v9, 11);

    v2.unk_04 = ov5_021F1E24(v10, param1, v6, v7);
    v2.unk_08 = ov5_021F1DA4(v10, param1, v6, v7);
    v2.unk_00 = param1;

    VecFx32_SetPosFromMapCoords(v3, v4, &v0);
    v0.y = v5;

    switch (param1) {
    case 0:
    case 1:
        v0.y += (FX32_ONE * -8);

        if ((param1 == 2) || (param1 == 3)) {
            v0.z += (FX32_ONE * -2);
        } else {
            v0.z += (FX32_ONE * 1);
        }
        break;
    case 2:
    case 3:
        v0.y += (FX32_ONE * -10);

        if ((param1 == 2) || (param1 == 3)) {
            v0.z += (FX32_ONE * -2);
        } else {
            v0.z += (FX32_ONE * 2);
        }
    }

    v1 = FieldEffectManager_InitAnimManager(v9, &Unk_ov5_02200360, &v0, 0, &v2, v8);

    return v1;
}


int ov5_021F1FB8(OverworldAnimManager *param0, void *param1);

void ov5_021F1FE0(OverworldAnimManager *param0, void *param1);

void ov5_021F1FE4(OverworldAnimManager *param0, void *param1);

void ov5_021F2014(OverworldAnimManager *param0, void *param1);

extern const u32 Unk_ov5_0220039C[10];

extern const u32 Unk_ov5_02200374[10];

extern const int Unk_ov5_022003C4[4][4];

extern const OverworldAnimManagerFuncs Unk_ov5_02200360;
