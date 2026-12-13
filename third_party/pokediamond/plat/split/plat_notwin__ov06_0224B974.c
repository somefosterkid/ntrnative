/* ov06_0224B974: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "billboard.h"
#include "overlay005/field_effect_manager.h"

s32 ov05_021E50AC(FieldEffectManager *, s32, s32);
extern BillboardAnim ov06_02251D48;

void ov06_0224B974(FieldEffectManager **arg0) {
    ov5_021DF9E0(*arg0, 3U, 0x56U);
    ov05_021E50AC(*arg0, 2, 0x79);
    ov5_021DFA3C(*arg0, 2U, 5U, 1U);
    ov5_021DF864(*arg0, 3U, 3U, 2U, 2U, 0, &ov06_02251D48);
}
