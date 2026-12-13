/* ov06_0224A040: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay005/field_effect_manager.h"

#include "../notwin/ov06_0224A06C.h"


void *ov06_0224A040(FieldEffectManager *fieldEffMan) {
    DPFieldEffectGfxIDModelResources *temp_r0;

    temp_r0 = FieldEffectManager_HeapAllocInit(fieldEffMan, 0x22CU, 0, 0U);
    temp_r0->fieldEffMan = fieldEffMan;
    ov06_0224A06C(temp_r0);
    return temp_r0;
}
