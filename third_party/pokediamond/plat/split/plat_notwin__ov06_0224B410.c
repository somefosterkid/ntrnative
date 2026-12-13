/* ov06_0224B410: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "billboard.h"
#include "overlay005/field_effect_manager.h"

s32 ov05_021E50AC(FieldEffectManager *, s32, s32);
extern BillboardAnim ov06_02251CD4;
extern BillboardAnim ov06_02251CEC;
extern BillboardAnim ov06_02251D04;
extern BillboardAnim ov06_02251D1C;

void ov06_0224B410(FieldEffectManager **arg0) {
    ov5_021DF9E0(*arg0, 0U, 0x53U);
    ov5_021DF9E0(*arg0, 5U, 0x54U);
    ov05_021E50AC(*arg0, 0, 0x75);
    ov05_021E50AC(*arg0, 3, 0x76);
    ov05_021E50AC(*arg0, 4, 0x77);
    ov05_021E50AC(*arg0, 5, 0x78);
    ov5_021DFA3C(*arg0, 0U, 0U, 1U);
    ov5_021DFA3C(*arg0, 4U, 1U, 1U);
    ov5_021DFA3C(*arg0, 5U, 2U, 1U);
    ov5_021DFA3C(*arg0, 6U, 3U, 1U);
    ov5_021DF864(*arg0, 0U, 0U, 0U, 0U, 0, &ov06_02251CEC);
    ov5_021DF864(*arg0, 5U, 5U, 3U, 4U, 0, &ov06_02251D04);
    ov5_021DF864(*arg0, 6U, 5U, 4U, 5U, 0, &ov06_02251CD4);
    ov5_021DF864(*arg0, 7U, 5U, 5U, 6U, 0, &ov06_02251D1C);
}
