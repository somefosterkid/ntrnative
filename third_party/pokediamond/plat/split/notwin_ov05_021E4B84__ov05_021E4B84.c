#include <nitro.h>

#include "overlay005/field_effect_manager.h"

void ov05_021E4B84(FieldEffectManager *fieldEffMan, const u32 *idIter)
{
    while (*idIter != 32) {
        FieldEffectManager_InitRenderer(fieldEffMan, *idIter);
        idIter++;
    }
}
