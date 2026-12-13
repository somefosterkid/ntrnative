/* SurfMountRenderer_New: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay005/field_effect_manager.h"

s32 ov06_0224AB80(void);

void *SurfMountRenderer_New(FieldEffectManager *arg0) {
    FieldEffectManager **temp_r0;

    temp_r0 = FieldEffectManager_HeapAllocInit(arg0, 0x60U, 0, 0U);
    *temp_r0 = arg0;
    ov06_0224AB80();
    return temp_r0;
}
