#include <nitro.h>

#include "overlay005/field_effect_manager.h"

typedef struct UnkStruct_ov05_021E57A8 {
    u8 unk_00[0x08];
    FieldEffectManager *fieldEffMan;
    u8 unk_0C[0x60 - 0x0C];
    void *unk_60;
    void *unk_64;
} UnkStruct_ov05_021E57A8;

void ov05_021E51EC(FieldEffectManager *fieldEffMan, u32 memberIndex, BOOL allocAtEnd, void *param3, void **param4, void **param5);

void ov05_021E57A8(UnkStruct_ov05_021E57A8 *param0)
{
    ov05_021E51EC(param0->fieldEffMan, 23, FALSE, &param0->unk_0C, &param0->unk_60, &param0->unk_64);
}
