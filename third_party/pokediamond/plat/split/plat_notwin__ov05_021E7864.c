/* ov05_021E7864: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "billboard.h"
#include "overlay005/field_effect_manager.h"

#include "../notwin/ov05_021E7818.h"

s32 ov05_021E50AC(FieldEffectManager *, s32, s32);
extern BillboardAnim ov05_021F7854;

void ov05_021E7864(UnkStruct_ov05_021E7864 *arg0) {
    if (arg0->unk_0C == 0) {
        arg0->unk_0C = 1;
        ov5_021DF9E0(arg0->unk_10, 0xAU, 0x6CU);
        ov05_021E50AC(arg0->unk_10, 0xA, 0x75);
        ov5_021DFA3C(arg0->unk_10, 0xBU, 0xDU, 1U);
        ov5_021DF864(arg0->unk_10, 0xCU, 0xAU, 0xAU, 0xBU, 0, &ov05_021F7854);
    }
}
