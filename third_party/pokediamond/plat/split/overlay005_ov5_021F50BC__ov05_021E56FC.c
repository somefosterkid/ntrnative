#include "overlay005/ov5_021F50BC.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"

#include "fx_util.h"
#include "map_object.h"
#include "overworld_anim_manager.h"
#include "easy3d.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    int unk_00;
    int unk_04;
    FieldEffectManager *unk_08;
    NNSG3dRenderObj unk_0C;
    NNSG3dResMdl *unk_60;
    NNSG3dResFileHeader *unk_64;
} UnkStruct_021F50E8;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_021F50E8 *unk_04;
    MapObject *unk_08;
} UnkStruct_ov5_021F511C;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    enum MapHeaderID unk_0C;
    int unk_10;
    int unk_14;
    VecFx32 unk_18;
    VecFx32 unk_24;
    UnkStruct_ov5_021F511C unk_30;
} UnkStruct_ov5_021F5158;

void ov5_021F50E8(UnkStruct_021F50E8 *param0);
void ov5_021F5110(UnkStruct_021F50E8 *param0);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs Unk_ov5_02200A50 __asm__("dp_overlay005_ov5_021F50BC_Unk_ov5_02200A50");
#else
extern const OverworldAnimManagerFuncs Unk_ov5_02200A50;
#endif

void *ov5_021F50BC(FieldEffectManager *param0);

void ov5_021F50D8(void *param0);

void ov5_021F50E8(UnkStruct_021F50E8 *param0);

void ov5_021F5110(UnkStruct_021F50E8 *param0);

OverworldAnimManager *ov5_021F511C(MapObject *param0);

int ov5_021F5158(OverworldAnimManager *param0, void *param1);

void ov5_021F51A0(OverworldAnimManager *param0, void *param1);

void ov5_021F51A4(OverworldAnimManager *param0, void *param1);

void ov05_021E56FC(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F5158 *v0 = param1;

    {
        VecFx32 v1, v2 = { FX32_ONE, FX32_ONE, FX32_ONE };
        MtxFx33 v3 = { FX32_ONE, 0, 0, 0, FX32_ONE, 0, 0, 0, FX32_ONE };

        OverworldAnimManager_GetPosition(param0, &v1);

        v1.y += (FX32_ONE * 25);
        v1.z += -(FX32_ONE * 5);

        {
            const MtxFx33 *v4 = (const MtxFx33 *)NNS_G3dGlbGetInvV();
            MtxFx33 v5;

            MTX_Rot33Angles(&v3, 90, 0, 0);

            MI_Copy36B(v4, &v5);
            MTX_Concat33(&v3, &v5, &v3);
        }

        Easy3D_DrawRenderObjSimple(&v0->unk_30.unk_04->unk_0C, &v1, &v3, &v2);
    }
}

extern const OverworldAnimManagerFuncs Unk_ov5_02200A50;
