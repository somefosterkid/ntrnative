/* ov05_021E5918: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay005/field_effect_manager.h"

#include "../notwin/ov05_021E5918.h"

s32 ov05_021E5944(void);

void *ov05_021E5918(FieldEffectManager *arg0) {
    UnkStruct_ov05_021E5918 *temp_r0;

    temp_r0 = FieldEffectManager_HeapAllocInit(arg0, 0x6CU, 0, 0U);
    temp_r0->unk_08 = arg0;
    ov05_021E5944();
    return temp_r0;
}
