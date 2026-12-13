#include <nitro.h>

#include "overlay005/field_effect_manager.h"

/* D/P field effect manager: Platinum FieldEffectManager with rendererCount at 0x08 and renderers at 0x1C */
typedef struct UnkStruct_ov05_FieldEffectManager {
    enum HeapID heapID;
    u32 unk_04;
    u32 rendererCount;
    u32 unk_0C;
    FieldSystem *fieldSystem;
    NARC *fldEffNARC;
    void *unk_18;
    FieldEffectRenderer *renderers;
} UnkStruct_ov05_FieldEffectManager;

int FieldEffectRenderer_IsInvalid(const FieldEffectRenderer *fieldEffRenderer);
void FieldEffectRenderer_Free(UnkStruct_ov05_FieldEffectManager *fieldEffMan, FieldEffectRenderer *fieldEffRenderer);
void ov05_021E4CDC(UnkStruct_ov05_FieldEffectManager *fieldEffMan);
FieldEffectRenderer *ov05_021E4D04(UnkStruct_ov05_FieldEffectManager *fieldEffMan);
FieldEffectRenderer *GetRenderer(UnkStruct_ov05_FieldEffectManager *fieldEffMan, u32 id);

void ov05_021E4CDC(UnkStruct_ov05_FieldEffectManager *fieldEffMan)
{
    u32 i = fieldEffMan->rendererCount;
    FieldEffectRenderer *iter = fieldEffMan->renderers;

    while (i) {
        if (!FieldEffectRenderer_IsInvalid(iter)) {
            FieldEffectRenderer_Free(fieldEffMan, iter);
        }

        iter++;
        i--;
    }
}

FieldEffectRenderer *ov05_021E4D04(UnkStruct_ov05_FieldEffectManager *fieldEffMan)
{
    u32 i = fieldEffMan->rendererCount;
    FieldEffectRenderer *iter = fieldEffMan->renderers;

    while (i) {
        if (FieldEffectRenderer_IsInvalid(iter) == TRUE) {
            return iter;
        }

        iter++;
        i--;
    }

    GF_ASSERT(FALSE);
    return NULL;
}

FieldEffectRenderer *GetRenderer(UnkStruct_ov05_FieldEffectManager *fieldEffMan, u32 id)
{
    u32 i = fieldEffMan->rendererCount;
    FieldEffectRenderer *iter = fieldEffMan->renderers;

    while (i) {
        if (iter->id == id) {
            return iter;
        }

        iter++;
        i--;
    }

    return NULL;
}
