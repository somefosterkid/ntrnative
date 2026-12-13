/* ov05_021E5564: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay005/field_effect_manager.h"

s32 ov05_021E5590(void);

FieldEffectManager **ov05_021E5564(FieldEffectManager *arg0) {
    FieldEffectManager **temp_r0;

    temp_r0 = FieldEffectManager_HeapAllocInit(arg0, 0x60U, 0, 0U);
    *temp_r0 = arg0;
    ov05_021E5590();
    return temp_r0;
}
