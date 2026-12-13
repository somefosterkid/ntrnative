/* ov05_021E5C8C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "inlines.h"
#include "overlay005/field_effect_manager.h"

#include "../notwin/ov05_021E5C8C.h"

void ov05_021E5CB8(UnkStruct_ov05_021E5C8C *param0);

void *ov05_021E5C8C(FieldEffectManager *param0) {
    UnkStruct_ov05_021E5C8C *temp_r0;

    temp_r0 = FieldEffectManager_HeapAllocInit(param0, 0x3CU, 0, 0U);
    temp_r0->unk_04 = param0;
    ov05_021E5CB8(temp_r0);
    return temp_r0;
}
