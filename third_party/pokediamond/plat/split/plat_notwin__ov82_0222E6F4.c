/* WifiBattleTower_State_InitNasLogin: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov82_0222E67C.h"

s32 ov04_021DE05C(void);

s32 WifiBattleTower_State_InitNasLogin(UnkStruct_ov82_0222E6F4 *arg0) {
    if (ov04_021DE05C() != 0) {
        arg0->unk_1C = 5;
    }
    return 3;
}
