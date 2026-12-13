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

void ov05_021E5AE0(UnkStruct_ov5_021F55F8 *param0)
{
    ov05_021E5294(param0->unk_00, &param0->unk_28);
    ov05_021E5224(param0->unk_00, &param0->unk_04, 58, 0);
    ov05_021E5260(param0->unk_00, &param0->unk_14, &param0->unk_04, &param0->unk_28, 113, 0);
}

void ov5_021F5620(UnkStruct_ov5_021F55F8 *param0);

void ov5_021F5634(FieldSystem *fieldSystem, int x, int unused, int z);

int ov05_021E5B80(OverworldAnimManager *param0, void *param1);

void ov5_021F56BC(OverworldAnimManager *param0, void *param1);

void ov5_021F56C8(OverworldAnimManager *param0, void *param1);

void ov05_021E5C34(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200B1C;
