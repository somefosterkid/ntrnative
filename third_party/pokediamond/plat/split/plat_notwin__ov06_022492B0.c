/* ov06_022492B0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "inlines.h"
#include "overlay005/field_effect_manager.h"

#include "../notwin/ov06_022492B0.h"

s32 ov06_022492EC(void *);
s32 ov06_02249460(void);

void *ov06_022492B0(FieldEffectManager *param0) {
    UnkStruct_ov06_022492B0 *temp_r0;

    temp_r0 = FieldEffectManager_HeapAllocInit(param0, 0x13CU, 0, 0U);
    temp_r0->unk_20 = param0;
    ov06_02249460();
    ov06_022492EC(temp_r0);
    return temp_r0;
}
