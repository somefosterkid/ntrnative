/* ov05_021E55BC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "inlines.h"
#include "overlay005/field_effect_manager.h"

#include "../notwin/ov05_021E55BC.h"

s32 ov05_021E55E8(void);

void *ov05_021E55BC(FieldEffectManager *param0) {
    UnkStruct_ov05_021E55BC *temp_r0;

    temp_r0 = FieldEffectManager_HeapAllocInit(param0, 0x6CU, 0, 0U);
    temp_r0->unk_08 = param0;
    ov05_021E55E8();
    return temp_r0;
}
