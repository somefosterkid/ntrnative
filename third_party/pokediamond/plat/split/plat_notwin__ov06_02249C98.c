/* ov06_02249C98: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "inlines.h"
#include "overlay005/field_effect_manager.h"

s32 ov06_02249CC8(void);

void *ov06_02249C98(FieldEffectManager *param0) {
    FieldEffectManager **temp_r0;

    temp_r0 = FieldEffectManager_HeapAllocInit(param0, 0x734U, 0, 0U);
    *temp_r0 = param0;
    ov06_02249CC8();
    return temp_r0;
}
