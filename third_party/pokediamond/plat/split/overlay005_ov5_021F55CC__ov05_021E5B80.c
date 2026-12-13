#include "overlay005/ov5_021F55CC.h"

#include <nitro.h>
#include <string.h>

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "fx_util.h"
#include "overworld_anim_manager.h"
#include "simple3d.h"
#include "sound_playback.h"

#include "res/graphics/field_effects/field_effects.naix"
#include "easy3d.h"
#include "easy3d_object.h"

void ov05_021E5294(FieldEffectManager *fieldEffMan, NNSFndAllocator *allocator);
void ov05_021E5224(FieldEffectManager *fieldEffMan, Easy3DModel *model, u32 memberIndex, BOOL allocAtEnd);
void ov05_021E5260(FieldEffectManager *fieldEffMan, Easy3DAnim *anim, const Easy3DModel *model, NNSFndAllocator *allocator, u32 memberIndex, BOOL allocAtEnd);

typedef struct {
    FieldEffectManager *unk_00;
    Easy3DModel unk_04;
    Easy3DAnim unk_14;
    NNSFndAllocator unk_28;
} UnkStruct_ov5_021F55F8;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_ov5_021F55F8 *unk_04;
} UnkStruct_ov5_021F5634;

typedef struct {
    NNSG3dAnmObj *anmObj;
    NNSFndAllocator allocator;
    fx32 frame;
    Easy3DObject obj;
} UnkStruct_ov05_RenderObj;

typedef struct {
    UnkStruct_ov05_RenderObj *unk_00;
    UnkStruct_ov5_021F5634 unk_04;
} UnkStruct_ov5_021F5684;

extern const MtxFx33 ov05_021F76A0;

void ov05_021E5AE0(UnkStruct_ov5_021F55F8 *param0);
void ov5_021F5620(UnkStruct_ov5_021F55F8 *param0);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs Unk_ov5_02200B1C __asm__("dp_overlay005_ov5_021F55CC_Unk_ov5_02200B1C");
#else
extern const OverworldAnimManagerFuncs Unk_ov5_02200B1C;
#endif

void *ov5_021F55CC(FieldEffectManager *param0);

void ov5_021F55E8(void *param0);

void ov05_021E5AE0(UnkStruct_ov5_021F55F8 *param0);

void ov5_021F5620(UnkStruct_ov5_021F55F8 *param0);

void ov5_021F5634(FieldSystem *fieldSystem, int x, int unused, int z);

int ov05_021E5B80(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov5_021F5684 *v0 = param1;
    const UnkStruct_ov5_021F5634 *v1 = OverworldAnimManager_GetUserData(param0);
    UnkStruct_ov05_RenderObj *v2;
    VecFx32 v3;

    v0->unk_04 = *v1;

    v2 = FieldEffectManager_HeapAllocInit(v0->unk_04.unk_00, sizeof(UnkStruct_ov05_RenderObj), 1, 0);
    v0->unk_00 = v2;

    ov05_021E5294(v0->unk_04.unk_00, &v2->allocator);
    v2->anmObj = NNS_G3dAllocAnmObj(&v2->allocator, v0->unk_04.unk_04->unk_14.anim, v0->unk_04.unk_04->unk_04.model);
    NNS_G3dAnmObjInit(v2->anmObj, v0->unk_04.unk_04->unk_14.anim, v0->unk_04.unk_04->unk_04.model, v0->unk_04.unk_04->unk_04.texture);
    Easy3DObject_Init(&v2->obj, &v0->unk_04.unk_04->unk_04);
    NNS_G3dRenderObjAddAnmObj(&v2->obj.renderObj, v2->anmObj);

    OverworldAnimManager_GetPosition(param0, &v3);
    Easy3DObject_SetPosition(&v2->obj, v3.x, v3.y, v3.z);

    return 1;
}

void ov5_021F56BC(OverworldAnimManager *param0, void *param1);

void ov5_021F56C8(OverworldAnimManager *param0, void *param1);

void ov05_021E5C34(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200B1C;
