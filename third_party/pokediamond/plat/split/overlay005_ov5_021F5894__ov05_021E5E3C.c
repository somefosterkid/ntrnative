#include "overlay005/ov5_021F5894.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"

#include "map_object.h"
#include "overworld_anim_manager.h"
#include "simple3d.h"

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
} UnkStruct_021F58C0;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_021F58C0 *unk_04;
} UnkStruct_021F58FC;

typedef struct {
    NNSG3dAnmObj *anmObj;
    NNSFndAllocator allocator;
    fx32 frame;
    Easy3DObject obj;
} UnkStruct_ov05_RenderObj;

typedef struct {
    UnkStruct_ov05_RenderObj *unk_00;
    UnkStruct_021F58FC unk_04;
} UnkStruct_021F5988;

void ov05_021E5E3C(UnkStruct_021F58C0 *param0);
void ov5_021F58E8(UnkStruct_021F58C0 *param0);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs Unk_ov5_02200B68 __asm__("dp_overlay005_ov5_021F5894_Unk_ov5_02200B68");
#else
extern const OverworldAnimManagerFuncs Unk_ov5_02200B68;
#endif

void *ov5_021F5894(FieldEffectManager *param0);

void ov5_021F58B0(void *param0);

void ov05_021E5E3C(UnkStruct_021F58C0 *param0)
{
    ov05_021E5294(param0->unk_00, &param0->unk_28);
    ov05_021E5224(param0->unk_00, &param0->unk_04, 91, 0);
    ov05_021E5260(param0->unk_00, &param0->unk_14, &param0->unk_04, &param0->unk_28, 114, 0);
}

void ov5_021F58E8(UnkStruct_021F58C0 *param0);

void ov5_021F58FC(MapObject *param0, int param1, int param2, int param3);

int ov05_021E5F18(OverworldAnimManager *param0, void *param1);

void ov5_021F59C0(OverworldAnimManager *param0, void *param1);

void ov5_021F59CC(OverworldAnimManager *param0, void *param1);

void ov5_021F59F4(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200B68;
