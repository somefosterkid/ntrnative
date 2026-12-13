#include <nitro.h>

#include "overlay005/field_effect_manager.h"

#include "easy3d_object.h"

#include "../notwin/ov05_021E5C8C.h"

void ov05_021E5294(FieldEffectManager *fieldEffMan, NNSFndAllocator *allocator);
void ov05_021E5224(FieldEffectManager *fieldEffMan, Easy3DModel *model, u32 memberIndex, BOOL allocAtEnd);
void ov05_021E5260(FieldEffectManager *fieldEffMan, Easy3DAnim *anim, const Easy3DModel *model, NNSFndAllocator *allocator, u32 memberIndex, BOOL allocAtEnd);

void ov05_021E5CB8(UnkStruct_ov05_021E5C8C *param0)
{
    ov05_021E5294(param0->unk_04, &param0->unk_2C);
    ov05_021E5224(param0->unk_04, &param0->unk_08, 0x5C, FALSE);
    ov05_021E5260(param0->unk_04, &param0->unk_18, &param0->unk_08, &param0->unk_2C, 0x73, FALSE);
}
