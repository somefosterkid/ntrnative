#include "overlay005/ov5_021F575C.h"

#include <nitro.h>
#include <string.h>

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "overworld_anim_manager.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"
#include "easy3d.h"
#include "easy3d_object.h"

void ov05_021E5294(FieldEffectManager *fieldEffMan, NNSFndAllocator *allocator);
void ov05_021E5224(FieldEffectManager *fieldEffMan, Easy3DModel *model, u32 memberIndex, BOOL allocAtEnd);
void ov05_021E5260(FieldEffectManager *fieldEffMan, Easy3DAnim *anim, const Easy3DModel *model, NNSFndAllocator *allocator, u32 memberIndex, BOOL allocAtEnd);

typedef struct {
    int unk_00;
    FieldEffectManager *unk_04;
    Easy3DModel unk_08;
    Easy3DAnim unk_18;
    NNSFndAllocator unk_2C;
} UnkStruct_021F5788;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_021F5788 *unk_04;
} UnkStruct_ov5_021F57C8;

typedef struct {
    NNSG3dAnmObj *anmObj;
    NNSFndAllocator allocator;
    fx32 frame;
    Easy3DObject obj;
} UnkStruct_ov05_RenderObj;

typedef struct {
    UnkStruct_ov05_RenderObj *unk_00;
    UnkStruct_ov5_021F57C8 unk_04;
} UnkStruct_ov5_021F580C;

void ov5_021F5788(UnkStruct_021F5788 *param0);
void ov5_021F57B4(UnkStruct_021F5788 *param0);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs Unk_ov5_02200B54 __asm__("dp_overlay005_ov5_021F575C_Unk_ov5_02200B54");
#else
extern const OverworldAnimManagerFuncs Unk_ov5_02200B54;
#endif

void *ov5_021F575C(FieldEffectManager *param0);

void ov5_021F5778(void *param0);

void ov5_021F5788(UnkStruct_021F5788 *param0);

void ov5_021F57B4(UnkStruct_021F5788 *param0);

void ov5_DisplayBuriedSphereSparkle(FieldSystem *fieldSystem, int x, int z);

int ov05_021E5D50(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F580C *v0 = param1;
    const UnkStruct_ov5_021F57C8 *v1 = OverworldAnimManager_GetUserData(param0);
    UnkStruct_ov05_RenderObj *v2;
    VecFx32 v3;

    v0->unk_04 = *v1;

    v2 = FieldEffectManager_HeapAllocInit(v0->unk_04.unk_00, sizeof(UnkStruct_ov05_RenderObj), 1, 0);
    v0->unk_00 = v2;

    ov05_021E5294(v0->unk_04.unk_00, &v2->allocator);
    v2->anmObj = NNS_G3dAllocAnmObj(&v2->allocator, v0->unk_04.unk_04->unk_18.anim, v0->unk_04.unk_04->unk_08.model);
    NNS_G3dAnmObjInit(v2->anmObj, v0->unk_04.unk_04->unk_18.anim, v0->unk_04.unk_04->unk_08.model, v0->unk_04.unk_04->unk_08.texture);
    Easy3DObject_Init(&v2->obj, &v0->unk_04.unk_04->unk_08);
    NNS_G3dRenderObjAddAnmObj(&v2->obj.renderObj, v2->anmObj);

    OverworldAnimManager_GetPosition(param0, &v3);
    Easy3DObject_SetPosition(&v2->obj, v3.x, v3.y, v3.z);

    return 1;
}

void ov5_021F5844(OverworldAnimManager *param0, void *param1);

void ov5_021F5850(OverworldAnimManager *param0, void *param1);

void ov5_021F5878(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200B54;
