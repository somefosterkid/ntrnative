#include <nitro.h>

#include "overlay005/field_effect_manager.h"

typedef struct UnkStruct_ov05_021E5590 {
    u8 unk_00[0x00];
    FieldEffectManager *fieldEffMan;
    u8 unk_04[0x58 - 0x04];
    void *unk_58;
    void *unk_5C;
} UnkStruct_ov05_021E5590;

void ov05_021E51EC(FieldEffectManager *fieldEffMan, u32 memberIndex, BOOL allocAtEnd, void *param3, void **param4, void **param5);

void ov05_021E5590(UnkStruct_ov05_021E5590 *param0)
{
    ov05_021E51EC(param0->fieldEffMan, 21, FALSE, &param0->unk_04, &param0->unk_58, &param0->unk_5C);
}
