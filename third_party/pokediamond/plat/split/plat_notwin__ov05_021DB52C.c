/* ov05_021DB52C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov05_021DB52C.h"

s32 AreaLightManager_ApplyActiveTemplateToAreaModelAttrs(void);

void ov05_021DB52C(UnkStruct_ov05_021DB52C *arg0, s32 arg1) {
    arg0->unk_10 = arg1;
    if (arg1 != 0) {
        AreaLightManager_ApplyActiveTemplateToAreaModelAttrs();
    }
}
