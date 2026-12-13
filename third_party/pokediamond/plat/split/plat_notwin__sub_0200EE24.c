/* sub_0200EE24: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "screen_fade.h"

#include "../notwin/sub_0200ED80.h"

extern const u8 UNK_020ECFD5[];
#if defined(SDK_PORT) || defined(NONMATCHING)
UnkStruct_sub_0200EE24 sUnk_02105AF8b __asm__("dp_plat__root_gen4_dp_wt_w18s_build_dpmatch_src_sub_0200EE24_c_sUnk_02105AF8b") __attribute__((weak));
#else
static UnkStruct_sub_0200EE24 sUnk_02105AF8b;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
UnkStruct_sub_0200EE24 UNK_02105AF8 __asm__("dp_plat__root_gen4_dp_wt_w18s_build_dpmatch_src_sub_0200EE24_c_UNK_02105AF8") __attribute__((weak));
#else
static UnkStruct_sub_0200EE24 UNK_02105AF8;
#endif
void sub_0200E420(u16 color);
void sub_02010F2C(ScreenFade *fade, UnkStruct_sub_0200EE24 *arg1);
BOOL sub_02010F70(ScreenFade *fade);

BOOL sub_0200EE24(ScreenFade *param0)
{
    if (param0->state == 0) {
        UNK_02105AF8.unk_00 = UNK_020ECFD5;
        SetScreenBackgroundColor(param0->color);
        sub_02010F2C(param0, &sUnk_02105AF8b);
        param0->direction = 1;
        param0->method = 0;
        return 0;
    }
    return sub_02010F70(param0);
}
