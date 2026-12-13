#include "overlay005/ov5_021F5428.h"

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
} UnkStruct_ov5_021F5454;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_ov5_021F5454 *unk_04;
    MapObject *unk_08;
} UnkStruct_ov5_021F5488;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    VecFx32 unk_18;
    VecFx32 unk_24;
    int unk_30;
    UnkStruct_ov5_021F5488 unk_34;
} UnkStruct_ov5_021F54C4;

void ov5_021F5454(UnkStruct_ov5_021F5454 *param0);
void ov5_021F547C(UnkStruct_ov5_021F5454 *param0);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs Unk_ov5_02200AD8 __asm__("dp_overlay005_ov5_021F5428_Unk_ov5_02200AD8");
#else
extern const OverworldAnimManagerFuncs Unk_ov5_02200AD8;
#endif

void *ov5_021F5428(FieldEffectManager *param0);

void ov5_021F5444(void *param0);

void ov5_021F5454(UnkStruct_ov5_021F5454 *param0);

void ov5_021F547C(UnkStruct_ov5_021F5454 *param0);

OverworldAnimManager *ov5_021F5488(MapObject *param0);

int ov5_021F54C4(OverworldAnimManager *param0, void *param1);

void ov5_021F5510(OverworldAnimManager *param0, void *param1);

void ov5_021F5514(OverworldAnimManager *param0, void *param1);

void ov05_021E5A34(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F54C4 *v0 = param1;

    {
        VecFx32 v1;
        VecFx32 v2 = { FX32_ONE, FX32_ONE, FX32_ONE };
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

        Easy3D_DrawRenderObjSimple(&v0->unk_34.unk_04->unk_0C, &v1, &v3, &v2);
    }
}

extern const OverworldAnimManagerFuncs Unk_ov5_02200AD8;
