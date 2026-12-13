#include <nitro.h>

#include "overlay005/field_effect_manager.h"

typedef struct UnkStruct_ov05_021E5398 {
    u8 unk_00[0xB5C];
    void *unk_B5C[33];
} UnkStruct_ov05_021E5398;

void ov05_021E5398(UnkStruct_ov05_021E5398 *param0)
{
    int i;

    for (i = 0; i < 33; i++) {
        FieldEffectManager_HeapFree(param0->unk_B5C[i]);
    }
}
