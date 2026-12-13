/* ov06_0224BFC8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "billboard.h"
#include "overlay005/field_effect_manager.h"

s32 ov05_021E50AC(FieldEffectManager *, s32, s32);
extern BillboardAnim ov06_02251DCC;

void ov06_0224BFC8(FieldEffectManager **arg0) {
    ov5_021DF9E0(*arg0, 8U, 0x5AU);
    ov05_021E50AC(*arg0, 8, 0x7C);
    ov5_021DFA3C(*arg0, 9U, 9U, 1U);
    ov5_021DF864(*arg0, 0xAU, 8U, 8U, 9U, 0, &ov06_02251DCC);
}
