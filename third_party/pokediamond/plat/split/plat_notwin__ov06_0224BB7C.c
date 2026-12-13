/* ov06_0224BB7C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "billboard.h"
#include "overlay005/field_effect_manager.h"

s32 ov05_021E50AC(FieldEffectManager *, s32, s32);
extern BillboardAnim ov06_02251D74;

void ov06_0224BB7C(FieldEffectManager **arg0) {
    ov5_021DF9E0(*arg0, 6U, 0x58U);
    ov05_021E50AC(*arg0, 6, 0x7A);
    ov5_021DFA3C(*arg0, 7U, 7U, 1U);
    ov5_021DF864(*arg0, 8U, 6U, 6U, 7U, 0, &ov06_02251D74);
}
