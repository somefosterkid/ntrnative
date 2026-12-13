#include <nitro.h>

#include "overlay005/field_effect_manager.h"

typedef struct UnkStruct_ov05_021E779C {
    u8 unk_00[0x10];
    FieldEffectManager *fieldEffMan;
} UnkStruct_ov05_021E779C;

UnkStruct_ov05_021E779C *ov05_021E779C(FieldEffectManager *fieldEffMan)
{
    UnkStruct_ov05_021E779C *v0 = FieldEffectManager_HeapAllocInit(fieldEffMan, sizeof(UnkStruct_ov05_021E779C), FALSE, 0);

    v0->fieldEffMan = fieldEffMan;
    return v0;
}
