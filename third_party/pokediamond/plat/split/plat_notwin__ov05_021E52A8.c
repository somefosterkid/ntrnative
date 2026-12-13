/* ov05_021E52A8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay005/field_effect_manager.h"

s32 ov05_021E52D4(void);

void *ov05_021E52A8(FieldEffectManager *fieldEffMan) {
    FieldEffectManager **temp_r0;

    temp_r0 = FieldEffectManager_HeapAllocInit(fieldEffMan, 0x60U, 0, 0U);
    *temp_r0 = fieldEffMan;
    ov05_021E52D4();
    return temp_r0;
}
