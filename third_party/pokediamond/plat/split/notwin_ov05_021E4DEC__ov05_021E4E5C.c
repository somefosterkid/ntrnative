#include <nitro.h>

#include "overlay005/field_effect_manager.h"

#include "billboard.h"
#include "resource_collection.h"

typedef struct UnkStruct_ov05_021E4E5C_1 {
    u8 unk_00[0xC];
    BillboardList *unk_0C;
    void *unk_10;
    void *unk_14;
    TextureResourceManager *unk_18;
} UnkStruct_ov05_021E4E5C_1;

typedef struct UnkStruct_ov05_021E4E5C {
    u8 unk_00[0x28];
    UnkStruct_ov05_021E4E5C_1 *unk_28;
} UnkStruct_ov05_021E4E5C;

void ov05_021E4F94(UnkStruct_ov05_021E4E5C_1 *param0);
void ResourceHeap_Free(void *param0);

void ov05_021E4E5C(UnkStruct_ov05_021E4E5C *param0)
{
    UnkStruct_ov05_021E4E5C_1 *v0 = param0->unk_28;

    if (v0 != NULL) {
        BillboardList_Delete(v0->unk_0C);
        ov05_021E4F94(v0);
        ResourceHeap_Free(v0->unk_10);
        ResourceHeap_Free(v0->unk_14);
        TextureResourceManager_Delete(v0->unk_18);
        FieldEffectManager_HeapFree(v0);
        param0->unk_28 = NULL;
    }
}
